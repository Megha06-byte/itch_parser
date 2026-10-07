# ITCH 5.0 FPGA Market-Data Pipeline

A SystemVerilog FPGA pipeline that ingests the redundant NASDAQ A/B MoldUDP64
feeds, decodes TotalView-ITCH 5.0, maintains a limit order book and produces a
trading decision on every message. Verified cycle-accurately with cocotb against
Python reference models on one hour of real AAPL market data.

```
Feed A (AXI4-Stream) ─► ITCH parser A ─┐
                                        ├─► msg_dedup ─► order_book (4-stage) ─► best bid/ask
Feed B (AXI4-Stream) ─► ITCH parser B ─┘   (A/B per      (sorted price levels    + decision
                                            message)      + merged strategy)      same edge
```

## Results (64-bit AXI4-Stream)

| Metric | Value |
|---|---|
| Processing latency, message last byte → decision | **6 cycles** (same at 8/64/128-bit) |
| Message first byte → decision | 8–12 cycles, avg 10.1 |
| Packet first byte → decision | 11–27 cycles, avg 15.7 |
| Estimated Fmax (pre-place-and-route) | **~152 MHz** → 6 cycles ≈ **40 ns** |
| Throughput | one 8-byte beat per cycle, one book operation per cycle |

Estimated Fmax per block (Yosys `synth_xilinx`, UltraScale+, plus `synth/sta_estimate.py`):

| Block | Fmax (est.) |
|---|---|
| `itch_parser_axis` (64-bit) | ~158 MHz (~205 MHz at 8-bit) |
| `msg_dedup` | ~152 MHz |
| `order_book` + merged strategy | ~199 MHz (~256 MHz without the strategy) |

> Fmax figures are pre-P&R estimates from a simple delay model (roughly
> ±25–30 %), not Vivado timing sign-off. Latencies are measured in simulation
> and exclude MAC/PHY and order transmission.

### Optimization history

| Step | Change | Effect |
|---|---|---|
| 1 | Byte-serial arbiter + parser, CAM + comparator-tree book | 26 cycles, ~79–93 MHz |
| 2 | 64-bit AXI4-Stream datapath (`tkeep`/`tlast`), lane-offset framing | 8× bytes/clock; 26 → 8 cycles |
| 3 | Sorted price-level book, 4-stage pipeline, stall-free hazard correction | book ~96 → ~256 MHz, LUTs 85.5k → 36k |
| 4 | Parallel per-feed decoding + message-level A/B de-dup (no header store-and-forward); strategy merged into book's last stage | 9 → 5 cycles at every width |
| 5 | Case-wise ITCH framing (per-lane fixed-size lookup) + 2-stage parser | parser ~79 → ~158 MHz (+1 cycle → 6) |
| 6 | Late-select / off-path status logic in de-dup | design ~140 → ~152 MHz |

## Repository layout

```
rtl/
  main.sv                top level: 2 parsers -> msg_dedup -> order_book
  itch_parser_axis.sv    MoldUDP64 + ITCH 5.0 parser (case-wise framing, 2 stages)
  msg_dedup.sv           message-level A/B line arbitration (sequence numbers, gap recovery)
  order_book.sv          CAM order table + sorted price levels + merged strategy
  legacy/                packet-level arbiter and stand-alone strategy (earlier design)
tb/
  tb_common.py           MoldUDP64 packetizer, AXI4-Stream drivers/monitors,
                         golden ITCH decoder, reference order book + strategy
  test_main.py           end-to-end scenarios (7) with latency measurement
  test_order_book.py     randomized order-book stress test (3 x 5000 messages)
  test_arbiter_axis.py   legacy packet arbiter test
  latency_report.py      cross-width latency table
  aapl_messages.hex      1 hour of AAPL ITCH 5.0 messages (one message per line)
synth/
  run_synth.sh           Yosys synth_xilinx (UltraScale+) for one module
  sta_estimate.py        bit-level static timing estimate on the mapped netlist
  trace.py               print the worst path cell by cell
```

## Running

Requirements: Python 3.9+, [cocotb](https://www.cocotb.org/) (`pip install cocotb`),
Icarus Verilog 12+. For timing estimates also Yosys and
[sv2v](https://github.com/zachjs/sv2v).

```bash
cd tb
make                    # end-to-end, 64-bit (7 scenarios)
make DATA_W=8           # or 128
make TOP=book           # order-book stress test
make sweep              # everything + latency table
make clean_all
```

`make` writes `decisions_<W>bit.csv` (best bid/ask, decision and latency for
every message).

Timing estimate for one module:

```bash
cd synth
./run_synth.sh itch_parser_axis parser64 DATA_W=64
python3 sta_estimate.py out/parser64.json
python3 trace.py out/parser64.json          # worst path, cell by cell
```

## Verification

- **End-to-end (`test_main.py`)**, at 8/64/128-bit: clean A/B with skew, single-feed
  loss, both feeds lossy, loss on both feeds (gap jump), line-rate bursts,
  symbol filter, short-message packing. Every decoded message, every best
  bid/ask and every decision is compared with the Python models.
- **Order book (`test_order_book.py`)**: 15,000 random messages (adds,
  executes, cancels, deletes, replaces, misses, other-symbol and trade
  messages) driven at 128-bit line rate and with random gaps; every BBO and
  decision is checked.

## Design notes

**Parser.** ITCH message types have fixed sizes, so the end of each message is
known from its type byte. Each byte lane looks up "if a type byte is here, the
message ends at lane i + LEN − 1" in a case table (offset arithmetic folded into
the constants); the beat-to-beat recurrence only selects one precomputed
answer. Bytes are routed into a message buffer and decoded in a second stage.

**A/B de-duplication.** Each parser reports, per beat, the range of sequence
numbers it completed (including non-order messages, so there are no holes). The
de-duplicator forwards each sequence number from whichever line delivered it
first, drops duplicates, buffers the leading line while waiting for a gap to be
filled, and jumps ahead after a timeout if both lines lost data.

**Order book.** A 64-slot CAM maps order references to (side, price, qty).
Each side keeps 32 price levels sorted best-first; an insert or delete is a
one-cycle parallel shift, so the best price is always level 0. Pipeline: CAM
lookup → order-table update → parallel level compare → parallel level apply.
Stale comparisons are corrected with the previous op's per-level move code
instead of stalling; the only bubble is a remove directly behind an op at the
same price on the same side.

**Strategy (demonstration only).** BUY if bid size ≥ 3× ask size, SELL if the
reverse, QUOTE one tick inside a spread of ≥ 2 ticks, else HOLD. Evaluated in
parallel on all 7 possible new tops of book and selected by the level update,
so the decision leaves on the same edge as the best bid/ask.

## Limitations / next steps

- Sized for the dataset: 64 live orders (the hour peaks at 45) and 32 price
  levels per side. A BRAM hash table would scale the order table.
- The parser trusts the ITCH type table and skips MoldUDP64 length fields; an
  unknown type ends parsing of that packet (counted as an error).
- No Ethernet/UDP layer or order-entry path; tick-to-trade would add MAC/PHY
  receive and transmit time.
- Toward 300 MHz: per-lane speculative parsing with message realignment,
  FIFO heads in distributed RAM, field-level early triggering.
