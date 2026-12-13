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

struct DecMsg {
    uint8_t  msg_type = 0;
    uint16_t stock_locate = 0;
    uint64_t order_ref = 0;
    uint32_t shares = 0;
    uint32_t price = 0;
};

struct FeedItem {
    uint64_t seq;
    std::vector<uint8_t> itch_msg;
    DecMsg dec;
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

    // Logical sequence slots 1..8:
    // Both Feed A and Feed B carry identical seq = 1..8 (full duplicate overlap),
    // with varied payloads so any duplicate or wrong-feed emission is caught immediately.
    const int N_SLOTS = 8;
    std::vector<FeedItem> a_items, b_items;

    for (int s = 1; s <= N_SLOTS; ++s) {
        uint64_t seq = static_cast<uint64_t>(s);
        uint16_t loc = static_cast<uint16_t>(40 + s);
        uint64_t ref = 500000ULL + seq * 11ULL;
        uint32_t sh  = 250U * seq;
        uint32_t pr  = 2100000U + 5000U * seq;

        std::vector<uint8_t> msg;
        DecMsg dec{};
        if ((s % 2) == 1) {
            msg = make_itch_add(loc, static_cast<uint16_t>(s),
                                34200000500000ULL + seq, ref, 'S', sh, "MSFT    ", pr);
            dec = DecMsg{'A', loc, ref, sh, pr};
        } else {
            msg = make_itch_exec(loc, static_cast<uint16_t>(s),
                                 34200000600000ULL + seq, ref, sh, 99000ULL + seq);
            dec = DecMsg{'E', loc, ref, sh, 0};
        }

        a_items.push_back(FeedItem{seq, msg, dec});
        b_items.push_back(FeedItem{seq, msg, dec});
    }

    // Reference stream: each seq = 1..8 must appear exactly once
    std::vector<uint8_t> win_itch_bytes;
    std::vector<size_t> win_msg_ends;
    std::deque<DecMsg> exp_msgs;

    for (int s = 0; s < N_SLOTS; ++s) {
        win_itch_bytes.insert(win_itch_bytes.end(),
                              a_items[s].itch_msg.begin(),
                              a_items[s].itch_msg.end());
        win_msg_ends.push_back(win_itch_bytes.size() - 1);
        exp_msgs.push_back(a_items[s].dec);
    }

    auto exp_frames = build_expected_frames(win_itch_bytes, win_msg_ends);
    const size_t total_exp_frames = exp_frames.size();
    const size_t total_exp_msgs   = exp_msgs.size();

    std::vector<MoldPacket> a_pkts, b_pkts;
    for (const auto& item : a_items) a_pkts.push_back(build_mold_packet(item.seq, {item.itch_msg}));
    for (const auto& item : b_items) b_pkts.push_back(build_mold_packet(item.seq, {item.itch_msg}));

    auto* top = new Vmain;
    top->rst_n = 0; top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->dec_out_ready = 1; top->frame_out_ready = 1;
    for (int i = 0; i < 6; ++i) { top->clk = !top->clk; top->eval(); }
    top->rst_n = 1;

    size_t a_pkt = 0, a_byte = 0;
    size_t b_pkt = 0, b_byte = 0;
    uint64_t a_bytes_accepted = 0, b_bytes_accepted = 0;
    uint64_t accepted_beats = 0, decoded_msgs = 0;
    uint64_t frame_stalls = 0, dec_stalls = 0;

    bool have_stalled_frame = false;
    FrameBeat stalled_frame{};

    bool have_stalled_dec = false;
    DecMsg stalled_dec{};

    int cyc = 0;
    for (cyc = 0; cyc < 10000; ++cyc) {
        // Staggered output backpressure so both feeds contend while downstream stalls
        top->frame_out_ready = ((cyc >= 15 && cyc <= 65) || (cyc >= 150 && cyc <= 190)) ? 0 : 1;
        top->dec_out_ready   = ((cyc >= 40 && cyc <= 95)  || (cyc >= 175 && cyc <= 220)) ? 0 : 1;

        if (a_pkt < a_pkts.size()) {
            top->a_in_valid     = 1;
            top->a_in_byte      = a_pkts[a_pkt].wire_bytes[a_byte];
            top->a_in_pkt_start = (a_byte == 0) ? 1 : 0;
            top->a_in_seq       = a_pkts[a_pkt].seq;
            top->a_in_msg_cnt   = a_pkts[a_pkt].msg_count;
        } else {
            top->a_in_valid = 0; top->a_in_pkt_start = 0;
        }

        if (b_pkt < b_pkts.size()) {
            top->b_in_valid     = 1;
            top->b_in_byte      = b_pkts[b_pkt].wire_bytes[b_byte];
            top->b_in_pkt_start = (b_byte == 0) ? 1 : 0;
            top->b_in_seq       = b_pkts[b_pkt].seq;
            top->b_in_msg_cnt   = b_pkts[b_pkt].msg_count;
        } else {
            top->b_in_valid = 0; top->b_in_pkt_start = 0;
        }

        top->clk = 0;
        top->eval();

        // 1. Frame stall hold check
        if (top->frame_out_valid && !top->frame_out_ready) {
            ++frame_stalls;
            FrameBeat cur{top->frame_out_data, top->frame_out_keep, top->frame_out_last};
            if (!have_stalled_frame) {
                stalled_frame = cur;
                have_stalled_frame = true;
            } else if (cur.data != stalled_frame.data ||
                       cur.keep != stalled_frame.keep ||
                       cur.last != stalled_frame.last) {
                std::cerr << "FRAME STALL HOLD MISMATCH cyc=" << cyc << "\n";
                assert(false);
            }
        } else {
            have_stalled_frame = false;
        }

        // 2. Decode stall hold check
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
            } else if (cur_dec.msg_type     != stalled_dec.msg_type ||
                       cur_dec.stock_locate != stalled_dec.stock_locate ||
                       cur_dec.order_ref    != stalled_dec.order_ref ||
                       cur_dec.shares       != stalled_dec.shares ||
                       cur_dec.price        != stalled_dec.price) {
                std::cerr << "DEC STALL HOLD MISMATCH cyc=" << cyc << "\n";
                assert(false);
            }
        } else {
            have_stalled_dec = false;
        }

        bool a_fire     = top->a_in_valid && top->a_in_ready;
        bool b_fire     = top->b_in_valid && top->b_in_ready;
        bool frame_fire = top->frame_out_valid && top->frame_out_ready;
        bool dec_fire   = top->dec_out_valid && top->dec_out_ready;

        // 3. Accepted frame beat check (fails immediately if a duplicate beat arrives)
        if (frame_fire) {
            ++accepted_beats;
            if (exp_frames.empty()) {
                std::cerr << "DUPLICATE/EXTRA FRAME cyc=" << cyc
                          << " beat=" << accepted_beats << "\n";
                assert(false);
            }
            FrameBeat exp = exp_frames.front();
            exp_frames.pop_front();
            if (top->frame_out_data != exp.data ||
                top->frame_out_keep != exp.keep ||
                top->frame_out_last != exp.last) {
                std::cerr << "FRAME MISMATCH cyc=" << cyc
                          << " beat=" << accepted_beats
                          << " got_data=0x" << std::hex << top->frame_out_data
                          << " exp_data=0x" << exp.data
                          << " got_keep=0x" << (int)top->frame_out_keep
                          << " exp_keep=0x" << (int)exp.keep
                          << " got_last=" << (int)top->frame_out_last
                          << " exp_last=" << (int)exp.last << std::dec << "\n";
                assert(false);
            }
        }

        // 4. Accepted decoded message check (fails immediately if a duplicate msg arrives)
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
                          << " got_type=" << (char)top->msg_type
                          << " exp_type=" << (char)exp.msg_type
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
            ++a_bytes_accepted;
            ++a_byte;
            if (a_byte >= a_pkts[a_pkt].wire_bytes.size()) {
                a_byte = 0;
                ++a_pkt;
            }
        }
        if (b_fire) {
            ++b_bytes_accepted;
            ++b_byte;
            if (b_byte >= b_pkts[b_pkt].wire_bytes.size()) {
                b_byte = 0;
                ++b_pkt;
            }
        }

        if (a_pkt == a_pkts.size() &&
            b_pkt == b_pkts.size() &&
            exp_frames.empty() &&
            exp_msgs.empty() &&
            !top->frame_out_valid &&
            !top->dec_out_valid) {
            break;
        }
    }

    std::cerr << "END cyc=" << cyc
              << " a_pkt=" << a_pkt << "/" << a_pkts.size()
              << " b_pkt=" << b_pkt << "/" << b_pkts.size()
              << " a_bytes=" << a_bytes_accepted
              << " b_bytes=" << b_bytes_accepted
              << " beats=" << accepted_beats << "/" << total_exp_frames
              << " msgs=" << decoded_msgs << "/" << total_exp_msgs << "\n";

    assert(a_bytes_accepted > 0);
    assert(frame_stalls > 0);
    assert(dec_stalls > 0);
    assert(accepted_beats == total_exp_frames);
    assert(exp_frames.empty());
    assert(decoded_msgs == total_exp_msgs);
    assert(exp_msgs.empty());

    std::cout << "PASS: beats=" << accepted_beats << "/" << total_exp_frames
              << " msgs=" << decoded_msgs << "/" << total_exp_msgs << "\n";

    top->final();
    delete top;
    return 0;
}