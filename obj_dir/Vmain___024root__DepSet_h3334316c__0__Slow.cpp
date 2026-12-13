// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vmain.h for the primary calling header

#include "Vmain__pch.h"
#include "Vmain___024root.h"

VL_ATTR_COLD void Vmain___024root___eval_static(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vmain___024root___eval_initial(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = vlSelf->rst_n;
}

VL_ATTR_COLD void Vmain___024root___eval_final(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__stl(Vmain___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vmain___024root___eval_phase__stl(Vmain___024root* vlSelf);

VL_ATTR_COLD void Vmain___024root___eval_settle(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vmain___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("rtl/main.v", 1, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vmain___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__stl(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ vlSelf->__VstlTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vmain___024root___stl_sequent__TOP__0(Vmain___024root* vlSelf);

VL_ATTR_COLD void Vmain___024root___eval_stl(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vmain___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vmain___024root___stl_sequent__TOP__0(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___stl_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ main__DOT__a_fifo_rd_en;
    main__DOT__a_fifo_rd_en = 0;
    CData/*0:0*/ main__DOT__b_fifo_rd_en;
    main__DOT__b_fifo_rd_en = 0;
    QData/*63:0*/ main__DOT__u_ab_arb__DOT__a_seq;
    main__DOT__u_ab_arb__DOT__a_seq = 0;
    QData/*63:0*/ main__DOT__u_ab_arb__DOT__b_seq;
    main__DOT__u_ab_arb__DOT__b_seq = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__a_is_exp;
    main__DOT__u_ab_arb__DOT__a_is_exp = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__b_is_exp;
    main__DOT__u_ab_arb__DOT__b_is_exp = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__a_is_behind;
    main__DOT__u_ab_arb__DOT__a_is_behind = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__b_is_behind;
    main__DOT__u_ab_arb__DOT__b_is_behind = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__start_a;
    main__DOT__u_ab_arb__DOT__start_a = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__cand_a;
    main__DOT__u_ab_arb__DOT__cand_a = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__cand_b;
    main__DOT__u_ab_arb__DOT__cand_b = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT__a_can_step;
    main__DOT__u_ab_arb__DOT__a_can_step = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT____VdfgExtracted_h7b2153a1__0;
    main__DOT__u_ab_arb__DOT____VdfgExtracted_h7b2153a1__0 = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT____VdfgExtracted_h9928ad5b__0;
    main__DOT__u_ab_arb__DOT____VdfgExtracted_h9928ad5b__0 = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1;
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1 = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2;
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2 = 0;
    CData/*0:0*/ main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_3;
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_3 = 0;
    CData/*0:0*/ main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0;
    main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0 = 0;
    // Body
    vlSelf->main__DOT__u_lane_framer__DOT__beat_full 
        = (8U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt);
    vlSelf->seq_gap_out = ((IData)(vlSelf->main__DOT__dedup_out_gap) 
                           | (IData)(vlSelf->main__DOT__unw_seq_gap));
    vlSelf->main__DOT__skid_in_packed = (((IData)(vlSelf->main__DOT__dedup_out_gap) 
                                          << 0x1aU) 
                                         | vlSelf->main__DOT__dedup_out_packed);
    vlSelf->main__DOT__dec_fire = ((IData)(vlSelf->dec_out_ready) 
                                   & (IData)(vlSelf->dec_out_valid));
    vlSelf->main__DOT__u_stats__DOT__cur_latency = 
        ((IData)(vlSelf->mon_cycle_cnt) - vlSelf->main__DOT__u_stats__DOT__entry_cycle);
    vlSelf->main__DOT__u_mold_unwrap__DOT__next_seq_candidate 
        = ((vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
            << 8U) | (QData)((IData)((0xffU & vlSelf->main__DOT__arb_out_data[0U]))));
    vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt 
        = ((0xff00U & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt)) 
           | (0xffU & vlSelf->main__DOT__arb_out_data[0U]));
    vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len 
        = (((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__len_hi_reg) 
            << 8U) | (0xffU & vlSelf->main__DOT__arb_out_data[0U]));
    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_msg_seq 
        = (vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
           + (QData)((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx)));
    vlSelf->main__DOT__dedup_in_packed = (((IData)(vlSelf->main__DOT__unw_msg_first) 
                                           << 0x19U) 
                                          | (((IData)(vlSelf->main__DOT__unw_msg_last) 
                                              << 0x18U) 
                                             | (((IData)(vlSelf->main__DOT__unw_msg_len) 
                                                 << 8U) 
                                                | (IData)(vlSelf->main__DOT__unw_out_byte))));
    if ((0x2000000U & vlSelf->main__DOT__skid_out_packed)) {
        vlSelf->main__DOT__u_itch_dec__DOT__eff_len 
            = (0xffffU & (vlSelf->main__DOT__skid_out_packed 
                          >> 8U));
        vlSelf->main__DOT__u_itch_dec__DOT__cur_idx = 0U;
    } else {
        vlSelf->main__DOT__u_itch_dec__DOT__eff_len 
            = (0xffffU & (IData)(vlSelf->main__DOT__u_itch_dec__DOT__latched_len));
        vlSelf->main__DOT__u_itch_dec__DOT__cur_idx 
            = vlSelf->main__DOT__u_itch_dec__DOT__byte_idx;
    }
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_in 
        = ((IData)(vlSelf->main__DOT__dedup_out_ready) 
           & (IData)(vlSelf->main__DOT__dedup_out_valid));
    vlSelf->main__DOT__dec_in_ready = (1U & ((~ (IData)(vlSelf->dec_out_valid)) 
                                             | (IData)(vlSelf->dec_out_ready)));
    vlSelf->main__DOT__u_lane_framer__DOT__can_push_out 
        = (1U & ((~ (IData)(vlSelf->frame_out_valid)) 
                 | (IData)(vlSelf->frame_out_ready)));
    main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0 
        = ((IData)(vlSelf->main__DOT__dedup_has_seq) 
           & (IData)(vlSelf->main__DOT__unw_msg_first));
    vlSelf->main__DOT__u_ab_arb__DOT__a_pkt_start = 
        (1U & (vlSelf->main__DOT__u_fifo_a__DOT__mem
               [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][2U] 
               >> 0x18U));
    vlSelf->main__DOT__u_ab_arb__DOT__b_pkt_start = 
        (1U & (vlSelf->main__DOT__u_fifo_b__DOT__mem
               [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][2U] 
               >> 0x18U));
    vlSelf->main__DOT__u_fifo_b__DOT__count = (0x7fU 
                                               & ((IData)(vlSelf->main__DOT__u_fifo_b__DOT__wr_ptr) 
                                                  - (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr)));
    main__DOT__u_ab_arb__DOT__b_seq = (((QData)((IData)(
                                                        vlSelf->main__DOT__u_fifo_b__DOT__mem
                                                        [
                                                        (0x3fU 
                                                         & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][2U])) 
                                        << 0x28U) | 
                                       (((QData)((IData)(
                                                         vlSelf->main__DOT__u_fifo_b__DOT__mem
                                                         [
                                                         (0x3fU 
                                                          & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][1U])) 
                                         << 8U) | ((QData)((IData)(
                                                                   vlSelf->main__DOT__u_fifo_b__DOT__mem
                                                                   [
                                                                   (0x3fU 
                                                                    & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][0U])) 
                                                   >> 0x18U)));
    vlSelf->main__DOT__u_fifo_a__DOT__count = (0x7fU 
                                               & ((IData)(vlSelf->main__DOT__u_fifo_a__DOT__wr_ptr) 
                                                  - (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr)));
    main__DOT__u_ab_arb__DOT__a_seq = (((QData)((IData)(
                                                        vlSelf->main__DOT__u_fifo_a__DOT__mem
                                                        [
                                                        (0x3fU 
                                                         & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][2U])) 
                                        << 0x28U) | 
                                       (((QData)((IData)(
                                                         vlSelf->main__DOT__u_fifo_a__DOT__mem
                                                         [
                                                         (0x3fU 
                                                          & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][1U])) 
                                         << 8U) | ((QData)((IData)(
                                                                   vlSelf->main__DOT__u_fifo_a__DOT__mem
                                                                   [
                                                                   (0x3fU 
                                                                    & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][0U])) 
                                                   >> 0x18U)));
    vlSelf->main__DOT__u_itch_dec__DOT__eff_type = 
        (0xffU & ((0U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__cur_idx))
                   ? vlSelf->main__DOT__skid_out_packed
                   : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                  [0U]));
    vlSelf->main__DOT__framer_in_ready = ((~ (IData)(vlSelf->main__DOT__u_lane_framer__DOT__hold_flush)) 
                                          & ((8U != vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt) 
                                             | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__can_push_out)));
    vlSelf->main__DOT__u_seq_dedup__DOT__is_gap_first 
        = ((IData)(main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0) 
           & (vlSelf->main__DOT__unw_msg_seq > vlSelf->main__DOT__dedup_exp_seq));
    vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first 
        = ((IData)(main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0) 
           & (vlSelf->main__DOT__unw_msg_seq < vlSelf->main__DOT__dedup_exp_seq));
    vlSelf->main__DOT__u_ab_arb__DOT__hold_b = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__in_pkt) 
                                                & ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__sel) 
                                                   & ((~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__b_pkt_start)) 
                                                      & (0U 
                                                         != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)))));
    main__DOT__u_ab_arb__DOT__b_is_behind = ((IData)(vlSelf->main__DOT__dedup_has_seq) 
                                             & (main__DOT__u_ab_arb__DOT__b_seq 
                                                < vlSelf->main__DOT__dedup_exp_seq));
    main__DOT__u_ab_arb__DOT__b_is_exp = (1U & ((~ (IData)(vlSelf->main__DOT__dedup_has_seq)) 
                                                | (main__DOT__u_ab_arb__DOT__b_seq 
                                                   == vlSelf->main__DOT__dedup_exp_seq)));
    vlSelf->main__DOT__u_ab_arb__DOT__hold_a = ((~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__sel)) 
                                                & ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__in_pkt) 
                                                   & ((~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__a_pkt_start)) 
                                                      & (0U 
                                                         != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)))));
    main__DOT__u_ab_arb__DOT__a_is_behind = ((IData)(vlSelf->main__DOT__dedup_has_seq) 
                                             & (main__DOT__u_ab_arb__DOT__a_seq 
                                                < vlSelf->main__DOT__dedup_exp_seq));
    main__DOT__u_ab_arb__DOT__a_is_exp = (1U & ((~ (IData)(vlSelf->main__DOT__dedup_has_seq)) 
                                                | (main__DOT__u_ab_arb__DOT__a_seq 
                                                   == vlSelf->main__DOT__dedup_exp_seq)));
    vlSelf->main__DOT__u_itch_dec__DOT__known_type 
        = ((((((((0x41U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)) 
                 | (0x46U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
                | (0x45U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
               | (0x43U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
              | (0x58U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
             | (0x44U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
            | (0x55U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
           | (0x50U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)));
    vlSelf->main__DOT__u_itch_dec__DOT__exp_len_match 
        = (((((((((0x41U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)) 
                  | (0x46U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
                 | (0x45U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
                | (0x43U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
               | (0x58U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
              | (0x44U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
             | (0x55U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
            | (0x50U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
           && ((0x41U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                ? (0x24U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                : ((0x46U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                    ? (0x28U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                    : ((0x45U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                        ? (0x1fU == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                        : ((0x43U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                            ? (0x24U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                            : ((0x58U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                                ? (0x17U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                                : ((0x44U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                                    ? (0x13U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                                    : ((0x55U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))
                                        ? (0x23U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))
                                        : (0x2cU == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_len))))))))));
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out 
        = (((IData)(vlSelf->main__DOT__dec_in_ready) 
            & (IData)(vlSelf->main__DOT__framer_in_ready)) 
           & (IData)(vlSelf->main__DOT__skid_out_valid));
    vlSelf->main__DOT__u_lane_framer__DOT__fire_in 
        = (((IData)(vlSelf->main__DOT__dec_in_ready) 
            & (IData)(vlSelf->main__DOT__skid_out_valid)) 
           & (IData)(vlSelf->main__DOT__framer_in_ready));
    vlSelf->main__DOT__unw_out_ready = (1U & ((IData)(vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first) 
                                              | (((~ (IData)(vlSelf->main__DOT__unw_msg_first)) 
                                                  & (IData)(vlSelf->main__DOT__u_seq_dedup__DOT__drop_cur_msg)) 
                                                 | ((~ (IData)(vlSelf->main__DOT__dedup_out_valid)) 
                                                    | (IData)(vlSelf->main__DOT__dedup_out_ready)))));
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1 
        = (1U & ((~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_a)) 
                 & (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_b))));
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2 
        = (1U & (~ (((0U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                     & (IData)(main__DOT__u_ab_arb__DOT__a_is_exp)) 
                    | ((0U != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                       & (IData)(main__DOT__u_ab_arb__DOT__b_is_exp)))));
    vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb 
        = (1U & (~ (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_valid)));
    if (vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_in) {
        vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb 
            = (1U & ((~ (IData)(vlSelf->main__DOT__skid_out_valid)) 
                     | (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out)));
    } else if (vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out) {
        vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb = 1U;
    }
    vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
        = vlSelf->main__DOT__u_lane_framer__DOT__lane_keep;
    vlSelf->main__DOT__u_lane_framer__DOT__next_data 
        = vlSelf->main__DOT__u_lane_framer__DOT__lane_buf;
    vlSelf->main__DOT__u_lane_framer__DOT__next_cnt 
        = vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt;
    vlSelf->main__DOT__u_lane_framer__DOT__next_flush = 0U;
    if (vlSelf->main__DOT__u_lane_framer__DOT__fire_in) {
        if ((8U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
            vlSelf->main__DOT__u_lane_framer__DOT__next_keep = 0U;
            vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                = (1U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
            vlSelf->main__DOT__u_lane_framer__DOT__next_data = 0ULL;
            vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                = ((0xffffffffffffff00ULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                   | (IData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))));
            vlSelf->main__DOT__u_lane_framer__DOT__next_cnt = 1U;
            vlSelf->main__DOT__u_lane_framer__DOT__next_flush 
                = (1U & (vlSelf->main__DOT__skid_out_packed 
                         >> 0x18U));
        } else {
            if ((0U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (1U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffffffffffffff00ULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | (IData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))));
            }
            if ((1U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (2U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffffffffffff00ffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 8U));
            }
            if ((2U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (4U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffffffffff00ffffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 0x10U));
            }
            if ((3U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (8U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffffffff00ffffffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 0x18U));
            }
            if ((4U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (0x10U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffffff00ffffffffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 0x20U));
            }
            if ((5U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (0x20U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffff00ffffffffffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 0x28U));
            }
            if ((6U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (0x40U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xff00ffffffffffffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 0x30U));
            }
            if ((7U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt)) {
                vlSelf->main__DOT__u_lane_framer__DOT__next_keep 
                    = (0x80U | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__next_keep));
                vlSelf->main__DOT__u_lane_framer__DOT__next_data 
                    = ((0xffffffffffffffULL & vlSelf->main__DOT__u_lane_framer__DOT__next_data) 
                       | ((QData)((IData)((0xffU & vlSelf->main__DOT__skid_out_packed))) 
                          << 0x38U));
            }
            vlSelf->main__DOT__u_lane_framer__DOT__next_cnt 
                = ((IData)(1U) + vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt);
            vlSelf->main__DOT__u_lane_framer__DOT__next_flush 
                = (1U & ((8U == vlSelf->main__DOT__u_lane_framer__DOT__next_cnt) 
                         | (vlSelf->main__DOT__skid_out_packed 
                            >> 0x18U)));
        }
    }
    vlSelf->main__DOT__u_seq_dedup__DOT__fire_in = 
        ((IData)(vlSelf->main__DOT__unw_out_valid) 
         & (IData)(vlSelf->main__DOT__unw_out_ready));
    vlSelf->main__DOT__arb_out_ready = (1U & ((3U != (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__state)) 
                                              | ((~ (IData)(vlSelf->main__DOT__unw_out_valid)) 
                                                 | (IData)(vlSelf->main__DOT__unw_out_ready))));
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_3 
        = ((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2) 
           & ((~ (((0U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                   & (IData)(main__DOT__u_ab_arb__DOT__a_is_behind)) 
                  | ((0U != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                     & (IData)(main__DOT__u_ab_arb__DOT__b_is_behind)))) 
              & (((0U == (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                  | ((IData)(vlSelf->main__DOT__dedup_has_seq) 
                     & (main__DOT__u_ab_arb__DOT__a_seq 
                        > vlSelf->main__DOT__dedup_exp_seq))) 
                 & (((0U == (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                     | ((IData)(vlSelf->main__DOT__dedup_has_seq) 
                        & (main__DOT__u_ab_arb__DOT__b_seq 
                           > vlSelf->main__DOT__dedup_exp_seq))) 
                    & ((0U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                       | (0U != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)))))));
    vlSelf->main__DOT__u_ab_arb__DOT__can_push = (1U 
                                                  & ((~ (IData)(vlSelf->main__DOT__arb_out_valid)) 
                                                     | (IData)(vlSelf->main__DOT__arb_out_ready)));
    main__DOT__u_ab_arb__DOT__start_a = ((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1) 
                                         & ((0U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                                            & ((IData)(main__DOT__u_ab_arb__DOT__a_is_exp) 
                                               | (((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2) 
                                                   & (IData)(main__DOT__u_ab_arb__DOT__a_is_behind)) 
                                                  | (IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_3)))));
    main__DOT__u_ab_arb__DOT__a_can_step = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt) 
                                            | (IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push));
    main__DOT__u_ab_arb__DOT__cand_a = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_a) 
                                        | (IData)(main__DOT__u_ab_arb__DOT__start_a));
    main__DOT__u_ab_arb__DOT__cand_b = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_b) 
                                        | ((~ (IData)(main__DOT__u_ab_arb__DOT__start_a)) 
                                           & ((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1) 
                                              & ((0U 
                                                  != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                                                 & ((IData)(main__DOT__u_ab_arb__DOT__b_is_exp) 
                                                    | (((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2) 
                                                        & (IData)(main__DOT__u_ab_arb__DOT__b_is_behind)) 
                                                       | (IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_3)))))));
    main__DOT__a_fifo_rd_en = ((IData)(main__DOT__u_ab_arb__DOT__a_can_step) 
                               & (IData)(main__DOT__u_ab_arb__DOT__cand_a));
    main__DOT__u_ab_arb__DOT____VdfgExtracted_h7b2153a1__0 
        = ((IData)(main__DOT__u_ab_arb__DOT__cand_a) 
           & (IData)(main__DOT__u_ab_arb__DOT__a_can_step));
    main__DOT__b_fifo_rd_en = ((IData)(main__DOT__u_ab_arb__DOT__a_can_step) 
                               & (IData)(main__DOT__u_ab_arb__DOT__cand_b));
    main__DOT__u_ab_arb__DOT____VdfgExtracted_h9928ad5b__0 
        = ((IData)(main__DOT__u_ab_arb__DOT__cand_b) 
           & (IData)(main__DOT__u_ab_arb__DOT__a_can_step));
    vlSelf->a_in_ready = ((0x40U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                          | (IData)(main__DOT__a_fifo_rd_en));
    vlSelf->main__DOT__u_fifo_a__DOT__do_read = ((0U 
                                                  != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                                                 & (IData)(main__DOT__a_fifo_rd_en));
    vlSelf->main__DOT__u_ab_arb__DOT__take_a = 0U;
    vlSelf->b_in_ready = ((0x40U != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                          | (IData)(main__DOT__b_fifo_rd_en));
    vlSelf->main__DOT__u_fifo_b__DOT__do_read = ((0U 
                                                  != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                                                 & (IData)(main__DOT__b_fifo_rd_en));
    vlSelf->main__DOT__u_ab_arb__DOT__take_b = 0U;
    if ((1U & (~ (IData)(main__DOT__u_ab_arb__DOT____VdfgExtracted_h7b2153a1__0)))) {
        if (main__DOT__u_ab_arb__DOT____VdfgExtracted_h9928ad5b__0) {
            vlSelf->main__DOT__u_ab_arb__DOT__take_b = 1U;
        }
    }
    vlSelf->main__DOT__u_ab_arb__DOT__pass_out = 0U;
    if (main__DOT__u_ab_arb__DOT____VdfgExtracted_h7b2153a1__0) {
        vlSelf->main__DOT__u_ab_arb__DOT__take_a = 1U;
        vlSelf->main__DOT__u_ab_arb__DOT__pass_out 
            = (1U & ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_a)
                      ? (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt))
                      : (IData)(main__DOT__u_ab_arb__DOT__a_is_exp)));
    } else if (main__DOT__u_ab_arb__DOT____VdfgExtracted_h9928ad5b__0) {
        vlSelf->main__DOT__u_ab_arb__DOT__pass_out 
            = (1U & ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_b)
                      ? (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt))
                      : (IData)(main__DOT__u_ab_arb__DOT__b_is_exp)));
    }
}

VL_ATTR_COLD void Vmain___024root___eval_triggers__stl(Vmain___024root* vlSelf);

VL_ATTR_COLD bool Vmain___024root___eval_phase__stl(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vmain___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vmain___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__ico(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ vlSelf->__VicoTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__act(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ vlSelf->__VactTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge clk or negedge rst_n)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__nba(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ vlSelf->__VnbaTriggered.any()))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk or negedge rst_n)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vmain___024root___ctor_var_reset(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst_n = VL_RAND_RESET_I(1);
    vlSelf->a_in_valid = VL_RAND_RESET_I(1);
    vlSelf->a_in_ready = VL_RAND_RESET_I(1);
    vlSelf->a_in_byte = VL_RAND_RESET_I(8);
    vlSelf->a_in_pkt_start = VL_RAND_RESET_I(1);
    vlSelf->a_in_seq = VL_RAND_RESET_Q(64);
    vlSelf->a_in_msg_cnt = VL_RAND_RESET_I(16);
    vlSelf->b_in_valid = VL_RAND_RESET_I(1);
    vlSelf->b_in_ready = VL_RAND_RESET_I(1);
    vlSelf->b_in_byte = VL_RAND_RESET_I(8);
    vlSelf->b_in_pkt_start = VL_RAND_RESET_I(1);
    vlSelf->b_in_seq = VL_RAND_RESET_Q(64);
    vlSelf->b_in_msg_cnt = VL_RAND_RESET_I(16);
    vlSelf->frame_out_valid = VL_RAND_RESET_I(1);
    vlSelf->frame_out_ready = VL_RAND_RESET_I(1);
    vlSelf->frame_out_data = VL_RAND_RESET_Q(64);
    vlSelf->frame_out_keep = VL_RAND_RESET_I(8);
    vlSelf->frame_out_last = VL_RAND_RESET_I(1);
    vlSelf->dec_out_valid = VL_RAND_RESET_I(1);
    vlSelf->dec_out_ready = VL_RAND_RESET_I(1);
    vlSelf->msg_type = VL_RAND_RESET_I(8);
    vlSelf->stock_locate = VL_RAND_RESET_I(16);
    vlSelf->tracking_num = VL_RAND_RESET_I(16);
    vlSelf->timestamp = VL_RAND_RESET_Q(48);
    vlSelf->order_ref = VL_RAND_RESET_Q(64);
    vlSelf->new_order_ref = VL_RAND_RESET_Q(64);
    vlSelf->side = VL_RAND_RESET_I(8);
    vlSelf->shares = VL_RAND_RESET_I(32);
    vlSelf->price = VL_RAND_RESET_I(32);
    vlSelf->msg_len_out = VL_RAND_RESET_I(16);
    vlSelf->len_err = VL_RAND_RESET_I(1);
    vlSelf->unk_type_err = VL_RAND_RESET_I(1);
    vlSelf->seq_gap_out = VL_RAND_RESET_I(1);
    vlSelf->mon_cycle_cnt = VL_RAND_RESET_Q(64);
    vlSelf->mon_stall_cnt = VL_RAND_RESET_Q(64);
    vlSelf->mon_msg_cnt = VL_RAND_RESET_Q(64);
    vlSelf->mon_gap_cnt = VL_RAND_RESET_Q(64);
    vlSelf->mon_err_cnt = VL_RAND_RESET_Q(64);
    vlSelf->mon_last_lat_cycles = VL_RAND_RESET_I(32);
    vlSelf->mon_max_lat_cycles = VL_RAND_RESET_I(32);
    vlSelf->main__DOT__arb_out_valid = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__arb_out_ready = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(89, vlSelf->main__DOT__arb_out_data);
    vlSelf->main__DOT__dedup_exp_seq = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__dedup_has_seq = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__unw_out_valid = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__unw_out_ready = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__unw_out_byte = VL_RAND_RESET_I(8);
    vlSelf->main__DOT__unw_msg_first = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__unw_msg_last = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__unw_msg_len = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__unw_msg_seq = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__unw_seq_gap = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__dedup_in_packed = VL_RAND_RESET_I(26);
    vlSelf->main__DOT__dedup_out_valid = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__dedup_out_ready = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__dedup_out_packed = VL_RAND_RESET_I(26);
    vlSelf->main__DOT__dedup_out_gap = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__skid_out_valid = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__skid_in_packed = VL_RAND_RESET_I(27);
    vlSelf->main__DOT__skid_out_packed = VL_RAND_RESET_I(27);
    vlSelf->main__DOT__framer_in_ready = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__dec_in_ready = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__dec_fire = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 64; ++__Vi0) {
        VL_RAND_RESET_W(89, vlSelf->main__DOT__u_fifo_a__DOT__mem[__Vi0]);
    }
    vlSelf->main__DOT__u_fifo_a__DOT__wr_ptr = VL_RAND_RESET_I(7);
    vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr = VL_RAND_RESET_I(7);
    vlSelf->main__DOT__u_fifo_a__DOT__count = VL_RAND_RESET_I(7);
    vlSelf->main__DOT__u_fifo_a__DOT__do_read = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 64; ++__Vi0) {
        VL_RAND_RESET_W(89, vlSelf->main__DOT__u_fifo_b__DOT__mem[__Vi0]);
    }
    vlSelf->main__DOT__u_fifo_b__DOT__wr_ptr = VL_RAND_RESET_I(7);
    vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr = VL_RAND_RESET_I(7);
    vlSelf->main__DOT__u_fifo_b__DOT__count = VL_RAND_RESET_I(7);
    vlSelf->main__DOT__u_fifo_b__DOT__do_read = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__a_pkt_start = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__b_pkt_start = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__sel = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__in_pkt = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__take_a = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__take_b = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__pass_out = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__can_push = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__hold_a = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_ab_arb__DOT__hold_b = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_mold_unwrap__DOT__state = VL_RAND_RESET_I(3);
    vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt = VL_RAND_RESET_I(5);
    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__u_mold_unwrap__DOT__exp_seq = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__u_mold_unwrap__DOT__has_seq = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_len = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_mold_unwrap__DOT__byte_rem = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_mold_unwrap__DOT__len_hi_reg = VL_RAND_RESET_I(8);
    vlSelf->main__DOT__u_mold_unwrap__DOT__next_seq_candidate = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_msg_seq = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__u_seq_dedup__DOT__drop_cur_msg = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_seq_dedup__DOT__is_gap_first = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_seq_dedup__DOT__fire_in = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_data = VL_RAND_RESET_I(27);
    vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_valid = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_in = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_lane_framer__DOT__lane_buf = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__u_lane_framer__DOT__lane_keep = VL_RAND_RESET_I(8);
    vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt = VL_RAND_RESET_I(32);
    vlSelf->main__DOT__u_lane_framer__DOT__hold_flush = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_lane_framer__DOT__hold_last = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_lane_framer__DOT__can_push_out = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_lane_framer__DOT__beat_full = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_lane_framer__DOT__fire_in = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_lane_framer__DOT__next_data = VL_RAND_RESET_Q(64);
    vlSelf->main__DOT__u_lane_framer__DOT__next_keep = VL_RAND_RESET_I(8);
    vlSelf->main__DOT__u_lane_framer__DOT__next_cnt = VL_RAND_RESET_I(32);
    vlSelf->main__DOT__u_lane_framer__DOT__next_flush = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 48; ++__Vi0) {
        vlSelf->main__DOT__u_itch_dec__DOT__buf_mem[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->main__DOT__u_itch_dec__DOT__byte_idx = VL_RAND_RESET_I(6);
    vlSelf->main__DOT__u_itch_dec__DOT__latched_len = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_itch_dec__DOT__cur_idx = VL_RAND_RESET_I(6);
    vlSelf->main__DOT__u_itch_dec__DOT__eff_type = VL_RAND_RESET_I(8);
    vlSelf->main__DOT__u_itch_dec__DOT__eff_len = VL_RAND_RESET_I(16);
    vlSelf->main__DOT__u_itch_dec__DOT__exp_len_match = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_itch_dec__DOT__known_type = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_itch_dec__DOT____Vlvbound_h4d10569b__0 = VL_RAND_RESET_I(8);
    vlSelf->main__DOT__u_stats__DOT__entry_cycle = VL_RAND_RESET_I(32);
    vlSelf->main__DOT__u_stats__DOT__in_flight = VL_RAND_RESET_I(1);
    vlSelf->main__DOT__u_stats__DOT__cur_latency = VL_RAND_RESET_I(32);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__rst_n__0 = VL_RAND_RESET_I(1);
}
