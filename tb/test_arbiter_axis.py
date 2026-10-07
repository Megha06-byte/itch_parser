"""Standalone test for arbiter_axis (run with: make TOP=arb).

Feeds A and B carry identical MoldUDP64 packets (built from aapl_messages.hex);
B is delayed by 4 cycles of switch jitter. Bus width comes from DATA_W. The output stream must contain every
packet exactly once, byte-for-byte, in sequence order.
"""
import cocotb
from cocotb.triggers import RisingEdge

import tb_common as T


async def run(dut, drop_a=(), drop_b=(), delay_b=4):
    T.start_clock(dut.clk)
    dut.m_axis_tready.value = 1
    await T.reset(dut)

    pkts = T.build_mold_packets(T.load_messages())
    exp_pkts, _ = T.expected_results(pkts, set(drop_a) & set(drop_b))
    out = []
    cocotb.start_soon(T.monitor_axis(dut.clk, dut.m_axis_tvalid, dut.m_axis_tready,
                                     dut.m_axis_tdata, dut.m_axis_tkeep, dut.m_axis_tlast, out))
    ta = cocotb.start_soon(T.drive_feed(dut, "a", pkts, 0, drop_a))
    tb = cocotb.start_soon(T.drive_feed(dut, "b", pkts, delay_b, drop_b))
    await ta
    await tb
    for _ in range(400):
        await RisingEdge(dut.clk)

    assert len(out) == len(exp_pkts), f"{len(out)} packets out, expected {len(exp_pkts)}"
    for i, (got, exp) in enumerate(zip(out, exp_pkts)):
        assert got == exp["bytes"], (f"packet {i} (seq {exp['seq']}) mismatch\n"
                                     f"got {got.hex()}\nexp {exp['bytes'].hex()}")
    dut._log.info(f"PASS: {len(out)} packets, byte-exact | "
                  f"dup drops={int(dut.dup_drop_count.value)} gaps={int(dut.gap_count.value)}")


@cocotb.test()
async def test_axis_arbiter_verification(dut):
    """Both feeds complete, B jittered by 4 cycles."""
    await run(dut)


@cocotb.test()
async def test_axis_arbiter_a_loss(dut):
    """Feed A loses every 3rd packet; B fills the holes."""
    pkts = T.build_mold_packets(T.load_messages())
    await run(dut, drop_a={p["seq"] for i, p in enumerate(pkts) if i % 3 == 0})
