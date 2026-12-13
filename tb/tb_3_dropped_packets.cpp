#include "Vmain.h"
#include "verilated.h"
#include "mold_packet_builder.h"
#include <cassert>
#include <iostream>

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    std::string hex_file = (argc > 1) ? argv[1] : "itch_sample.hex";
    auto itch_msgs = load_itch_hex_lines(hex_file);
    assert(itch_msgs.size() >= 3);

    // Packet 1: seq = 1, 1 msg
    MoldPacket pkt1 = build_mold_packet(1, {itch_msgs[0]});
    // Packet 2 (seq = 2) is intentionally DROPPED
    // Packet 3: seq = 3, 1 msg -> gap expected (3 > expected 2)
    MoldPacket pkt3 = build_mold_packet(3, {itch_msgs[1]});
    // Packet 4: seq = 4, 1 msg -> in-order after resync (4 == expected 4)
    MoldPacket pkt4 = build_mold_packet(4, {itch_msgs[2]});

    std::vector<MoldPacket> queue = {pkt1, pkt3, pkt4};
    size_t p_idx = 0;
    size_t b_idx = 0;

    auto* top = new Vmain;
    top->rst_n = 0;
    top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->dec_out_ready = 1; top->frame_out_ready = 1;
    for (int i = 0; i < 6; ++i) {
        top->clk = !top->clk;
        top->eval();
    }
    top->rst_n = 1;

    uint64_t decoded_msgs = 0;
    uint64_t gap_assert_cycles = 0;

    for (int cyc = 0; cyc < 1000; ++cyc) {
        bool has_pkt = (p_idx < queue.size());
        top->a_in_valid     = has_pkt ? 1 : 0;
        top->a_in_byte      = has_pkt ? queue[p_idx].wire_bytes[b_idx] : 0;
        top->a_in_pkt_start = (has_pkt && b_idx == 0) ? 1 : 0;
        top->a_in_seq       = has_pkt ? queue[p_idx].seq : 0;
        top->a_in_msg_cnt   = has_pkt ? queue[p_idx].msg_count : 0;
        top->b_in_valid     = 0;
        top->b_in_pkt_start = 0;

        top->clk = 0;
        top->eval();
        bool a_fire   = top->a_in_valid && top->a_in_ready;
        bool dec_fire = top->dec_out_valid && top->dec_out_ready;
        if (top->seq_gap_out) ++gap_assert_cycles;

        top->clk = 1;
        top->eval();

        if (a_fire) {
            ++b_idx;
            if (b_idx >= queue[p_idx].wire_bytes.size()) {
                b_idx = 0;
                ++p_idx;
            }
        }
        if (dec_fire) ++decoded_msgs;

        if (!has_pkt && decoded_msgs == 3 && !top->dec_out_valid) break;
    }

    std::cout << "[TB3 Dropped Packets] decoded_msgs=" << decoded_msgs
              << " gap_assert_cycles=" << gap_assert_cycles
              << " mon_gap_cnt=" << top->mon_gap_cnt << "\n";

    assert(decoded_msgs == 3);
    assert(gap_assert_cycles > 0);
    assert(top->mon_gap_cnt >= 1);

    top->final();
    delete top;
    return 0;
}