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
    uint16_t tracking_num = 0;
    uint64_t timestamp = 0;
    uint64_t order_ref = 0;
    uint64_t new_order_ref = 0;
    uint8_t  side = 0;
    uint32_t shares = 0;
    uint32_t price = 0;
    uint16_t msg_len_out = 0;
    uint8_t  len_err = 0;
    uint8_t  unk_type_err = 0;
};

struct FeedItem {
    uint64_t seq;
    std::vector<uint8_t> itch_msg;
    DecMsg dec;
};

static DecMsg capture_dec(const Vmain* top) {
    DecMsg m{};
    m.msg_type      = static_cast<uint8_t>(top->msg_type);
    m.stock_locate  = static_cast<uint16_t>(top->stock_locate);
    m.tracking_num  = static_cast<uint16_t>(top->tracking_num);
    m.timestamp     = static_cast<uint64_t>(top->timestamp);
    m.order_ref     = static_cast<uint64_t>(top->order_ref);
    m.new_order_ref = static_cast<uint64_t>(top->new_order_ref);
    m.side          = static_cast<uint8_t>(top->side);
    m.shares        = static_cast<uint32_t>(top->shares);
    m.price         = static_cast<uint32_t>(top->price);
    m.msg_len_out   = static_cast<uint16_t>(top->msg_len_out);
    m.len_err       = static_cast<uint8_t>(top->len_err);
    m.unk_type_err  = static_cast<uint8_t>(top->unk_type_err);
    return m;
}

static bool same_dec(const DecMsg& a, const DecMsg& b) {
    return a.msg_type == b.msg_type &&
           a.stock_locate == b.stock_locate &&
           a.tracking_num == b.tracking_num &&
           a.timestamp == b.timestamp &&
           a.order_ref == b.order_ref &&
           a.new_order_ref == b.new_order_ref &&
           a.side == b.side &&
           a.shares == b.shares &&
           a.price == b.price &&
           a.msg_len_out == b.msg_len_out &&
           a.len_err == b.len_err &&
           a.unk_type_err == b.unk_type_err;
}

static FeedItem make_slot_item(uint64_t seq, bool is_feed_b) {
    uint16_t loc   = static_cast<uint16_t>((is_feed_b ? 2000U : 100U) + seq);
    uint16_t trk   = static_cast<uint16_t>(seq);
    uint64_t ts    = (is_feed_b ? 55500000000000ULL : 34200000000000ULL) + seq * 100ULL;
    uint64_t ref   = (is_feed_b ? 8800000ULL : 1100000ULL) + seq * 17ULL;
    uint32_t sh    = (is_feed_b ? 9000U : 150U) + static_cast<uint32_t>(seq) * 25U;
    uint32_t pr    = (is_feed_b ? 9990000U : 1500000U) + static_cast<uint32_t>(seq) * 1250U;
    uint8_t  side  = static_cast<uint8_t>(is_feed_b ? 'S' : 'B');

    FeedItem item{};
    item.seq = seq;

    if ((seq % 2ULL) == 1ULL) {
        // 36-byte ITCH Add Order ('A')
        item.itch_msg = make_itch_add(loc, trk, ts, ref,
                                      static_cast<char>(side), sh,
                                      is_feed_b ? "NVDA    " : "AAPL    ", pr);
        item.dec.msg_type      = static_cast<uint8_t>('A');
        item.dec.stock_locate  = loc;
        item.dec.tracking_num  = trk;
        item.dec.timestamp     = ts;
        item.dec.order_ref     = ref;
        item.dec.new_order_ref = 0;
        item.dec.side          = side;
        item.dec.shares        = sh;
        item.dec.price         = pr;
        item.dec.msg_len_out   = 36;
        item.dec.len_err       = 0;
        item.dec.unk_type_err  = 0;
    } else {
        // 23-byte ITCH Order Executed ('E')
        uint64_t match_no = (is_feed_b ? 777000ULL : 44000ULL) + seq;
        item.itch_msg = make_itch_exec(loc, trk, ts, ref, sh, match_no);
        item.dec.msg_type      = static_cast<uint8_t>('E');
        item.dec.stock_locate  = loc;
        item.dec.tracking_num  = trk;
        item.dec.timestamp     = ts;
        item.dec.order_ref     = ref;
        item.dec.new_order_ref = 0;
        item.dec.side          = 0;
        item.dec.shares        = sh;
        item.dec.price         = 0;
        item.dec.msg_len_out   = 31;
        item.dec.len_err       = 0;
        item.dec.unk_type_err  = 0;
    }

    return item;
}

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

    const int N_SLOTS = 10;
    std::vector<FeedItem> a_items, b_items;
    std::vector<uint8_t> exp_itch_bytes;
    std::vector<size_t> exp_msg_ends;
    std::deque<DecMsg> exp_msgs;

    for (int s = 1; s <= N_SLOTS; ++s) {
        uint64_t seq = static_cast<uint64_t>(s);
        FeedItem a_it = make_slot_item(seq, false);
        FeedItem b_it = make_slot_item(seq, true);

        a_items.push_back(a_it);
        b_items.push_back(b_it);

        // Expected stream comes from Feed A (distinct from Feed B to catch mixups)
        exp_itch_bytes.insert(exp_itch_bytes.end(), a_it.itch_msg.begin(), a_it.itch_msg.end());
        exp_msg_ends.push_back(exp_itch_bytes.size() - 1);
        exp_msgs.push_back(a_it.dec);
    }

    auto exp_frames = build_expected_frames(exp_itch_bytes, exp_msg_ends);
    const size_t total_exp_frames = exp_frames.size();
    const size_t total_exp_msgs   = exp_msgs.size();

    std::vector<MoldPacket> a_pkts, b_pkts;
    for (const auto& item : a_items) a_pkts.push_back(build_mold_packet(item.seq, {item.itch_msg}));
    for (const auto& item : b_items) b_pkts.push_back(build_mold_packet(item.seq, {item.itch_msg}));

    auto* top = new Vmain;
    top->rst_n = 0; top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_byte = 0;  top->b_in_byte = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->a_in_seq = 0;   top->b_in_seq = 0;
    top->a_in_msg_cnt = 0; top->b_in_msg_cnt = 0;
    top->dec_out_ready = 1; top->frame_out_ready = 1;

    for (int i = 0; i < 6; ++i) { top->clk = !top->clk; top->eval(); }
    top->rst_n = 1;

    size_t a_pkt = 0, a_byte = 0;
    size_t b_pkt = 0, b_byte = 0;
    uint64_t a_bytes_accepted = 0, b_bytes_accepted = 0;
    uint64_t both_valid_cycles = 0, both_fire_cycles = 0;
    uint64_t accepted_beats = 0, decoded_msgs = 0;
    uint64_t frame_stalls = 0, dec_stalls = 0;

    bool have_stalled_frame = false;
    FrameBeat stalled_frame{};

    bool have_stalled_dec = false;
    DecMsg stalled_dec{};

    int cyc = 0;
    for (cyc = 0; cyc < 10000; ++cyc) {
        // Multi-phase backpressure: independent stalls, overlapping stalls, and periodic toggles
        bool f_stall = ((cyc >= 10 && cyc <= 55) ||
                        (cyc >= 95 && cyc <= 145) ||
                        (cyc >= 210 && cyc <= 275) ||
                        ((cyc >= 320 && cyc <= 420) && ((cyc % 5) == 0 || (cyc % 5) == 1)));
        bool d_stall = ((cyc >= 30 && cyc <= 80) ||
                        (cyc >= 120 && cyc <= 175) ||
                        (cyc >= 240 && cyc <= 310) ||
                        ((cyc >= 320 && cyc <= 420) && ((cyc % 7) == 0)));

        top->frame_out_ready = f_stall ? 0 : 1;
        top->dec_out_ready   = d_stall ? 0 : 1;

        // Drive both A and B simultaneously whenever packets remain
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

        if (top->a_in_valid && top->b_in_valid) {
            ++both_valid_cycles;
        }

        // 1. Frame output stall hold check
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

        // 2. Decoded output stall hold check
        if (top->dec_out_valid && !top->dec_out_ready) {
            ++dec_stalls;
            DecMsg cur_dec = capture_dec(top);
            if (!have_stalled_dec) {
                stalled_dec = cur_dec;
                have_stalled_dec = true;
            } else if (!same_dec(cur_dec, stalled_dec)) {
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

        if (a_fire && b_fire) {
            ++both_fire_cycles;
        }

        // 3. Accepted frame beat check
        if (frame_fire) {
            ++accepted_beats;
            if (exp_frames.empty()) {
                std::cerr << "EXTRA FRAME cyc=" << cyc << " beat=" << accepted_beats << "\n";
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

        // 4. Accepted decoded message check
        if (dec_fire) {
            ++decoded_msgs;
            if (exp_msgs.empty()) {
                std::cerr << "EXTRA DEC MSG cyc=" << cyc << " msg=" << decoded_msgs << "\n";
                assert(false);
            }
            DecMsg got = capture_dec(top);
            DecMsg exp = exp_msgs.front();
            exp_msgs.pop_front();
            if (!same_dec(got, exp)) {
                std::cerr << "DEC MISMATCH cyc=" << cyc
                          << " msg=" << decoded_msgs
                          << " got_type=" << (char)got.msg_type << " exp_type=" << (char)exp.msg_type
                          << " got_loc=" << got.stock_locate << " exp_loc=" << exp.stock_locate
                          << " got_ref=" << got.order_ref << " exp_ref=" << exp.order_ref
                          << " got_sh=" << got.shares << " exp_sh=" << exp.shares
                          << " got_pr=" << got.price << " exp_pr=" << exp.price
                          << " got_len=" << got.msg_len_out << " exp_len=" << exp.msg_len_out << "\n";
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
              << " both_val=" << both_valid_cycles
              << " both_fire=" << both_fire_cycles
              << " a_pkt=" << a_pkt << "/" << a_pkts.size()
              << " b_pkt=" << b_pkt << "/" << b_pkts.size()
              << " a_bytes=" << a_bytes_accepted
              << " b_bytes=" << b_bytes_accepted
              << " frame_stalls=" << frame_stalls
              << " dec_stalls=" << dec_stalls
              << " beats=" << accepted_beats << "/" << total_exp_frames
              << " msgs=" << decoded_msgs << "/" << total_exp_msgs << "\n";

    assert(both_valid_cycles > 0);
    assert(both_fire_cycles > 0);
    assert(a_bytes_accepted > 0);
    assert(b_bytes_accepted > 0);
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