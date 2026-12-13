#include "Vmain.h"
#include "verilated.h"
#include "mold_packet_builder.h"
#include <cassert>
#include <iostream>

struct FeedStream {
    std::vector<uint8_t> bytes;
    uint64_t seq = 0;
    uint16_t msg_cnt = 0;
    size_t pos = 0;
    bool active() const { return pos < bytes.size(); }
};

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    std::string hex_file = (argc > 1) ? argv[1] : "itch_sample.hex";
    auto itch_msgs = load_itch_hex_lines(hex_file);
    assert(itch_msgs.size() >= 4);

    // Packet 1: seq=10, 2 messages -> expected decoded msg_type = itch_msgs[0][0], itch_msgs[1][0]
    MoldPacket p1 = build_mold_packet(10, {itch_msgs[0], itch_msgs[1]});
    // Packet 2: seq=12, 2 messages -> expected decoded msg_type = itch_msgs[2][0], itch_msgs[3][0]
    MoldPacket p2 = build_mold_packet(12, {itch_msgs[2], itch_msgs[3]});
    // Duplicate of Packet 1 sent on Feed B (seq=10, overlaps [10..11] < exp_seq=14)
    MoldPacket p1_dup = build_mold_packet(10, {itch_msgs[0], itch_msgs[1]});

    FeedStream feed_a{p1.wire_bytes, p1.seq, p1.msg_count, 0};
    FeedStream feed_b; // loaded after p1 & p2 are sent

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

    uint64_t decoded_count = 0;
    bool dup_injected = false;

    for (int cyc = 0; cyc < 1200; ++cyc) {
        if (!feed_a.active() && decoded_count == 2 && !dup_injected) {
            // Queue Packet 2 on A
            feed_a = FeedStream{p2.wire_bytes, p2.seq, p2.msg_count, 0};
        }
        if (decoded_count == 4 && !dup_injected) {
            // Inject duplicate Packet 1 on Feed B after seq has advanced to 14
            feed_b = FeedStream{p1_dup.wire_bytes, p1_dup.seq, p1_dup.msg_count, 0};
            dup_injected = true;
        }

        top->a_in_valid     = feed_a.active() ? 1 : 0;
        top->a_in_byte      = feed_a.active() ? feed_a.bytes[feed_a.pos] : 0;
        top->a_in_pkt_start = (feed_a.active() && feed_a.pos == 0) ? 1 : 0;
        top->a_in_seq       = feed_a.seq;
        top->a_in_msg_cnt   = feed_a.msg_cnt;

        top->b_in_valid     = feed_b.active() ? 1 : 0;
        top->b_in_byte      = feed_b.active() ? feed_b.bytes[feed_b.pos] : 0;
        top->b_in_pkt_start = (feed_b.active() && feed_b.pos == 0) ? 1 : 0;
        top->b_in_seq       = feed_b.seq;
        top->b_in_msg_cnt   = feed_b.msg_cnt;

        top->clk = 0;
        top->eval();
        bool a_fire   = top->a_in_valid && top->a_in_ready;
        bool b_fire   = top->b_in_valid && top->b_in_ready;
        bool dec_fire = top->dec_out_valid && top->dec_out_ready;

        top->clk = 1;
        top->eval();

        if (a_fire) ++feed_a.pos;
        if (b_fire) ++feed_b.pos;
        if (dec_fire) ++decoded_count;

        if (dup_injected && !feed_a.active() && !feed_b.active() && cyc > 300 && !top->dec_out_valid) {
            break;
        }
    }

    std::cout << "[TB2 Duplicates] decoded_count=" << decoded_count
              << " mon_msg_cnt=" << top->mon_msg_cnt << "\n";

    // Only the 4 unique messages from p1 and p2 should be decoded; p1_dup dropped
    assert(decoded_count == 4);
    assert(top->mon_msg_cnt == 4);

    top->final();
    delete top;
    return 0;
}