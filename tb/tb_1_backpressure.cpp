#include "Vmain.h"
#include "verilated.h"
#include "mold_packet_builder.h"
#include <cassert>
#include <iostream>

struct SimCtx {
    Vmain* top;
    uint64_t tick = 0;

    explicit SimCtx(Vmain* t) : top(t) {}

    void step_cycle() {
        top->clk = 0;
        top->eval();
        ++tick;

        top->clk = 1;
        top->eval();
        ++tick;
    }

    void reset() {
        top->rst_n = 0;
        top->a_in_valid = 0; top->a_in_byte = 0; top->a_in_pkt_start = 0; top->a_in_seq = 0; top->a_in_msg_cnt = 0;
        top->b_in_valid = 0; top->b_in_byte = 0; top->b_in_pkt_start = 0; top->b_in_seq = 0; top->b_in_msg_cnt = 0;
        top->frame_out_ready = 1;
        top->dec_out_ready = 1;
        for (int i = 0; i < 4; ++i) step_cycle();
        top->rst_n = 1;
        step_cycle();
    }
};

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    std::string hex_file = (argc > 1) ? argv[1] : "itch_sample.hex";
    auto itch_msgs = load_itch_hex_lines(hex_file);
    assert(!itch_msgs.empty());

    auto* top = new Vmain;
    SimCtx sim(top);
    sim.reset();

    // Build packets of 2 ITCH messages each (each message advances sequence by 1)
    std::vector<MoldPacket> pkts;
    uint64_t next_seq = 1;
    for (size_t i = 0; i + 1 < itch_msgs.size() && pkts.size() < 12; i += 2) {
        pkts.push_back(build_mold_packet(next_seq, {itch_msgs[i], itch_msgs[i + 1]}));
        next_seq += 2;
    }

    size_t pkt_idx = 0;
    size_t byte_idx = 0;
    uint64_t accepted_bytes_a = 0;
    uint64_t decoded_msgs = 0;
    int cycle = 0;

    while (pkt_idx < pkts.size() || cycle < 400) {
        // Apply backpressure on downstream decoder & framer during middle window
        bool stall_window = (cycle >= 40 && cycle <= 140);
        top->dec_out_ready   = stall_window ? ((cycle % 5 == 0) ? 1 : 0) : 1;
        top->frame_out_ready = stall_window ? ((cycle % 7 == 0) ? 1 : 0) : 1;

        if (pkt_idx < pkts.size()) {
            const auto& p = pkts[pkt_idx];
            top->a_in_valid     = 1;
            top->a_in_byte      = p.wire_bytes[byte_idx];
            top->a_in_pkt_start = (byte_idx == 0) ? 1 : 0;
            top->a_in_seq       = p.seq;
            top->a_in_msg_cnt   = p.msg_count;
        } else {
            top->a_in_valid = 0;
            top->a_in_pkt_start = 0;
        }

        top->b_in_valid = 0;
        top->b_in_pkt_start = 0;

        // Evaluate combinational readies before clock edge
        top->clk = 0;
        top->eval();

        bool a_fire = (top->a_in_valid && top->a_in_ready);
        bool dec_fire = (top->dec_out_valid && top->dec_out_ready);

        sim.step_cycle();
        ++cycle;

        if (a_fire) {
            ++accepted_bytes_a;
            ++byte_idx;
            if (byte_idx >= pkts[pkt_idx].wire_bytes.size()) {
                byte_idx = 0;
                ++pkt_idx;
            }
        }
        if (dec_fire) {
            ++decoded_msgs;
        }
        if (pkt_idx == pkts.size() && decoded_msgs >= pkts.size() * 2 && !top->dec_out_valid) {
            break;
        }
    }

    std::cout << "[TB1 Backpressure] A_bytes_accepted=" << accepted_bytes_a
              << " decoded_msgs=" << decoded_msgs
              << " mon_msg_cnt=" << top->mon_msg_cnt
              << " mon_stall_cnt=" << top->mon_stall_cnt
              << " mon_err_cnt=" << top->mon_err_cnt << "\n";

    assert(pkt_idx == pkts.size());
    assert(decoded_msgs == pkts.size() * 2);
    assert(top->mon_msg_cnt == decoded_msgs);
    assert(top->mon_stall_cnt > 0);
    assert(top->mon_err_cnt == 0);

    top->final();
    delete top;
    return 0;
}