"""Randomized stress test for order_book.sv alone (run with: make TOP=book).

Drives decoded ITCH messages straight into the book at 128-bit line rate
(each message spaced by its true wire length / 16 bytes per cycle - the
fastest the parser can deliver), and checks every BBO pulse against the
Python reference book (tb_common.golden_book): best bid/ask price + size, live
order count and sequence number, plus final miss / overflow counters.

The generator deliberately creates the hard cases:
  * add followed immediately by execute/cancel/delete/replace of that order
    (S1 <- S2 CAM forwarding)
  * replace (U = remove + add, two level ops) followed by use of the new ref
  * many orders on a few prices -> same-level hits back to back
    (S3 same-side hazard stall)
  * level inserts/deletes at the top, middle and bottom of each side
  * references to unknown orders (misses), other symbols and trade msgs (nops)
"""
import random

import cocotb
from cocotb.triggers import FallingEdge, RisingEdge

import tb_common as T

LOC = T.AAPL_LOCATE
BID_PX = [1_000_000 - 100 * i for i in range(24)]      # 24 bid prices
ASK_PX = [1_000_100 + 100 * i for i in range(24)]      # 24 ask prices (<= 32 levels)
MAX_LIVE = 56                                           # < 64 order slots


def gen_messages(n, seed):
    rnd = random.Random(seed)
    live = {}                       # ref -> [buy, px, qty]
    next_ref, seq, out = 1000, 1, []
    recent = []                     # recently touched refs (for back-to-back hazards)

    def msg(t, **kw):
        nonlocal seq
        d = dict(type=t, seq=seq, locate=LOC, timestamp=0, ref=0, new_ref=0,
                 buy=0, shares=0, price=0, stock=0, match=0)
        d.update(kw)
        seq += 1
        out.append(d)

    def pick_ref():
        if recent and rnd.random() < 0.5:
            r = recent[-1]
            if r in live:
                return r
        return rnd.choice(list(live))

    while len(out) < n:
        r = rnd.random()
        if not live or (r < 0.40 and len(live) < MAX_LIVE):
            buy = rnd.random() < 0.5
            # bias to few prices -> many same-level collisions
            pool = BID_PX if buy else ASK_PX
            px = rnd.choice(pool[:6]) if rnd.random() < 0.6 else rnd.choice(pool)
            q = rnd.choice([1, 5, 100, 200, 300, 1000])
            ref = next_ref
            next_ref += rnd.randint(1, 3)
            live[ref] = [int(buy), px, q]
            recent.append(ref)
            msg(rnd.choice("AF"), ref=ref, buy=int(buy), shares=q, price=px,
                stock=int.from_bytes(b"AAPL    ", "big"))
        elif r < 0.60:
            ref = pick_ref()
            o = live[ref]
            sh = o[2] if rnd.random() < 0.4 else rnd.randint(1, o[2])
            msg(rnd.choice("ECX"), ref=ref, shares=sh)
            o[2] -= sh
            if o[2] == 0:
                del live[ref]
        elif r < 0.75:
            ref = pick_ref()
            del live[ref]
            msg("D", ref=ref)
        elif r < 0.87:
            ref = pick_ref()
            o = live.pop(ref)
            pool = BID_PX if o[0] else ASK_PX
            nref = next_ref
            next_ref += 1
            npx, nq = rnd.choice(pool), rnd.choice([10, 100, 500])
            live[nref] = [o[0], npx, nq]
            recent.append(nref)
            msg("U", ref=ref, new_ref=nref, shares=nq, price=npx)
        elif r < 0.92:
            msg(rnd.choice("DE"), ref=999_999_999, shares=1)          # unknown order -> miss
        elif r < 0.96:
            msg("A", locate=LOC + 1, ref=next_ref, buy=1, shares=1, price=BID_PX[0])  # other symbol
            next_ref += 1
        else:
            msg("P", ref=0, buy=1, shares=100, price=BID_PX[0])        # trade: no book change
    return out


ITCH_LEN = {"A": 36, "F": 40, "E": 31, "C": 36, "X": 23, "D": 19, "U": 35, "P": 44}


async def drive(dut, msgs, rnd, gap_prob, line_rate_bytes=None):
    """gap_prob: chance of an idle cycle before each message.
    line_rate_bytes: if set, space messages by their true wire length
    (2-byte MoldUDP64 length + ITCH body) on a bus of that many bytes/cycle -
    the fastest the parser can ever deliver them."""
    t, cyc = 0.0, 0
    for d in msgs:
        if line_rate_bytes:
            t += (ITCH_LEN[d["type"]] + 2) / line_rate_bytes
            while cyc + 1 < t:
                dut.in_msg_valid.value = 0
                await RisingEdge(dut.clk)
                cyc += 1
        while rnd.random() < gap_prob:
            dut.in_msg_valid.value = 0
            await RisingEdge(dut.clk)
            cyc += 1
        dut.in_msg_valid.value = 1
        dut.in_msg_type.value = ord(d["type"])
        dut.in_stock_locate.value = d["locate"]
        dut.in_order_ref_num.value = d["ref"]
        dut.in_new_order_ref_num.value = d["new_ref"]
        dut.in_buy_sell.value = d["buy"]
        dut.in_shares.value = d["shares"]
        dut.in_price.value = d["price"]
        dut.in_seq_num.value = d["seq"]
        await RisingEdge(dut.clk)
        cyc += 1
    dut.in_msg_valid.value = 0
    return cyc


async def monitor(dut, out):
    while True:
        await FallingEdge(dut.clk)
        if dut.bbo_valid.value == 1:
            assert dut.dec_valid.value == 1, "dec_valid must coincide with bbo_valid"
            b = dict(seq=int(dut.bbo_seq_num.value), live=int(dut.bbo_live_orders.value),
                     bid_present=int(dut.bid_present.value), ask_present=int(dut.ask_present.value))
            for s in ("bid", "ask"):
                b[f"{s}_px"] = int(getattr(dut, f"best_{s}_px").value) if b[f"{s}_present"] else 0
                b[f"{s}_qty"] = int(getattr(dut, f"best_{s}_qty").value) if b[f"{s}_present"] else 0
            b.update(action=int(dut.dec_action.value), dbid=int(dut.dec_bid_px.value),
                     dask=int(dut.dec_ask_px.value), dqty=int(dut.dec_qty.value),
                     dseq=int(dut.dec_seq_num.value))
            out.append(b)


async def run(dut, n, seed, gap_prob, line_rate_bytes=None):
    T.start_clock(dut.clk)
    dut.rst_n.value = 0
    dut.in_msg_valid.value = 0
    dut.cfg_stock_locate.value = LOC
    for _ in range(3):
        await RisingEdge(dut.clk)
    dut.rst_n.value = 1
    await RisingEdge(dut.clk)

    msgs = gen_messages(n, seed)
    exp, stats = T.golden_book(msgs, LOC)
    got = []
    cocotb.start_soon(monitor(dut, got))
    cycles = await drive(dut, msgs, random.Random(seed + 1), gap_prob, line_rate_bytes)
    for _ in range(100):
        await RisingEdge(dut.clk)

    fields = ["seq", "live", "bid_present", "bid_px", "bid_qty", "ask_present", "ask_px", "ask_qty",
              "action", "dbid", "dask", "dqty"]
    for g in got:
        assert g["dseq"] == g["seq"], f"decision seq {g['dseq']} != bbo seq {g['seq']}"
    assert len(got) == len(exp), f"{len(got)} BBO pulses, expected {len(exp)}"
    for i, (g, e) in enumerate(zip(got, exp)):
        bad = [f for f in fields if g[f] != e[f]]
        assert not bad, (f"BBO {i} after msg seq {e['seq']} '{e['type']}' mismatch {bad}\n"
                         f" got {g}\n exp { {k: e[k] for k in fields} }\n"
                         f" recent msgs: {msgs[max(0, i-3):i+1]}")
    assert int(dut.miss_count.value) == stats["miss"], \
        f"miss_count {int(dut.miss_count.value)} != {stats['miss']}"
    assert int(dut.overflow_count.value) == stats["overflow"], \
        f"overflow_count {int(dut.overflow_count.value)} != {stats['overflow']}"
    tally = {}
    for d in msgs:
        tally[d["type"]] = tally.get(d["type"], 0) + 1
    dut._log.info(f"PASS: {n} msgs in {cycles} cycles ({n / cycles:.2f} msg/cycle), "
                  f"{len(got)} BBOs exact | "
                  f"types {tally} | misses {stats['miss']} | final live {stats['live']}")


@cocotb.test()
async def test_book_line_rate_128(dut):
    """5000 random messages at 128-bit line rate (fastest possible input)."""
    await run(dut, 5000, seed=1, gap_prob=0.0, line_rate_bytes=16)


@cocotb.test()
async def test_book_line_rate_128_seed2(dut):
    """Another 5000 at 128-bit line rate, different seed."""
    await run(dut, 5000, seed=42, gap_prob=0.0, line_rate_bytes=16)


@cocotb.test()
async def test_book_random_gaps(dut):
    """5000 random messages with random idle cycles between them."""
    await run(dut, 5000, seed=7, gap_prob=0.4)
