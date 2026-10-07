"""Shared cocotb helpers for the NASDAQ ITCH A/B pipeline.

- load ITCH messages from the .hex file (one raw ITCH 5.0 message per line)
- pack them into MoldUDP64 packets (what the real A/B feeds carry)
- AXI4-Stream feed driver (1 byte / clock, honours tready)
- golden Python ITCH 5.0 decoder used as the reference model
"""
import inspect
import os
import struct

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import FallingEdge, RisingEdge
from cocotb.utils import get_sim_time

HEX_FILE = os.environ.get(
    "ITCH_HEX", os.path.join(os.path.dirname(os.path.abspath(__file__)), "aapl_messages.hex")
)
SESSION = b"SEAL000001"          # 10-byte MoldUDP64 session id
MSGS_PER_PKT = [1, 1, 2, 3, 1, 4]  # cycled: exercises multi-message packets

# ITCH 5.0 lengths of the types the parser decodes
DECODED_LEN = {b"A": 36, b"F": 40, b"E": 31, b"C": 36, b"X": 23,
               b"D": 19, b"U": 35, b"P": 44}


# --------------------------------------------------------------------------
# Data preparation
# --------------------------------------------------------------------------
def load_messages(path=HEX_FILE):
    with open(path) as f:
        return [bytes.fromhex(l.strip()) for l in f if l.strip()]


def build_mold_packets(msgs, pattern=MSGS_PER_PKT, first_seq=1):
    """Returns list of dicts: {seq, msgs, bytes}."""
    pkts, i, seq, k = [], 0, first_seq, 0
    while i < len(msgs):
        n = min(pattern[k % len(pattern)], len(msgs) - i)
        group = msgs[i:i + n]
        body = b"".join(struct.pack(">H", len(m)) + m for m in group)
        raw = SESSION + struct.pack(">QH", seq, n) + body
        pkts.append({"seq": seq, "msgs": group, "bytes": raw})
        i, seq, k = i + n, seq + n, k + 1
    return pkts


def golden_decode(msg, seq):
    """Reference ITCH 5.0 decoder. Returns dict matching the RTL outputs or
    None for types the RTL does not emit."""
    t = msg[0:1]
    if t not in DECODED_LEN or len(msg) != DECODED_LEN[t]:
        return None
    u16 = lambda o: struct.unpack_from(">H", msg, o)[0]
    u32 = lambda o: struct.unpack_from(">I", msg, o)[0]
    u64 = lambda o: struct.unpack_from(">Q", msg, o)[0]
    d = dict(type=t.decode(), seq=seq, locate=u16(1),
             timestamp=int.from_bytes(msg[5:11], "big"), ref=u64(11),
             new_ref=0, buy=0, shares=0, price=0, stock=0, match=0)
    if t in (b"A", b"F", b"P"):
        d.update(buy=int(msg[19:20] == b"B"), shares=u32(20),
                 stock=u64(24), price=u32(32))
        if t == b"P":
            d["match"] = u64(36)
    elif t == b"E":
        d.update(shares=u32(19), match=u64(23))
    elif t == b"C":
        d.update(shares=u32(19), match=u64(23), price=u32(32))
    elif t == b"X":
        d.update(shares=u32(19))
    elif t == b"U":
        d.update(new_ref=u64(19), shares=u32(27), price=u32(31))
    return d


def expected_results(pkts, lost_both):
    """Packets / decoded messages that must come out after A/B arbitration."""
    out_pkts = [p for p in pkts if p["seq"] not in lost_both]
    decoded = []
    for p in out_pkts:
        for j, m in enumerate(p["msgs"]):
            g = golden_decode(m, p["seq"] + j)
            if g:
                decoded.append(g)
    return out_pkts, decoded


# --------------------------------------------------------------------------
# Simulation helpers
# --------------------------------------------------------------------------
def start_clock(sig, period_ns=3.33):
    """300 MHz clock; works with cocotb 1.x and 2.x."""
    r = Clock(sig, period_ns, "ns").start()
    if inspect.iscoroutine(r):
        cocotb.start_soon(r)


def bus_bytes(dut, feed="a"):
    """AXI4-Stream width in bytes, read from the DUT port."""
    return len(getattr(dut, f"s_axis_{feed}_tdata")) // 8


async def reset(dut, cycles=3):
    dut.rst_n.value = 0
    for f in ("a", "b"):
        getattr(dut, f"s_axis_{f}_tvalid").value = 0
        getattr(dut, f"s_axis_{f}_tdata").value = 0
        getattr(dut, f"s_axis_{f}_tkeep").value = 0
        getattr(dut, f"s_axis_{f}_tlast").value = 0
    for _ in range(cycles):
        await RisingEdge(dut.clk)
    dut.rst_n.value = 1
    await RisingEdge(dut.clk)


class CycleCounter:
    def __init__(self, clk):
        self.clk, self.now = clk, 0
        cocotb.start_soon(self._run())

    async def _run(self):
        while True:
            await RisingEdge(self.clk)
            self.now += 1


def now_ps():
    return get_sim_time("ps")


def to_beats(raw, nbytes):
    """Split a packet into AXI4-Stream beats: (tdata int, tkeep int, tlast).
    Byte i of a beat goes on lane i (tdata[8*i +: 8]); last beat may be partial."""
    beats = []
    for o in range(0, len(raw), nbytes):
        chunk = raw[o:o + nbytes]
        beats.append((int.from_bytes(chunk, "little"), (1 << len(chunk)) - 1,
                      int(o + nbytes >= len(raw))))
    return beats


async def drive_feed(dut, feed, pkts, start_delay=0, drop=(), ifg=1, wire_log=None):
    """AXI4-Stream master for one feed, one beat (bus width) per clock.
    A beat is transferred on the rising edge where tvalid & tready are high
    (tready sampled mid-cycle).
    wire_log[seq] = [first-beat edge, last-beat edge, feed] (ps) for the
    EARLIEST feed to deliver each packet."""
    clk = dut.clk
    nbytes = bus_bytes(dut, feed)
    tvalid = getattr(dut, f"s_axis_{feed}_tvalid")
    tdata = getattr(dut, f"s_axis_{feed}_tdata")
    tkeep = getattr(dut, f"s_axis_{feed}_tkeep")
    tlast = getattr(dut, f"s_axis_{feed}_tlast")
    tready = getattr(dut, f"s_axis_{feed}_tready")

    for _ in range(start_delay):
        await RisingEdge(clk)

    for p in pkts:
        beats = to_beats(p["bytes"], nbytes)
        if p["seq"] in drop:          # packet lost on this feed: wire stays
            for _ in range(len(beats) + ifg):          # busy for its duration
                await RisingEdge(clk)
            continue
        for i, (d, k, l) in enumerate(beats):
            tvalid.value = 1
            tdata.value = d
            tkeep.value = k
            tlast.value = l
            while True:
                await FallingEdge(clk)
                rdy = tready.value == 1
                await RisingEdge(clk)
                if rdy:
                    break
            if wire_log is not None:
                if i == 0 and p["seq"] not in wire_log:
                    wire_log[p["seq"]] = [now_ps(), None, feed]
                if l and wire_log[p["seq"]][2] == feed:
                    wire_log[p["seq"]][1] = now_ps()
        tvalid.value = 0
        tlast.value = 0
        tkeep.value = 0
        for _ in range(ifg):
            await RisingEdge(clk)


async def monitor_axis(clk, tvalid, tready, tdata, tkeep, tlast, packets_out):
    """Reassembles AXIS packets (by tlast, honouring tkeep) into packets_out."""
    cur = bytearray()
    nbytes = len(tdata) // 8
    while True:
        await FallingEdge(clk)
        if tvalid.value == 1 and tready.value == 1:
            d, k = int(tdata.value), int(tkeep.value)
            for i in range(nbytes):
                if (k >> i) & 1:
                    cur.append((d >> (8 * i)) & 0xFF)
            if tlast.value == 1:
                packets_out.append(bytes(cur))
                cur = bytearray()


def system_event(ts, code=b"O"):
    """12-byte ITCH 'S' System Event message (shortest ITCH message)."""
    return b"S" + struct.pack(">HH", 0, 0) + ts.to_bytes(6, "big") + code


def with_short_msgs(msgs, every=3):
    """Insert an 'S' message after every `every`-th message: creates beats
    holding two message ends (exercises the 128-bit framing path)."""
    out = []
    for i, m in enumerate(msgs):
        out.append(m)
        if i % every == every - 1:
            out.append(system_event(int.from_bytes(m[5:11], "big")))
    return out


# --------------------------------------------------------------------------
# Golden order book + strategy (mirror of order_book.sv / hft_strategy.sv)
# --------------------------------------------------------------------------
AAPL_LOCATE = 14
CLK_NS = 3.33
TICK, IMB_RATIO, MIN_SPREAD_TICKS, MAX_TAKE, QUOTE_QTY = 100, 3, 2, 100, 100
ACTIONS = ["HOLD", "BUY", "SELL", "QUOTE"]


def golden_strategy(b):
    """b: dict with bid_present/bid_px/bid_qty/ask_*  -> (action, bid_px, ask_px, qty)."""
    if not (b["bid_present"] and b["ask_present"]) or b["bid_px"] >= b["ask_px"]:
        return (0, 0, 0, 0)
    if b["bid_qty"] >= IMB_RATIO * b["ask_qty"]:
        return (1, 0, b["ask_px"], min(b["ask_qty"], MAX_TAKE))
    if b["ask_qty"] >= IMB_RATIO * b["bid_qty"]:
        return (2, b["bid_px"], 0, min(b["bid_qty"], MAX_TAKE))
    if b["ask_px"] - b["bid_px"] >= MIN_SPREAD_TICKS * TICK:
        return (3, b["bid_px"] + TICK, b["ask_px"] - TICK, QUOTE_QTY)
    return (0, 0, 0, 0)


def golden_book(decoded, locate=AAPL_LOCATE, slots=64):
    """Replays decoded messages; returns (per-message BBO+decision list, stats)."""
    book, miss, overflow, out = {}, 0, 0, []
    for d in decoded:
        t = d["type"]
        if d["locate"] == locate:
            if t in "AF":
                if len(book) < slots:
                    book[d["ref"]] = [d["buy"], d["price"], d["shares"]]
                else:
                    overflow += 1
            elif t in "ECXDU":
                o = book.get(d["ref"])
                if o is None:
                    miss += 1
                elif t == "D":
                    del book[d["ref"]]
                elif t == "U":
                    del book[d["ref"]]
                    book[d["new_ref"]] = [o[0], d["price"], d["shares"]]
                elif o[2] <= d["shares"]:
                    del book[d["ref"]]
                else:
                    o[2] -= d["shares"]
        b = dict(seq=d["seq"], type=t, live=len(book))
        for side, buy, pick in (("bid", 1, max), ("ask", 0, min)):
            pxs = [o[1] for o in book.values() if o[0] == buy]
            b[f"{side}_present"] = int(bool(pxs))
            b[f"{side}_px"] = pick(pxs) if pxs else 0
            b[f"{side}_qty"] = sum(o[2] for o in book.values()
                                   if o[0] == buy and o[1] == b[f"{side}_px"]) if pxs else 0
        b["action"], b["dbid"], b["dask"], b["dqty"] = golden_strategy(b)
        out.append(b)
    return out, dict(miss=miss, overflow=overflow, live=len(book))
