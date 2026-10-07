"""End-to-end tests for main.sv:
   Feed A/B -> itch_parser_axis (x2, parallel) -> msg_dedup -> order_book
   (sorted price levels + merged strategy)

For every scenario, checked against Python reference models:
  1. decoded messages after A/B de-duplication: every order-book message,
     field by field, in sequence order, exactly once
  2. order book: best bid/ask price AND size after EVERY message
  3. strategy decision: action / prices / qty after every message
  4. counters: gaps, parse errors, book misses/overflow, live orders,
     no crossed/locked book
Plus latency for every message, in cycles and ns (300 MHz sim clock).
"""
import csv
import json
import os
from collections import Counter

import cocotb
from cocotb.triggers import FallingEdge, RisingEdge

import tb_common as T

PERIOD_PS = int(T.CLK_NS * 1000)
DEC_FIELDS = ["type", "seq", "locate", "timestamp", "ref", "new_ref",
              "buy", "shares", "price", "stock", "match"]


# --------------------------------------------------------------------------
# Monitors (sample mid-cycle; record the rising edge that produced the value)
# --------------------------------------------------------------------------
def edge_ps():
    return T.now_ps() - PERIOD_PS // 2


async def mon_parser(dut, out, t):
    while True:
        await FallingEdge(dut.clk)
        if dut.out_msg_valid.value == 1:
            d = dict(type=chr(int(dut.out_msg_type.value)),
                     seq=int(dut.out_seq_num.value),
                     locate=int(dut.out_stock_locate.value),
                     timestamp=int(dut.out_timestamp.value),
                     ref=int(dut.out_order_ref_num.value),
                     new_ref=int(dut.out_new_order_ref_num.value),
                     buy=int(dut.out_buy_sell.value),
                     shares=int(dut.out_shares.value),
                     price=int(dut.out_price.value),
                     stock=int(dut.out_stock_ticker.value),
                     match=int(dut.out_match_num.value))
            out.append(d)
            t[d["seq"]] = edge_ps()


async def mon_book(dut, out, t):
    while True:
        await FallingEdge(dut.clk)
        if dut.bbo_valid.value == 1:
            b = dict(seq=int(dut.bbo_seq_num.value),
                     live=int(dut.live_orders.value),
                     bid_present=int(dut.bid_present.value),
                     ask_present=int(dut.ask_present.value))
            for s in ("bid", "ask"):
                b[f"{s}_px"] = int(getattr(dut, f"best_{s}_px").value) if b[f"{s}_present"] else 0
                b[f"{s}_qty"] = int(getattr(dut, f"best_{s}_qty").value) if b[f"{s}_present"] else 0
            out.append(b)
            t[b["seq"]] = edge_ps()


async def mon_decision(dut, out, t):
    while True:
        await FallingEdge(dut.clk)
        if dut.dec_valid.value == 1:
            d = dict(seq=int(dut.dec_seq_num.value),
                     action=int(dut.dec_action.value),
                     dbid=int(dut.dec_bid_px.value),
                     dask=int(dut.dec_ask_px.value),
                     dqty=int(dut.dec_qty.value))
            out.append(d)
            t[d["seq"]] = edge_ps()


def cyc(ps):
    return round(ps / PERIOD_PS)


def stats(xs):
    return f"min {min(xs):>3} / avg {sum(xs)/len(xs):6.1f} / max {max(xs):>3} cycles " \
           f"({min(xs)*T.CLK_NS:.1f} / {sum(xs)/len(xs)*T.CLK_NS:.1f} / {max(xs)*T.CLK_NS:.1f} ns)"


def px(p):
    return f"{p/10000:.2f}" if p else "-"


# --------------------------------------------------------------------------
# Scenario runner
# --------------------------------------------------------------------------
async def run_scenario(dut, name, drop_a=(), drop_b=(), delay_a=0, delay_b=4,
                       ifg=1, pattern=T.MSGS_PER_PKT, locate=T.AAPL_LOCATE,
                       csv_out=None, msgs=None):
    T.start_clock(dut.clk)
    dut.cfg_stock_locate.value = locate
    await T.reset(dut)

    nbytes = T.bus_bytes(dut)
    msgs = msgs or T.load_messages()
    pkts = T.build_mold_packets(msgs, pattern)
    lost_both = set(drop_a) & set(drop_b)
    exp_pkts, exp_dec = T.expected_results(pkts, lost_both)
    exp_book, exp_bstat = T.golden_book(exp_dec, T.AAPL_LOCATE if locate == T.AAPL_LOCATE else locate)

    seqs_a = {p["seq"] for p in pkts} - set(drop_a)
    seqs_b = {p["seq"] for p in pkts} - set(drop_b)
    all_seqs = [p["seq"] for p in pkts]
    exp_dups = len(seqs_a & seqs_b)
    exp_gaps = sum(1 for i, s in enumerate(all_seqs)
                   if s in lost_both and (i == 0 or all_seqs[i - 1] not in lost_both))

    dut._log.info(f"=== {name}: {len(msgs)} msgs / {len(pkts)} pkts | A drops {len(drop_a)}, "
                  f"B drops {len(drop_b)}, both lose {len(lost_both)} | ifg={ifg} | bus {8*nbytes}-bit")

    arb_pkts, dec, book, act = [], [], [], []
    wire, t_dec, t_book, t_act = {}, {}, {}, {}
    cocotb.start_soon(mon_parser(dut, dec, t_dec))
    cocotb.start_soon(mon_book(dut, book, t_book))
    cocotb.start_soon(mon_decision(dut, act, t_act))

    ta = cocotb.start_soon(T.drive_feed(dut, "a", pkts, delay_a, drop_a, ifg, wire))
    tb = cocotb.start_soon(T.drive_feed(dut, "b", pkts, delay_b, drop_b, ifg, wire))
    await ta
    await tb
    for _ in range(400):
        await RisingEdge(dut.clk)

    errs = []

    def chk(cond, msg):
        if not cond:
            errs.append(msg)

    # 2. parser
    chk(len(dec) == len(exp_dec), f"parser: {len(dec)} msgs, expected {len(exp_dec)}")
    for i, (g, e) in enumerate(zip(dec, exp_dec)):
        bad = [f for f in DEC_FIELDS if g[f] != e[f]]
        if bad:
            errs.append(f"parser msg {i} mismatch {bad}\n got {g}\n exp {e}")
            break
    # 3. book
    chk(len(book) == len(exp_book), f"book: {len(book)} updates, expected {len(exp_book)}")
    bfields = ["seq", "live", "bid_present", "bid_px", "bid_qty", "ask_present", "ask_px", "ask_qty"]
    for i, (g, e) in enumerate(zip(book, exp_book)):
        bad = [f for f in bfields if g[f] != e[f]]
        if bad:
            errs.append(f"book after msg {i} (seq {e['seq']} '{e['type']}') mismatch {bad}\n"
                        f" got {g}\n exp { {k: e[k] for k in bfields} }")
            break
    # 4. strategy
    chk(len(act) == len(exp_book), f"strategy: {len(act)} decisions, expected {len(exp_book)}")
    afields = ["seq", "action", "dbid", "dask", "dqty"]
    for i, (g, e) in enumerate(zip(act, exp_book)):
        bad = [f for f in afields if g[f] != e[f]]
        if bad:
            errs.append(f"decision {i} (seq {e['seq']}) mismatch {bad}\n got {g}\n"
                        f" exp { {k: e[k] for k in afields} }")
            break
    # 5. counters / invariants
    for sig, exp in (("gap_count", exp_gaps),
                     ("parse_err_count", 0), ("msg_count", len(exp_dec)),
                     ("book_miss_count", exp_bstat["miss"]),
                     ("book_overflow_count", exp_bstat["overflow"]),
                     ("live_orders", exp_bstat["live"]), ("book_alert", 0)):
        got = int(getattr(dut, sig).value)
        chk(got == exp, f"{sig}={got}, expected {exp}")

    # ---------------- latency ----------------
    # Wire time of each message's LAST byte = edge of the beat that carried it
    # = packet first-beat edge + beat index (valid because the feed was never
    # stalled: checked per packet).
    msg_last, msg_first = {}, {}
    for p in exp_pkts:
        w = wire.get(p["seq"])
        nbeats = -(-len(p["bytes"]) // nbytes)
        if not w or w[1] is None or w[1] - w[0] != (nbeats - 1) * PERIOD_PS:
            continue
        off = 20
        for j, m in enumerate(p["msgs"]):
            off += 2 + len(m)
            msg_last[p["seq"] + j] = w[0] + ((off - 1) // nbytes) * PERIOD_PS
            msg_first[p["seq"] + j] = w[0]
    lat = {
        "packet first byte -> decision": [cyc(t_act[s] - msg_first[s]) for s in t_act if s in msg_first],
        "msg last byte     -> decision": [cyc(t_act[s] - msg_last[s]) for s in t_act if s in msg_last],
        "  msg last byte -> dedup out": [cyc(t_dec[s] - msg_last[s]) for s in t_dec if s in msg_last],
        "  parser out -> book BBO":      [cyc(t_book[s] - t_dec[s]) for s in t_book if s in t_dec],
        "  book BBO  -> decision":       [cyc(t_act[s] - t_book[s]) for s in t_act if s in t_book],
    }

    # ---------------- report ----------------
    dut._log.info(f"dedup out {len(dec)}/{len(exp_dec)} msgs "
                  f"{dict(Counter(d['type'] for d in dec))}")
    dut._log.info(f"book: {len(book)} updates, live={int(dut.live_orders.value)}, "
                  f"miss={int(dut.book_miss_count.value)}, overflow={int(dut.book_overflow_count.value)} | "
                  f"gaps={int(dut.gap_count.value)} dups={int(dut.dup_drop_count.value)}")
    dut._log.info(f"decisions: {dict(Counter(T.ACTIONS[a['action']] for a in act))}")
    for k, v in lat.items():
        if v:
            dut._log.info(f"latency {k:<34}: {stats(v)}")
    for b, a in list(zip(book, act))[-3:]:
        dut._log.info(f"  seq {b['seq']:>3}: bid {b['bid_qty']:>5} @ {px(b['bid_px']):>7} | "
                      f"ask {b['ask_qty']:>5} @ {px(b['ask_px']):>7} -> {T.ACTIONS[a['action']]} "
                      f"{a['dqty']} bid={px(a['dbid'])} ask={px(a['dask'])}")

    if csv_out:
        with open(csv_out, "w", newline="") as f:
            w = csv.writer(f)
            w.writerow(["seq", "msg_type", "live_orders", "bid_qty", "bid_px", "ask_qty", "ask_px",
                        "spread", "action", "order_bid_px", "order_ask_px", "order_qty",
                        "msg_last_byte_to_decision_cycles", "msg_last_byte_to_decision_ns"])
            types = {d["seq"]: d["type"] for d in dec}
            for b, a in zip(book, act):
                l = cyc(t_act[b["seq"]] - msg_last[b["seq"]]) if b["seq"] in msg_last else ""
                sp = b["ask_px"] - b["bid_px"] if b["bid_present"] and b["ask_present"] else ""
                w.writerow([b["seq"], types.get(b["seq"]), b["live"], b["bid_qty"], px(b["bid_px"]),
                            b["ask_qty"], px(b["ask_px"]), px(sp) if sp != "" else "",
                            T.ACTIONS[a["action"]], px(a["dbid"]), px(a["dask"]), a["dqty"],
                            l, f"{l * T.CLK_NS:.1f}" if l != "" else ""])
        dut._log.info(f"wrote {csv_out}")

    # latency summary for the cross-width comparison (make sweep)
    if os.environ.get("LAT_JSON"):
        rec = {"bus_bits": 8 * nbytes, "test": name, "passed": not errs,
               "packets": len(exp_pkts), "decisions": len(act)}
        for k, v in lat.items():
            if v:
                rec[k.strip()] = {"min": min(v), "avg": round(sum(v) / len(v), 2), "max": max(v)}
        with open(os.environ["LAT_JSON"], "a") as f:
            f.write(json.dumps(rec) + "\n")

    assert not errs, "\n".join(errs)
    dut._log.info(f"=== {name}: PASS")


# --------------------------------------------------------------------------
# Tests
# --------------------------------------------------------------------------
@cocotb.test()
async def test_clean_ab(dut):
    """Both feeds complete, B lags A by 4 cycles. Writes decisions.csv."""
    await run_scenario(dut, "clean A/B", csv_out=os.environ.get("DECISIONS_CSV", "decisions.csv"))


@cocotb.test()
async def test_feed_a_loss(dut):
    """Feed A loses every 5th packet; B must fill every hole."""
    pkts = T.build_mold_packets(T.load_messages())
    await run_scenario(dut, "feed A packet loss",
                       drop_a={p["seq"] for i, p in enumerate(pkts) if i % 5 == 2})


@cocotb.test()
async def test_both_lossy_b_leads(dut):
    """B leads by 6 cycles; both feeds lose (different) packets."""
    pkts = T.build_mold_packets(T.load_messages())
    drop_a = {p["seq"] for i, p in enumerate(pkts) if i % 4 == 1}
    drop_b = {p["seq"] for i, p in enumerate(pkts) if i % 7 == 3} - drop_a
    await run_scenario(dut, "both lossy, B leads", drop_a=drop_a, drop_b=drop_b,
                       delay_a=6, delay_b=0)


@cocotb.test()
async def test_gap_on_both_feeds(dut):
    """Packets lost on both feeds: gap reported, book stays consistent with
    what was actually received (executions on missing orders -> misses)."""
    pkts = T.build_mold_packets(T.load_messages())
    lost = {pkts[20]["seq"], pkts[21]["seq"], pkts[50]["seq"]}
    await run_scenario(dut, "gap on both feeds", drop_a=lost, drop_b=lost)


@cocotb.test()
async def test_line_rate_burst(dut):
    """Stress: 8 messages per packet, zero inter-packet gap (back-to-back)."""
    await run_scenario(dut, "line-rate burst", pattern=[8], ifg=0)


@cocotb.test()
async def test_symbol_filter(dut):
    """Book configured for another stock_locate: book must stay empty, all HOLD."""
    await run_scenario(dut, "symbol filter (locate 99)", locate=99)


@cocotb.test()
async def test_short_messages(dut):
    """12-byte 'S' system events mixed in (every 3rd message), 3 msgs/packet:
    on a 128-bit bus some beats hold two message ends."""
    msgs = T.with_short_msgs(T.load_messages(), every=3)
    await run_scenario(dut, "short 'S' messages mixed in", pattern=[3, 2, 4], msgs=msgs)
