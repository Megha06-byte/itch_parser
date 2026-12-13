#include "Vmain.h"
#include "verilated.h"
#include "mold_packet_builder.h"
#include <cassert>
#include <iostream>
#include <vector>

struct DmaDecodedRecord {
    uint64_t cycle;
    uint8_t  msg_type;
    uint16_t stock_locate;
    uint32_t shares;
    uint32_t price;
    uint16_t msg_len;
};

class CppDmaEngine {
public:
    explicit CppDmaEngine(size_t capacity) : ring_(capacity) {}

    bool can_accept(uint64_t cyc) const {
        // Simulate periodic DMA descriptor/bus throttling
        if ((cyc % 11) == 0) return false;
        return count_ < ring_.size();
    }

    void push_from_dut(const Vmain* top, uint64_t cyc) {
        DmaDecodedRecord rec{
            cyc,
            top->msg_type,
            top->stock_locate,
            top->shares,
            top->price,
            top->msg_len_out
        };
        ring_[write_idx_] = rec;
        write_idx_ = (write_idx_ + 1) % ring_.size();
        ++count_;
    }

    size_t count() const { return count_; }
    const DmaDecodedRecord& at(size_t i) const { return ring_[i]; }

private:
    std::vector<DmaDecodedRecord> ring_;
    size_t write_idx_ = 0;
    size_t count_ = 0;
};

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    std::string hex_file = (argc > 1) ? argv[1] : "itch_sample.hex";
    auto itch_msgs = load_itch_hex_lines(hex_file);
    assert(!itch_msgs.empty());

    std::vector<MoldPacket> pkts;
    uint64_t seq = 1;
    size_t total_msgs = 0;
    for (size_t i = 0; i < itch_msgs.size() && i < 20; ++i) {
        pkts.push_back(build_mold_packet(seq, {itch_msgs[i]}));
        seq += 1;
        ++total_msgs;
    }

    auto* top = new Vmain;
    CppDmaEngine dma(1024);

    top->rst_n = 0;
    top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->dec_out_ready = 0; top->frame_out_ready = 1;
    for (int i = 0; i < 6; ++i) {
        top->clk = !top->clk;
        top->eval();
    }
    top->rst_n = 1;

    size_t p_idx = 0;
    size_t b_idx = 0;
    uint64_t cyc = 0;

    for (; cyc < 4000; ++cyc) {
        bool has_pkt = (p_idx < pkts.size());
        top->a_in_valid     = has_pkt ? 1 : 0;
        top->a_in_byte      = has_pkt ? pkts[p_idx].wire_bytes[b_idx] : 0;
        top->a_in_pkt_start = (has_pkt && b_idx == 0) ? 1 : 0;
        top->a_in_seq       = has_pkt ? pkts[p_idx].seq : 0;
        top->a_in_msg_cnt   = has_pkt ? pkts[p_idx].msg_count : 0;
        top->b_in_valid     = 0;
        top->b_in_pkt_start = 0;

        top->dec_out_ready   = dma.can_accept(cyc) ? 1 : 0;
        top->frame_out_ready = 1;

        top->clk = 0;
        top->eval();

        bool a_fire   = top->a_in_valid && top->a_in_ready;
        bool dec_fire = top->dec_out_valid && top->dec_out_ready;
        if (dec_fire) {
            dma.push_from_dut(top, cyc);
        }

        top->clk = 1;
        top->eval();

        if (a_fire) {
            ++b_idx;
            if (b_idx >= pkts[p_idx].wire_bytes.size()) {
                b_idx = 0;
                ++p_idx;
            }
        }

        if (!has_pkt && dma.count() == total_msgs && !top->dec_out_valid) {
            break;
        }
    }

    std::cout << "[TB4 C++ DMA] dma_records=" << dma.count()
              << " expected_msgs=" << total_msgs
              << " last_lat=" << top->mon_last_lat_cycles
              << " max_lat=" << top->mon_max_lat_cycles << "\n";

    for (size_t i = 0; i < dma.count(); ++i) {
        assert(dma.at(i).msg_type == itch_msgs[i][0]);
        assert(dma.at(i).msg_len == itch_msgs[i].size());
    }
    assert(dma.count() == total_msgs);

    top->final();
    delete top;
    return 0;
}