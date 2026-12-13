#include "Vmain.h"
#include "verilated.h"
#include "synthetic_itch.h"
#include <cassert>
#include <iostream>
#include <vector>

struct alignas(64) HostDmaDescriptor {
    uint64_t rx_cycle;
    uint64_t timestamp;
    uint64_t order_ref;
    uint64_t new_order_ref;
    uint32_t shares;
    uint32_t price;
    uint16_t stock_locate;
    uint16_t tracking_num;
    uint16_t msg_len;
    uint8_t  msg_type;
    uint8_t  side;
    uint8_t  flags;
};

class DualChannelCppDma {
public:
    explicit DualChannelCppDma(size_t desc_cap) : desc_ring_(desc_cap) {}

    bool dec_dma_ready(uint64_t cyc) const {
        if ((cyc % 13) == 0 || (cyc % 13) == 1) return false;
        return desc_count_ < desc_ring_.size();
    }

    bool frame_dma_ready(uint64_t cyc) const {
        return ((cyc % 7) != 0);
    }

    void check_and_sample(const Vmain* top, uint64_t cyc) {
        if (prev_dec_stall_) {
            assert(top->dec_out_valid == 1);
            assert(top->msg_type == prev_msg_type_);
            assert(top->order_ref == prev_order_ref_);
        }
        prev_dec_stall_ = (top->dec_out_valid && !top->dec_out_ready);
        prev_msg_type_  = top->msg_type;
        prev_order_ref_ = top->order_ref;

        if (top->dec_out_valid && top->dec_out_ready) {
            HostDmaDescriptor d{};
            d.rx_cycle      = cyc;
            d.timestamp     = top->timestamp;
            d.order_ref     = top->order_ref;
            d.new_order_ref = top->new_order_ref;
            d.shares        = top->shares;
            d.price         = top->price;
            d.stock_locate  = top->stock_locate;
            d.tracking_num  = top->tracking_num;
            d.msg_len       = top->msg_len_out;
            d.msg_type      = top->msg_type;
            d.side          = top->side;
            d.flags         = (top->len_err ? 1 : 0) |
                              (top->unk_type_err ? 2 : 0) |
                              (top->seq_gap_out ? 4 : 0);
            desc_ring_[desc_count_++] = d;
        }

        if (top->frame_out_valid && top->frame_out_ready) {
            uint64_t data = top->frame_out_data;
            uint8_t  keep = top->frame_out_keep;
            for (int lane = 0; lane < 8; ++lane) {
                if ((keep >> lane) & 0x1) {
                    cur_frame_pkt_.push_back(static_cast<uint8_t>((data >> (lane * 8)) & 0xFF));
                }
            }
            if (top->frame_out_last) {
                framed_msgs_.push_back(std::move(cur_frame_pkt_));
                cur_frame_pkt_.clear();
            }
        }
    }

    size_t desc_count() const { return desc_count_; }
    const HostDmaDescriptor& desc(size_t i) const { return desc_ring_[i]; }
    const std::vector<std::vector<uint8_t>>& framed_msgs() const { return framed_msgs_; }

private:
    std::vector<HostDmaDescriptor> desc_ring_;
    size_t desc_count_ = 0;

    bool prev_dec_stall_ = false;
    uint8_t prev_msg_type_ = 0;
    uint64_t prev_order_ref_ = 0;

    std::vector<uint8_t> cur_frame_pkt_;
    std::vector<std::vector<uint8_t>> framed_msgs_;
};

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);

    std::vector<std::vector<uint8_t>> all_raw_msgs;
    std::vector<MoldPacket> pkts;
    uint64_t seq = 1;

    for (int i = 0; i < 5; ++i) {
        uint64_t ref = 20000ULL + i * 10;
        auto m_add = make_itch_add(14, i * 3 + 1, 40000000000ULL + i * 100, ref, 'B', 300 + i, "AAPL    ", 1950000 + i * 100);
        auto m_rpl = make_itch_replace(14, i * 3 + 2, 40000000050ULL + i * 100, ref, ref + 1, 250 + i, 1951000 + i * 100);
        auto m_trd = make_itch_trade(14, i * 3 + 3, 40000000090ULL + i * 100, ref + 1, 'S', 100, "AAPL    ", 1951000 + i * 100, 5000 + i);

        all_raw_msgs.push_back(m_add);
        all_raw_msgs.push_back(m_rpl);
        all_raw_msgs.push_back(m_trd);

        pkts.push_back(build_mold_packet(seq, {m_add, m_rpl}));
        seq += 2;
        pkts.push_back(build_mold_packet(seq, {m_trd}));
        seq += 1;
    }

    auto* top = new Vmain;
    DualChannelCppDma dma(256);

    top->rst_n = 0;
    top->clk = 0;
    top->a_in_valid = 0; top->b_in_valid = 0;
    top->a_in_pkt_start = 0; top->b_in_pkt_start = 0;
    top->dec_out_ready = 0; top->frame_out_ready = 0;
    for (int i = 0; i < 6; ++i) {
        top->clk = !top->clk;
        top->eval();
    }
    top->rst_n = 1;

    size_t p_idx = 0;
    size_t b_idx = 0;

    for (uint64_t cyc = 0; cyc < 6000; ++cyc) {
        bool active = (p_idx < pkts.size());
        top->a_in_valid     = active ? 1 : 0;
        top->a_in_byte      = active ? pkts[p_idx].wire_bytes[b_idx] : 0;
        top->a_in_pkt_start = (active && b_idx == 0) ? 1 : 0;
        top->a_in_seq       = active ? pkts[p_idx].seq : 0;
        top->a_in_msg_cnt   = active ? pkts[p_idx].msg_count : 0;
        top->b_in_valid     = 0;
        top->b_in_pkt_start = 0;

        top->dec_out_ready   = dma.dec_dma_ready(cyc) ? 1 : 0;
        top->frame_out_ready = dma.frame_dma_ready(cyc) ? 1 : 0;

        top->clk = 0;
        top->eval();

        bool a_fire = top->a_in_valid && top->a_in_ready;
        dma.check_and_sample(top, cyc);

        top->clk = 1;
        top->eval();

        if (a_fire) {
            ++b_idx;
            if (b_idx >= pkts[p_idx].wire_bytes.size()) {
                b_idx = 0;
                ++p_idx;
            }
        }

        if (!active && dma.desc_count() == all_raw_msgs.size() &&
            dma.framed_msgs().size() == all_raw_msgs.size() &&
            !top->dec_out_valid && !top->frame_out_valid) {
            break;
        }
    }

    std::cout << "[TB4 Dual-DMA PASS] descriptors=" << dma.desc_count()
              << " framed_msgs=" << dma.framed_msgs().size()
              << " last_lat=" << top->mon_last_lat_cycles
              << " max_lat=" << top->mon_max_lat_cycles << "\n";

    assert(dma.desc_count() == all_raw_msgs.size());
    assert(dma.framed_msgs().size() == all_raw_msgs.size());

    for (size_t i = 0; i < all_raw_msgs.size(); ++i) {
        assert(dma.framed_msgs()[i] == all_raw_msgs[i]);
        assert(dma.desc(i).msg_type == all_raw_msgs[i][0]);
        assert(dma.desc(i).msg_len == all_raw_msgs[i].size());
        assert(dma.desc(i).flags == 0);
    }

    top->final();
    delete top;
    return 0;
}
