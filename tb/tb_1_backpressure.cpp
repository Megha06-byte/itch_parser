// #include "Vmain.h"
// #include "verilated.h"
// #include "synthetic_itch.h"
// #include <cassert>
// #include <iostream>
// #include <vector>

// struct DecBeat {
//     bool     valid = false;
//     uint8_t  type = 0;
//     uint16_t locate = 0;
//     uint64_t order_ref = 0;
//     uint32_t shares = 0;
//     uint32_t price = 0;
//     uint16_t len = 0;
// };

// int main(int argc, char** argv) {
//     Verilated::commandArgs(argc, argv);

//     std::vector<MoldPacket> pkts;
//     uint64_t seq = 1;
//     for (int p = 0; p < 16; ++p) {
//         auto m1 = make_itch_add(14, p, 34200000000000ULL + p, 10000ULL + p * 2, 'B', 100 + p * 10, "AAPL    ", 1500000 + p * 500);
//         auto m2 = make_itch_exec(14, p, 34200000000500ULL + p, 10001ULL + p * 2, 50 + p * 5, 9000ULL + p);
//         pkts.push_back(build_mold_packet(seq, {m1, m2}));
//         seq += 2;
//     }

//     auto* top = new Vmain;
//     top->rst_n = 0; top->clk = 0;
//     top->a_in_valid = 0; top->b_in_valid = 0;
//     top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
//     top->dec_out_ready = 1; top->frame_out_ready = 1;
//     for (int i = 0; i < 6; ++i) { top->clk = !top->clk; top->eval(); }
//     top->rst_n = 1;

//     size_t pkt_idx = 0, byte_idx = 0;
//     uint64_t accepted_in_bytes = 0, decoded_msgs = 0, stalled_cycles = 0;
//     DecBeat held{};

//     for (int cyc = 0; cyc < 4000; ++cyc) {
//         top->dec_out_ready   = (cyc >= 40 && cyc <= 260) ? 0 : 1;
//         top->frame_out_ready = 1;

//         if (pkt_idx < pkts.size()) {
//             top->a_in_valid     = 1;
//             top->a_in_byte      = pkts[pkt_idx].wire_bytes[byte_idx];
//             top->a_in_pkt_start = (byte_idx == 0) ? 1 : 0;
//             top->a_in_seq       = pkts[pkt_idx].seq;
//             top->a_in_msg_cnt   = pkts[pkt_idx].msg_count;
//         } else {
//             top->a_in_valid = 0; top->a_in_pkt_start = 0;
//         }
//         top->b_in_valid = 0; top->b_in_pkt_start = 0;

//         top->clk = 0;
//         top->eval();

//         // 1. Check current decode output stays valid & unchanged while dec_out_ready == 0
//         if (held.valid) {
//             assert(top->dec_out_valid == 1);
//             assert(top->msg_type      == held.type);
//             assert(top->stock_locate  == held.locate);
//             assert(top->order_ref     == held.order_ref);
//             assert(top->shares        == held.shares);
//             assert(top->price         == held.price);
//             assert(top->msg_len_out   == held.len);
//         }

//         if (top->dec_out_valid && !top->dec_out_ready) {
//             ++stalled_cycles;
//         }

//         bool a_fire   = top->a_in_valid && top->a_in_ready;
//         bool dec_fire = top->dec_out_valid && top->dec_out_ready;
//         if (dec_fire) ++decoded_msgs;

//         held.valid = (top->dec_out_valid && !top->dec_out_ready);
//         if (held.valid) {
//             held = {true, top->msg_type, top->stock_locate, top->order_ref, top->shares, top->price, top->msg_len_out};
//         }

//         top->clk = 1;
//         top->eval();

//         // 2. Check new incoming bytes are still accepted (buffered in FIFO) even while dec_out_ready == 0
//         if (a_fire) {
//             ++accepted_in_bytes;
//             ++byte_idx;
//             if (byte_idx >= pkts[pkt_idx].wire_bytes.size()) {
//                 byte_idx = 0;
//                 ++pkt_idx;
//             }
//         }

//         if (pkt_idx == pkts.size() && decoded_msgs == 32 && !top->dec_out_valid) break;
//     }

//     assert(stalled_cycles > 0);
//     assert(accepted_in_bytes > 0);
//     assert(decoded_msgs == 32);

//     std::cout << "PASS: stalled_cycles=" << stalled_cycles
//               << " accepted_in_bytes=" << accepted_in_bytes
//               << " decoded_msgs=" << decoded_msgs << "\n";

//     top->final();
//     delete top;
//     return 0;
// }


#include "Vmain.h"
#include "verilated.h"
#include "synthetic_itch.h"
#include <cassert>
#include <cstdint>
#include <deque>
#include <iostream>
#include <vector>

struct FrameBeat {
    uint64_t data = 0;
    uint8_t  keep = 0;
    uint8_t  last = 0;
};

static std::deque<FrameBeat> build_expected_frames(const std::vector<uint8_t>& itch_bytes,
                                                   const std::vector<size_t>& msg_ends) {
    std::deque<FrameBeat> q;
    size_t end_idx = 0;
    uint64_t cur_data = 0;
    uint8_t cur_keep = 0;
    int lane = 0;

    for (size_t i = 0; i < itch_bytes.size(); ++i) {
        cur_data |= (static_cast<uint64_t>(itch_bytes[i]) << (lane * 8));
        cur_keep |= static_cast<uint8_t>(1u << lane);
        ++lane;

        bool msg_end = (end_idx < msg_ends.size() && i == msg_ends[end_idx]);
        if (msg_end) ++end_idx;

        if (lane == 8 || msg_end) {
            q.push_back(FrameBeat{cur_data, cur_keep, static_cast<uint8_t>(msg_end ? 1 : 0)});
            cur_data = 0;
            cur_keep = 0;
            lane = 0;
        }
    }
    return q;
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);

    std::vector<MoldPacket> pkts;
    std::vector<uint8_t> itch_bytes;
    std::vector<size_t> msg_ends;
    uint64_t seq = 1;

    for (int p = 0; p < 16; ++p) {
        auto m1 = make_itch_add(14, p, 34200000000000ULL + p, 10000ULL + p * 2, 'B', 100 + p * 10, "AAPL    ", 1500000 + p * 500);
        auto m2 = make_itch_exec(14, p, 34200000000500ULL + p, 10001ULL + p * 2, 50 + p * 5, 9000ULL + p);

        itch_bytes.insert(itch_bytes.end(), m1.begin(), m1.end());
        msg_ends.push_back(itch_bytes.size() - 1);

        itch_bytes.insert(itch_bytes.end(), m2.begin(), m2.end());
        msg_ends.push_back(itch_bytes.size() - 1);

        pkts.push_back(build_mold_packet(seq, {m1, m2}));
        seq += 2;
    }

    auto exp_frames = build_expected_frames(itch_bytes, msg_ends);
    const size_t total_exp_frames = exp_frames.size();

    auto* top = new Vmain;
    top->rst_n = 0; top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->dec_out_ready = 1; top->frame_out_ready = 1;
    for (int i = 0; i < 6; ++i) { top->clk = !top->clk; top->eval(); }
    top->rst_n = 1;

    size_t pkt_idx = 0, byte_idx = 0;
    uint64_t accepted_in_bytes = 0, accepted_beats = 0, stalled_cycles = 0, last_beats = 0;

    bool have_stalled_beat = false;
    FrameBeat stalled_beat{};

    for (int cyc = 0; cyc < 5000; ++cyc) {
        top->frame_out_ready = (cyc >= 30 && cyc <= 220) ? 0 : 1;
        top->dec_out_ready   = 1;

        if (pkt_idx < pkts.size()) {
            top->a_in_valid     = 1;
            top->a_in_byte      = pkts[pkt_idx].wire_bytes[byte_idx];
            top->a_in_pkt_start = (byte_idx == 0) ? 1 : 0;
            top->a_in_seq       = pkts[pkt_idx].seq;
            top->a_in_msg_cnt   = pkts[pkt_idx].msg_count;
        } else {
            top->a_in_valid = 0; top->a_in_pkt_start = 0;
        }
        top->b_in_valid = 0; top->b_in_pkt_start = 0;

        top->clk = 0;
        top->eval();

        // 1. Stall hold check FIRST
        if (top->frame_out_valid && !top->frame_out_ready) {
            ++stalled_cycles;
            if (!have_stalled_beat) {
                stalled_beat = FrameBeat{top->frame_out_data, top->frame_out_keep, top->frame_out_last};
                have_stalled_beat = true;
            } else {
                assert(top->frame_out_data == stalled_beat.data);
                assert(top->frame_out_keep == stalled_beat.keep);
                assert(top->frame_out_last == stalled_beat.last);
            }
        } else {
            have_stalled_beat = false;
        }

        bool a_fire     = top->a_in_valid && top->a_in_ready;
        bool frame_fire = top->frame_out_valid && top->frame_out_ready;

        // 2. Accepted beat check NEXT
        if (frame_fire) {
            ++accepted_beats;
            if (top->frame_out_last) ++last_beats;

            assert(!exp_frames.empty());
            FrameBeat exp = exp_frames.front();
            exp_frames.pop_front();

            if (top->frame_out_data != exp.data ||
                top->frame_out_keep != exp.keep ||
                top->frame_out_last != exp.last) {
                std::cerr << "FRAME MISMATCH cyc=" << cyc
                          << " beat=" << accepted_beats
                          << " pkt=" << pkt_idx << " b_idx=" << byte_idx
                          << " in_bytes=" << accepted_in_bytes
                          << " got_data=0x" << std::hex << top->frame_out_data
                          << " exp_data=0x" << exp.data
                          << " got_keep=0x" << (int)top->frame_out_keep
                          << " exp_keep=0x" << (int)exp.keep
                          << " got_last=" << (int)top->frame_out_last
                          << " exp_last=" << (int)exp.last << std::dec << "\n";
                assert(false);
            }
        }

        top->clk = 1;
        top->eval();

        if (a_fire) {
            ++accepted_in_bytes;
            ++byte_idx;
            if (byte_idx >= pkts[pkt_idx].wire_bytes.size()) {
                byte_idx = 0;
                ++pkt_idx;
            }
        }

        if (pkt_idx == pkts.size() && exp_frames.empty() && !top->frame_out_valid) {
            break;
        }
    }

    assert(stalled_cycles > 0);
    assert(last_beats > 0);
    assert(accepted_beats == total_exp_frames);
    assert(exp_frames.empty());

    std::cout << "PASS: stalled_cycles=" << stalled_cycles
              << " accepted_beats=" << accepted_beats
              << " last_beats=" << last_beats << "\n";

    top->final();
    delete top;
    return 0;
}