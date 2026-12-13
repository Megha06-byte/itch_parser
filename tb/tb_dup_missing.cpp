#include "Vmain.h"
#include "verilated.h"
#include "synthetic_itch.h"
#include <algorithm>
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

struct DecMsg {
    uint8_t  msg_type = 0;
    uint16_t stock_locate = 0;
    uint64_t order_ref = 0;
    uint32_t shares = 0;
    uint32_t price = 0;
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
    std::deque<DecMsg> exp_msgs;
    uint64_t seq = 1;

    for (int p = 0; p < 16; ++p) {
        uint16_t loc1 = 14;
        uint64_t ref1 = 10000ULL + p * 2;
        uint32_t sh1  = 100 + p * 10;
        uint32_t pr1  = 1500000 + p * 500;
        auto m1 = make_itch_add(loc1, p, 34200000000000ULL + p, ref1, 'B', sh1, "AAPL    ", pr1);

        uint16_t loc2 = 14;
        uint64_t ref2 = 10001ULL + p * 2;
        uint32_t sh2  = 50 + p * 5;
        uint32_t pr2  = 9000ULL + p;
        auto m2 = make_itch_exec(loc2, p, 34200000000500ULL + p, ref2, sh2, pr2);

        itch_bytes.insert(itch_bytes.end(), m1.begin(), m1.end());
        msg_ends.push_back(itch_bytes.size() - 1);
        exp_msgs.push_back(DecMsg{'A', loc1, ref1, sh1, pr1});

        itch_bytes.insert(itch_bytes.end(), m2.begin(), m2.end());
        msg_ends.push_back(itch_bytes.size() - 1);
        exp_msgs.push_back(DecMsg{'E', loc2, ref2, sh2, 0});

        pkts.push_back(build_mold_packet(seq, {m1, m2}));
        seq += 2;
    }

    auto exp_frames = build_expected_frames(itch_bytes, msg_ends);
    const size_t total_exp_frames = exp_frames.size();
    const size_t total_exp_msgs   = exp_msgs.size();

    auto* top = new Vmain;
    top->rst_n = 0; top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->dec_out_ready = 1; top->frame_out_ready = 1;
    for (int i = 0; i < 6; ++i) { top->clk = !top->clk; top->eval(); }
    top->rst_n = 1;

    size_t pkt_idx = 0, byte_idx = 0;
    uint64_t accepted_in_bytes = 0, accepted_beats = 0, decoded_msgs = 0;
    uint64_t frame_stalls = 0, dec_stalls = 0;

    bool have_stalled_frame = false;
    FrameBeat stalled_frame{};

    bool have_stalled_dec = false;
    DecMsg stalled_dec{};

    for (int cyc = 0; cyc < 8000; ++cyc) {
        top->frame_out_ready = ((cyc >= 25 && cyc <= 140) || (cyc >= 320 && cyc <= 390)) ? 0 : 1;
        top->dec_out_ready   = ((cyc >= 80 && cyc <= 200) || (cyc >= 410 && cyc <= 470)) ? 0 : 1;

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

        // 1. Frame stall stability check FIRST
        if (top->frame_out_valid && !top->frame_out_ready) {
            ++frame_stalls;
            FrameBeat cur{top->frame_out_data, top->frame_out_keep, top->frame_out_last};
            if (!have_stalled_frame) {
                stalled_frame = cur;
                have_stalled_frame = true;
            } else {
                if (cur.data != stalled_frame.data ||
                    cur.keep != stalled_frame.keep ||
                    cur.last != stalled_frame.last) {
                    std::cerr << "FRAME STALL HOLD MISMATCH cyc=" << cyc
                              << " got_data=0x" << std::hex << cur.data
                              << " exp_data=0x" << stalled_frame.data
                              << " got_keep=0x" << (int)cur.keep
                              << " exp_keep=0x" << (int)stalled_frame.keep
                              << " got_last=" << (int)cur.last
                              << " exp_last=" << (int)stalled_frame.last << std::dec << "\n";
                    assert(false);
                }
            }
        } else {
            have_stalled_frame = false;
        }

        // 2. Decode stall stability check FIRST
        if (top->dec_out_valid && !top->dec_out_ready) {
            ++dec_stalls;
            DecMsg cur_dec{
                static_cast<uint8_t>(top->msg_type),
                static_cast<uint16_t>(top->stock_locate),
                static_cast<uint64_t>(top->order_ref),
                static_cast<uint32_t>(top->shares),
                static_cast<uint32_t>(top->price)
            };
            if (!have_stalled_dec) {
                stalled_dec = cur_dec;
                have_stalled_dec = true;
            } else {
                if (cur_dec.msg_type     != stalled_dec.msg_type ||
                    cur_dec.stock_locate != stalled_dec.stock_locate ||
                    cur_dec.order_ref    != stalled_dec.order_ref ||
                    cur_dec.shares       != stalled_dec.shares ||
                    cur_dec.price        != stalled_dec.price) {
                    std::cerr << "DEC STALL HOLD MISMATCH cyc=" << cyc << "\n";
                    assert(false);
                }
            }
        } else {
            have_stalled_dec = false;
        }

        bool a_fire     = top->a_in_valid && top->a_in_ready;
        bool frame_fire = top->frame_out_valid && top->frame_out_ready;
        bool dec_fire   = top->dec_out_valid && top->dec_out_ready;

        // 3. Accepted frame beat check
        if (frame_fire) {
            ++accepted_beats;
            if (exp_frames.empty()) {
                std::cerr << "DUPLICATE/EXTRA FRAME cyc=" << cyc
                          << " beat=" << accepted_beats
                          << " data=0x" << std::hex << top->frame_out_data
                          << " keep=0x" << (int)top->frame_out_keep
                          << " last=" << (int)top->frame_out_last << std::dec << "\n";
                assert(false);
            }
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

        // 4. Accepted decoded message check
        if (dec_fire) {
            ++decoded_msgs;
            if (exp_msgs.empty()) {
                std::cerr << "DUPLICATE/EXTRA DEC MSG cyc=" << cyc
                          << " msg=" << decoded_msgs << "\n";
                assert(false);
            }
            DecMsg exp = exp_msgs.front();
            exp_msgs.pop_front();
            if (top->msg_type     != exp.msg_type ||
                top->stock_locate != exp.stock_locate ||
                top->order_ref    != exp.order_ref ||
                top->shares       != exp.shares ||
                top->price        != exp.price) {
                std::cerr << "DEC MISMATCH cyc=" << cyc
                          << " msg=" << decoded_msgs
                          << " pkt=" << pkt_idx << " b_idx=" << byte_idx
                          << " in_bytes=" << accepted_in_bytes
                          << " got_type=" << (char)top->msg_type
                          << " (0x" << std::hex << (int)top->msg_type << ")"
                          << " exp_type=" << (char)exp.msg_type
                          << " (0x" << (int)exp.msg_type << ")" << std::dec
                          << " got_loc=" << top->stock_locate << " exp_loc=" << exp.stock_locate
                          << " got_ref=" << top->order_ref << " exp_ref=" << exp.order_ref
                          << " got_sh=" << top->shares << " exp_sh=" << exp.shares
                          << " got_pr=" << top->price << " exp_pr=" << exp.price << "\n";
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

        if (pkt_idx == pkts.size() &&
            exp_frames.empty() &&
            exp_msgs.empty() &&
            !top->frame_out_valid &&
            !top->dec_out_valid) {
            break;
        }
    }

    assert(frame_stalls > 0);
    assert(dec_stalls > 0);
    assert(accepted_beats == total_exp_frames);
    assert(exp_frames.empty());
    assert(decoded_msgs == total_exp_msgs);
    assert(exp_msgs.empty());

    std::cout << "PASS: in_bytes=" << accepted_in_bytes
              << " frame_stalls=" << frame_stalls
              << " dec_stalls=" << dec_stalls
              << " beats=" << accepted_beats << "/" << total_exp_frames
              << " msgs=" << decoded_msgs << "/" << total_exp_msgs << "\n";

    top->final();
    delete top;
    return 0;
}