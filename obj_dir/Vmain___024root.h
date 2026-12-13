// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vmain.h for the primary calling header

#ifndef VERILATED_VMAIN___024ROOT_H_
#define VERILATED_VMAIN___024ROOT_H_  // guard

#include "verilated.h"


class Vmain__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vmain___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk,0,0);
        VL_IN8(rst_n,0,0);
        VL_IN8(a_in_valid,0,0);
        VL_OUT8(a_in_ready,0,0);
        VL_IN8(a_in_byte,7,0);
        VL_IN8(a_in_pkt_start,0,0);
        VL_IN8(b_in_valid,0,0);
        VL_OUT8(b_in_ready,0,0);
        VL_IN8(b_in_byte,7,0);
        VL_IN8(b_in_pkt_start,0,0);
        VL_OUT8(frame_out_valid,0,0);
        VL_IN8(frame_out_ready,0,0);
        VL_OUT8(frame_out_keep,7,0);
        VL_OUT8(frame_out_last,0,0);
        VL_OUT8(dec_out_valid,0,0);
        VL_IN8(dec_out_ready,0,0);
        VL_OUT8(msg_type,7,0);
        VL_OUT8(side,7,0);
        VL_OUT8(len_err,0,0);
        VL_OUT8(unk_type_err,0,0);
        VL_OUT8(seq_gap_out,0,0);
        CData/*0:0*/ main__DOT__arb_out_valid;
        CData/*0:0*/ main__DOT__arb_out_ready;
        CData/*0:0*/ main__DOT__dedup_has_seq;
        CData/*0:0*/ main__DOT__unw_out_valid;
        CData/*0:0*/ main__DOT__unw_out_ready;
        CData/*7:0*/ main__DOT__unw_out_byte;
        CData/*0:0*/ main__DOT__unw_msg_first;
        CData/*0:0*/ main__DOT__unw_msg_last;
        CData/*0:0*/ main__DOT__unw_seq_gap;
        CData/*0:0*/ main__DOT__dedup_out_valid;
        CData/*0:0*/ main__DOT__dedup_out_ready;
        CData/*0:0*/ main__DOT__dedup_out_gap;
        CData/*0:0*/ main__DOT__skid_out_valid;
        CData/*0:0*/ main__DOT__framer_in_ready;
        CData/*0:0*/ main__DOT__dec_in_ready;
        CData/*0:0*/ main__DOT__dec_fire;
        CData/*6:0*/ main__DOT__u_fifo_a__DOT__wr_ptr;
        CData/*6:0*/ main__DOT__u_fifo_a__DOT__rd_ptr;
        CData/*6:0*/ main__DOT__u_fifo_a__DOT__count;
        CData/*0:0*/ main__DOT__u_fifo_a__DOT__do_read;
        CData/*6:0*/ main__DOT__u_fifo_b__DOT__wr_ptr;
        CData/*6:0*/ main__DOT__u_fifo_b__DOT__rd_ptr;
        CData/*6:0*/ main__DOT__u_fifo_b__DOT__count;
        CData/*0:0*/ main__DOT__u_fifo_b__DOT__do_read;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__a_pkt_start;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__b_pkt_start;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__sel;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__in_pkt;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__drop_cur_pkt;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__take_a;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__take_b;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__pass_out;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__can_push;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__hold_a;
        CData/*0:0*/ main__DOT__u_ab_arb__DOT__hold_b;
        CData/*2:0*/ main__DOT__u_mold_unwrap__DOT__state;
        CData/*4:0*/ main__DOT__u_mold_unwrap__DOT__hdr_cnt;
        CData/*0:0*/ main__DOT__u_mold_unwrap__DOT__has_seq;
        CData/*0:0*/ main__DOT__u_mold_unwrap__DOT__cur_gap;
        CData/*7:0*/ main__DOT__u_mold_unwrap__DOT__len_hi_reg;
        CData/*0:0*/ main__DOT__u_seq_dedup__DOT__drop_cur_msg;
        CData/*0:0*/ main__DOT__u_seq_dedup__DOT__is_dup_first;
        CData/*0:0*/ main__DOT__u_seq_dedup__DOT__is_gap_first;
    };
    struct {
        CData/*0:0*/ main__DOT__u_seq_dedup__DOT__fire_in;
        CData/*0:0*/ main__DOT__u_skid_pre_fork__DOT__skid_valid;
        CData/*0:0*/ main__DOT__u_skid_pre_fork__DOT__in_ready_comb;
        CData/*0:0*/ main__DOT__u_skid_pre_fork__DOT__fire_in;
        CData/*0:0*/ main__DOT__u_skid_pre_fork__DOT__fire_out;
        CData/*7:0*/ main__DOT__u_lane_framer__DOT__lane_keep;
        CData/*0:0*/ main__DOT__u_lane_framer__DOT__hold_flush;
        CData/*0:0*/ main__DOT__u_lane_framer__DOT__hold_last;
        CData/*0:0*/ main__DOT__u_lane_framer__DOT__can_push_out;
        CData/*0:0*/ main__DOT__u_lane_framer__DOT__beat_full;
        CData/*0:0*/ main__DOT__u_lane_framer__DOT__fire_in;
        CData/*7:0*/ main__DOT__u_lane_framer__DOT__next_keep;
        CData/*0:0*/ main__DOT__u_lane_framer__DOT__next_flush;
        CData/*5:0*/ main__DOT__u_itch_dec__DOT__byte_idx;
        CData/*5:0*/ main__DOT__u_itch_dec__DOT__cur_idx;
        CData/*7:0*/ main__DOT__u_itch_dec__DOT__eff_type;
        CData/*0:0*/ main__DOT__u_itch_dec__DOT__exp_len_match;
        CData/*0:0*/ main__DOT__u_itch_dec__DOT__known_type;
        CData/*7:0*/ main__DOT__u_itch_dec__DOT____Vlvbound_h4d10569b__0;
        CData/*0:0*/ main__DOT__u_stats__DOT__in_flight;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__rst_n__0;
        CData/*0:0*/ __VactContinue;
        VL_IN16(a_in_msg_cnt,15,0);
        VL_IN16(b_in_msg_cnt,15,0);
        VL_OUT16(stock_locate,15,0);
        VL_OUT16(tracking_num,15,0);
        VL_OUT16(msg_len_out,15,0);
        SData/*15:0*/ main__DOT__unw_msg_len;
        SData/*15:0*/ main__DOT__u_mold_unwrap__DOT__msg_cnt;
        SData/*15:0*/ main__DOT__u_mold_unwrap__DOT__msg_idx;
        SData/*15:0*/ main__DOT__u_mold_unwrap__DOT__cur_len;
        SData/*15:0*/ main__DOT__u_mold_unwrap__DOT__byte_rem;
        SData/*15:0*/ main__DOT__u_mold_unwrap__DOT__full_msg_cnt;
        SData/*15:0*/ main__DOT__u_mold_unwrap__DOT__decoded_len;
        SData/*15:0*/ main__DOT__u_itch_dec__DOT__latched_len;
        SData/*15:0*/ main__DOT__u_itch_dec__DOT__eff_len;
        VL_OUT(shares,31,0);
        VL_OUT(price,31,0);
        VL_OUT(mon_last_lat_cycles,31,0);
        VL_OUT(mon_max_lat_cycles,31,0);
        VlWide<3>/*88:0*/ main__DOT__arb_out_data;
        IData/*25:0*/ main__DOT__dedup_in_packed;
        IData/*25:0*/ main__DOT__dedup_out_packed;
        IData/*26:0*/ main__DOT__skid_in_packed;
        IData/*26:0*/ main__DOT__skid_out_packed;
        IData/*26:0*/ main__DOT__u_skid_pre_fork__DOT__skid_data;
        IData/*31:0*/ main__DOT__u_lane_framer__DOT__lane_cnt;
        IData/*31:0*/ main__DOT__u_lane_framer__DOT__next_cnt;
        IData/*31:0*/ main__DOT__u_stats__DOT__entry_cycle;
        IData/*31:0*/ main__DOT__u_stats__DOT__cur_latency;
        IData/*31:0*/ __VactIterCount;
        VL_IN64(a_in_seq,63,0);
        VL_IN64(b_in_seq,63,0);
        VL_OUT64(frame_out_data,63,0);
        VL_OUT64(timestamp,47,0);
        VL_OUT64(order_ref,63,0);
        VL_OUT64(new_order_ref,63,0);
        VL_OUT64(mon_cycle_cnt,63,0);
        VL_OUT64(mon_stall_cnt,63,0);
        VL_OUT64(mon_msg_cnt,63,0);
        VL_OUT64(mon_gap_cnt,63,0);
    };
    struct {
        VL_OUT64(mon_err_cnt,63,0);
        QData/*63:0*/ main__DOT__dedup_exp_seq;
        QData/*63:0*/ main__DOT__unw_msg_seq;
        QData/*63:0*/ main__DOT__u_mold_unwrap__DOT__cur_seq;
        QData/*63:0*/ main__DOT__u_mold_unwrap__DOT__exp_seq;
        QData/*63:0*/ main__DOT__u_mold_unwrap__DOT__next_seq_candidate;
        QData/*63:0*/ main__DOT__u_mold_unwrap__DOT__cur_msg_seq;
        QData/*63:0*/ main__DOT__u_lane_framer__DOT__lane_buf;
        QData/*63:0*/ main__DOT__u_lane_framer__DOT__next_data;
        VlUnpacked<VlWide<3>/*88:0*/, 64> main__DOT__u_fifo_a__DOT__mem;
        VlUnpacked<VlWide<3>/*88:0*/, 64> main__DOT__u_fifo_b__DOT__mem;
        VlUnpacked<CData/*7:0*/, 48> main__DOT__u_itch_dec__DOT__buf_mem;
    };
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vmain__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vmain___024root(Vmain__Syms* symsp, const char* v__name);
    ~Vmain___024root();
    VL_UNCOPYABLE(Vmain___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
