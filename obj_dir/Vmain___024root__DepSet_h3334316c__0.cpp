// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vmain.h for the primary calling header

#include "Vmain__pch.h"
#include "Vmain___024root.h"

void Vmain___024root___ico_sequent__TOP__0(Vmain___024root* vlSelf);

void Vmain___024root___eval_ico(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vmain___024root___ico_sequent__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vmain___024root___ico_sequent__TOP__0(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___ico_sequent__TOP__0\n"); );
    // Body
    vlSelf->main__DOT__dec_fire = ((IData)(vlSelf->dec_out_ready) 
                                   & (IData)(vlSelf->dec_out_valid));
    vlSelf->main__DOT__dec_in_ready = (1U & ((~ (IData)(vlSelf->dec_out_valid)) 
                                             | (IData)(vlSelf->dec_out_ready)));
    vlSelf->main__DOT__u_lane_framer__DOT__can_push_out 
        = (1U & ((~ (IData)(vlSelf->frame_out_valid)) 
                 | (IData)(vlSelf->frame_out_ready)));
    vlSelf->main__DOT__framer_in_ready = ((~ (IData)(vlSelf->main__DOT__u_lane_framer__DOT__hold_flush)) 
                                          & ((8U != vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt) 
                                             | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__can_push_out)));
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out 
        = (((IData)(vlSelf->main__DOT__dec_in_ready) 
            & (IData)(vlSelf->main__DOT__framer_in_ready)) 
           & (IData)(vlSelf->main__DOT__skid_out_valid));
    vlSelf->main__DOT__u_lane_framer__DOT__fire_in 
        = (((IData)(vlSelf->main__DOT__dec_in_ready) 
            & (IData)(vlSelf->main__DOT__skid_out_valid)) 
           & (IData)(vlSelf->main__DOT__framer_in_ready));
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
}

void Vmain___024root___eval_triggers__ico(Vmain___024root* vlSelf);

bool Vmain___024root___eval_phase__ico(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vmain___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vmain___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vmain___024root___eval_act(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_act\n"); );
}

void Vmain___024root___nba_sequent__TOP__0(Vmain___024root* vlSelf);

void Vmain___024root___eval_nba(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vmain___024root___nba_sequent__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vmain___024root___nba_sequent__TOP__0(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___nba_sequent__TOP__0\n"); );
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
    SData/*15:0*/ main__DOT__u_lane_framer__DOT__latched_len;
    main__DOT__u_lane_framer__DOT__latched_len = 0;
    CData/*0:0*/ main__DOT__u_lane_framer__DOT__has_msg_len;
    main__DOT__u_lane_framer__DOT__has_msg_len = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_val = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__Vfuncout;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_idx;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_idx = 0;
    CData/*7:0*/ __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_val;
    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_val = 0;
    CData/*6:0*/ __Vdly__main__DOT__u_fifo_a__DOT__rd_ptr;
    __Vdly__main__DOT__u_fifo_a__DOT__rd_ptr = 0;
    VlWide<3>/*88:0*/ __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0;
    VL_ZERO_W(89, __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0);
    CData/*5:0*/ __VdlyDim0__main__DOT__u_fifo_a__DOT__mem__v0;
    __VdlyDim0__main__DOT__u_fifo_a__DOT__mem__v0 = 0;
    CData/*6:0*/ __Vdly__main__DOT__u_fifo_b__DOT__rd_ptr;
    __Vdly__main__DOT__u_fifo_b__DOT__rd_ptr = 0;
    VlWide<3>/*88:0*/ __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0;
    VL_ZERO_W(89, __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0);
    CData/*5:0*/ __VdlyDim0__main__DOT__u_fifo_b__DOT__mem__v0;
    __VdlyDim0__main__DOT__u_fifo_b__DOT__mem__v0 = 0;
    CData/*0:0*/ __Vdly__main__DOT__arb_out_valid;
    __Vdly__main__DOT__arb_out_valid = 0;
    CData/*2:0*/ __Vdly__main__DOT__u_mold_unwrap__DOT__state;
    __Vdly__main__DOT__u_mold_unwrap__DOT__state = 0;
    SData/*15:0*/ __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx;
    __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx = 0;
    SData/*15:0*/ __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem;
    __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem = 0;
    QData/*63:0*/ __Vdly__main__DOT__u_mold_unwrap__DOT__cur_seq;
    __Vdly__main__DOT__u_mold_unwrap__DOT__cur_seq = 0;
    CData/*4:0*/ __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt;
    __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt = 0;
    QData/*63:0*/ __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq;
    __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq = 0;
    IData/*26:0*/ __Vdly__main__DOT__u_skid_pre_fork__DOT__skid_data;
    __Vdly__main__DOT__u_skid_pre_fork__DOT__skid_data = 0;
    QData/*63:0*/ __Vdly__main__DOT__u_lane_framer__DOT__lane_buf;
    __Vdly__main__DOT__u_lane_framer__DOT__lane_buf = 0;
    CData/*7:0*/ __Vdly__main__DOT__u_lane_framer__DOT__lane_keep;
    __Vdly__main__DOT__u_lane_framer__DOT__lane_keep = 0;
    CData/*7:0*/ __VdlyVal__main__DOT__u_itch_dec__DOT__buf_mem__v0;
    __VdlyVal__main__DOT__u_itch_dec__DOT__buf_mem__v0 = 0;
    CData/*5:0*/ __VdlyDim0__main__DOT__u_itch_dec__DOT__buf_mem__v0;
    __VdlyDim0__main__DOT__u_itch_dec__DOT__buf_mem__v0 = 0;
    QData/*63:0*/ __Vdly__mon_cycle_cnt;
    __Vdly__mon_cycle_cnt = 0;
    CData/*0:0*/ __Vdly__main__DOT__u_stats__DOT__in_flight;
    __Vdly__main__DOT__u_stats__DOT__in_flight = 0;
    CData/*0:0*/ __VdlySet__main__DOT__u_fifo_a__DOT__mem__v0;
    __VdlySet__main__DOT__u_fifo_a__DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__main__DOT__u_fifo_a__DOT__mem__v1;
    __VdlySet__main__DOT__u_fifo_a__DOT__mem__v1 = 0;
    CData/*0:0*/ __VdlySet__main__DOT__u_fifo_b__DOT__mem__v0;
    __VdlySet__main__DOT__u_fifo_b__DOT__mem__v0 = 0;
    CData/*0:0*/ __VdlySet__main__DOT__u_fifo_b__DOT__mem__v1;
    __VdlySet__main__DOT__u_fifo_b__DOT__mem__v1 = 0;
    CData/*0:0*/ __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v0;
    __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v0 = 0;
    CData/*0:0*/ __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v1;
    __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v1 = 0;
    // Body
    __Vdly__main__DOT__u_stats__DOT__in_flight = vlSelf->main__DOT__u_stats__DOT__in_flight;
    __Vdly__mon_cycle_cnt = vlSelf->mon_cycle_cnt;
    __Vdly__main__DOT__u_skid_pre_fork__DOT__skid_data 
        = vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_data;
    __Vdly__main__DOT__arb_out_valid = vlSelf->main__DOT__arb_out_valid;
    __Vdly__main__DOT__u_lane_framer__DOT__lane_keep 
        = vlSelf->main__DOT__u_lane_framer__DOT__lane_keep;
    __Vdly__main__DOT__u_lane_framer__DOT__lane_buf 
        = vlSelf->main__DOT__u_lane_framer__DOT__lane_buf;
    __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v0 = 0U;
    __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v1 = 0U;
    __Vdly__main__DOT__u_fifo_b__DOT__rd_ptr = vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr;
    __Vdly__main__DOT__u_fifo_a__DOT__rd_ptr = vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr;
    __VdlySet__main__DOT__u_fifo_b__DOT__mem__v0 = 0U;
    __VdlySet__main__DOT__u_fifo_b__DOT__mem__v1 = 0U;
    __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq 
        = vlSelf->main__DOT__u_mold_unwrap__DOT__exp_seq;
    __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt 
        = vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt;
    __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem 
        = vlSelf->main__DOT__u_mold_unwrap__DOT__byte_rem;
    __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx 
        = vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx;
    __Vdly__main__DOT__u_mold_unwrap__DOT__cur_seq 
        = vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq;
    __Vdly__main__DOT__u_mold_unwrap__DOT__state = vlSelf->main__DOT__u_mold_unwrap__DOT__state;
    __VdlySet__main__DOT__u_fifo_a__DOT__mem__v0 = 0U;
    __VdlySet__main__DOT__u_fifo_a__DOT__mem__v1 = 0U;
    if (vlSelf->rst_n) {
        if (((~ (IData)(vlSelf->dec_out_ready)) & (IData)(vlSelf->dec_out_valid))) {
            vlSelf->mon_stall_cnt = (1ULL + vlSelf->mon_stall_cnt);
        }
        if ((((IData)(vlSelf->main__DOT__arb_out_valid) 
              & (IData)(vlSelf->main__DOT__arb_out_ready)) 
             & (~ (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push) 
                    & ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__take_a) 
                       | (IData)(vlSelf->main__DOT__u_ab_arb__DOT__take_b))) 
                   & (IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out))))) {
            __Vdly__main__DOT__arb_out_valid = 0U;
        }
        if (vlSelf->main__DOT__u_ab_arb__DOT__take_a) {
            if (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out) 
                 & (IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push))) {
                __Vdly__main__DOT__arb_out_valid = 1U;
            } else if (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push) 
                        & (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out)))) {
                __Vdly__main__DOT__arb_out_valid = 0U;
            }
            vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt 
                = (1U & (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out)));
            vlSelf->main__DOT__u_ab_arb__DOT__sel = 0U;
            vlSelf->main__DOT__u_ab_arb__DOT__in_pkt 
                = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__a_pkt_start) 
                   | (IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_a));
        } else if (vlSelf->main__DOT__u_ab_arb__DOT__take_b) {
            if (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out) 
                 & (IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push))) {
                __Vdly__main__DOT__arb_out_valid = 1U;
            } else if (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push) 
                        & (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out)))) {
                __Vdly__main__DOT__arb_out_valid = 0U;
            }
            vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt 
                = (1U & (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out)));
            vlSelf->main__DOT__u_ab_arb__DOT__sel = 1U;
            vlSelf->main__DOT__u_ab_arb__DOT__in_pkt 
                = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__b_pkt_start) 
                   | (IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_b));
        } else if (vlSelf->main__DOT__u_ab_arb__DOT__can_push) {
            __Vdly__main__DOT__arb_out_valid = 0U;
            vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt = 0U;
            vlSelf->main__DOT__u_ab_arb__DOT__in_pkt = 0U;
        }
        if (((IData)(vlSelf->main__DOT__dec_fire) & 
             ((IData)(vlSelf->len_err) | (IData)(vlSelf->unk_type_err)))) {
            vlSelf->mon_err_cnt = (1ULL + vlSelf->mon_err_cnt);
        }
        if (vlSelf->main__DOT__u_fifo_b__DOT__do_read) {
            __Vdly__main__DOT__u_fifo_b__DOT__rd_ptr 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr)));
        }
        if (vlSelf->main__DOT__u_fifo_a__DOT__do_read) {
            __Vdly__main__DOT__u_fifo_a__DOT__rd_ptr 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr)));
        }
        if (((IData)(vlSelf->b_in_valid) & ((0x40U 
                                             != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                                            | (IData)(vlSelf->main__DOT__u_fifo_b__DOT__do_read)))) {
            __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0[0U] 
                = (((IData)(vlSelf->b_in_seq) << 0x18U) 
                   | (((IData)(vlSelf->b_in_msg_cnt) 
                       << 8U) | (IData)(vlSelf->b_in_byte)));
            __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0[1U] 
                = (((IData)(vlSelf->b_in_seq) >> 8U) 
                   | ((IData)((vlSelf->b_in_seq >> 0x20U)) 
                      << 0x18U));
            __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0[2U] 
                = (((IData)(vlSelf->b_in_pkt_start) 
                    << 0x18U) | ((IData)((vlSelf->b_in_seq 
                                          >> 0x20U)) 
                                 >> 8U));
            __VdlyDim0__main__DOT__u_fifo_b__DOT__mem__v0 
                = (0x3fU & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__wr_ptr));
            __VdlySet__main__DOT__u_fifo_b__DOT__mem__v0 = 1U;
            vlSelf->main__DOT__u_fifo_b__DOT__wr_ptr 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->main__DOT__u_fifo_b__DOT__wr_ptr)));
        }
        if (((IData)(vlSelf->a_in_valid) & ((0x40U 
                                             != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                                            | (IData)(vlSelf->main__DOT__u_fifo_a__DOT__do_read)))) {
            __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0[0U] 
                = (((IData)(vlSelf->a_in_seq) << 0x18U) 
                   | (((IData)(vlSelf->a_in_msg_cnt) 
                       << 8U) | (IData)(vlSelf->a_in_byte)));
            __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0[1U] 
                = (((IData)(vlSelf->a_in_seq) >> 8U) 
                   | ((IData)((vlSelf->a_in_seq >> 0x20U)) 
                      << 0x18U));
            __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0[2U] 
                = (((IData)(vlSelf->a_in_pkt_start) 
                    << 0x18U) | ((IData)((vlSelf->a_in_seq 
                                          >> 0x20U)) 
                                 >> 8U));
            __VdlyDim0__main__DOT__u_fifo_a__DOT__mem__v0 
                = (0x3fU & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__wr_ptr));
            __VdlySet__main__DOT__u_fifo_a__DOT__mem__v0 = 1U;
            vlSelf->main__DOT__u_fifo_a__DOT__wr_ptr 
                = (0x7fU & ((IData)(1U) + (IData)(vlSelf->main__DOT__u_fifo_a__DOT__wr_ptr)));
        }
        if (((IData)(vlSelf->main__DOT__dedup_out_valid) 
             & ((IData)(vlSelf->main__DOT__dedup_out_gap) 
                & (IData)(vlSelf->main__DOT__dedup_out_ready)))) {
            vlSelf->mon_gap_cnt = (1ULL + vlSelf->mon_gap_cnt);
        }
        __Vdly__mon_cycle_cnt = (1ULL + vlSelf->mon_cycle_cnt);
        if (((((IData)(vlSelf->a_in_valid) & ((IData)(vlSelf->a_in_ready) 
                                              & (IData)(vlSelf->a_in_pkt_start))) 
              | ((IData)(vlSelf->b_in_valid) & ((IData)(vlSelf->b_in_ready) 
                                                & (IData)(vlSelf->b_in_pkt_start)))) 
             & (~ (IData)(vlSelf->main__DOT__u_stats__DOT__in_flight)))) {
            vlSelf->main__DOT__u_stats__DOT__entry_cycle 
                = (IData)(vlSelf->mon_cycle_cnt);
            __Vdly__main__DOT__u_stats__DOT__in_flight = 1U;
        }
        if (vlSelf->main__DOT__dec_fire) {
            vlSelf->mon_msg_cnt = (1ULL + vlSelf->mon_msg_cnt);
            if (vlSelf->main__DOT__u_stats__DOT__in_flight) {
                if ((vlSelf->main__DOT__u_stats__DOT__cur_latency 
                     > vlSelf->mon_max_lat_cycles)) {
                    vlSelf->mon_max_lat_cycles = vlSelf->main__DOT__u_stats__DOT__cur_latency;
                }
                vlSelf->mon_last_lat_cycles = vlSelf->main__DOT__u_stats__DOT__cur_latency;
                __Vdly__main__DOT__u_stats__DOT__in_flight = 0U;
            }
        }
        vlSelf->main__DOT__u_stats__DOT__in_flight 
            = __Vdly__main__DOT__u_stats__DOT__in_flight;
        vlSelf->mon_cycle_cnt = __Vdly__mon_cycle_cnt;
        if (((IData)(vlSelf->frame_out_valid) & (IData)(vlSelf->frame_out_ready))) {
            vlSelf->frame_out_valid = 0U;
            vlSelf->frame_out_last = 0U;
        }
        if (vlSelf->main__DOT__u_lane_framer__DOT__hold_flush) {
            if (vlSelf->main__DOT__u_lane_framer__DOT__can_push_out) {
                vlSelf->frame_out_valid = 1U;
                vlSelf->frame_out_data = vlSelf->main__DOT__u_lane_framer__DOT__lane_buf;
                vlSelf->frame_out_keep = vlSelf->main__DOT__u_lane_framer__DOT__lane_keep;
                vlSelf->frame_out_last = vlSelf->main__DOT__u_lane_framer__DOT__hold_last;
                vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt = 0U;
                vlSelf->main__DOT__u_lane_framer__DOT__hold_flush = 0U;
                main__DOT__u_lane_framer__DOT__has_msg_len = 0U;
                __Vdly__main__DOT__u_lane_framer__DOT__lane_buf = 0ULL;
                __Vdly__main__DOT__u_lane_framer__DOT__lane_keep = 0U;
                vlSelf->main__DOT__u_lane_framer__DOT__hold_last = 0U;
            }
        } else if (((IData)(vlSelf->main__DOT__u_lane_framer__DOT__beat_full) 
                    & (~ (IData)(vlSelf->main__DOT__u_lane_framer__DOT__fire_in)))) {
            if (vlSelf->main__DOT__u_lane_framer__DOT__can_push_out) {
                vlSelf->frame_out_valid = 1U;
                vlSelf->frame_out_data = vlSelf->main__DOT__u_lane_framer__DOT__lane_buf;
                vlSelf->frame_out_keep = vlSelf->main__DOT__u_lane_framer__DOT__lane_keep;
                vlSelf->frame_out_last = 0U;
                vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt = 0U;
                vlSelf->main__DOT__u_lane_framer__DOT__hold_last = 0U;
                main__DOT__u_lane_framer__DOT__has_msg_len = 0U;
                __Vdly__main__DOT__u_lane_framer__DOT__lane_buf = 0ULL;
                __Vdly__main__DOT__u_lane_framer__DOT__lane_keep = 0U;
            } else {
                vlSelf->main__DOT__u_lane_framer__DOT__hold_flush = 1U;
                vlSelf->main__DOT__u_lane_framer__DOT__hold_last = 0U;
            }
        } else if (vlSelf->main__DOT__u_lane_framer__DOT__fire_in) {
            if (((IData)(vlSelf->main__DOT__u_lane_framer__DOT__beat_full) 
                 & (IData)(vlSelf->main__DOT__u_lane_framer__DOT__can_push_out))) {
                vlSelf->frame_out_valid = 1U;
                vlSelf->frame_out_data = vlSelf->main__DOT__u_lane_framer__DOT__lane_buf;
                vlSelf->frame_out_keep = vlSelf->main__DOT__u_lane_framer__DOT__lane_keep;
                vlSelf->frame_out_last = 0U;
                vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_cnt;
                vlSelf->main__DOT__u_lane_framer__DOT__hold_flush 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_flush;
                vlSelf->main__DOT__u_lane_framer__DOT__hold_last 
                    = (1U & (vlSelf->main__DOT__skid_out_packed 
                             >> 0x18U));
                if ((IData)((0x2000000U == (0x3000000U 
                                            & vlSelf->main__DOT__skid_out_packed)))) {
                    main__DOT__u_lane_framer__DOT__latched_len 
                        = (0xffffU & (vlSelf->main__DOT__skid_out_packed 
                                      >> 8U));
                    main__DOT__u_lane_framer__DOT__has_msg_len = 1U;
                } else if ((0x1000000U & vlSelf->main__DOT__skid_out_packed)) {
                    main__DOT__u_lane_framer__DOT__has_msg_len = 0U;
                }
                __Vdly__main__DOT__u_lane_framer__DOT__lane_buf 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_data;
                __Vdly__main__DOT__u_lane_framer__DOT__lane_keep 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_keep;
            } else if (vlSelf->main__DOT__u_lane_framer__DOT__next_flush) {
                if (vlSelf->main__DOT__u_lane_framer__DOT__can_push_out) {
                    vlSelf->frame_out_valid = 1U;
                    vlSelf->frame_out_data = vlSelf->main__DOT__u_lane_framer__DOT__next_data;
                    vlSelf->frame_out_keep = vlSelf->main__DOT__u_lane_framer__DOT__next_keep;
                    vlSelf->frame_out_last = (1U & 
                                              (vlSelf->main__DOT__skid_out_packed 
                                               >> 0x18U));
                    __Vdly__main__DOT__u_lane_framer__DOT__lane_buf = 0ULL;
                    __Vdly__main__DOT__u_lane_framer__DOT__lane_keep = 0U;
                    vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt = 0U;
                    vlSelf->main__DOT__u_lane_framer__DOT__hold_flush = 0U;
                    vlSelf->main__DOT__u_lane_framer__DOT__hold_last = 0U;
                    main__DOT__u_lane_framer__DOT__has_msg_len = 0U;
                } else {
                    __Vdly__main__DOT__u_lane_framer__DOT__lane_buf 
                        = vlSelf->main__DOT__u_lane_framer__DOT__next_data;
                    __Vdly__main__DOT__u_lane_framer__DOT__lane_keep 
                        = vlSelf->main__DOT__u_lane_framer__DOT__next_keep;
                    vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt 
                        = vlSelf->main__DOT__u_lane_framer__DOT__next_cnt;
                    vlSelf->main__DOT__u_lane_framer__DOT__hold_flush = 1U;
                    vlSelf->main__DOT__u_lane_framer__DOT__hold_last 
                        = (1U & (vlSelf->main__DOT__skid_out_packed 
                                 >> 0x18U));
                    if ((IData)((0x2000000U == (0x3000000U 
                                                & vlSelf->main__DOT__skid_out_packed)))) {
                        main__DOT__u_lane_framer__DOT__latched_len 
                            = (0xffffU & (vlSelf->main__DOT__skid_out_packed 
                                          >> 8U));
                        main__DOT__u_lane_framer__DOT__has_msg_len = 1U;
                    }
                }
            } else {
                __Vdly__main__DOT__u_lane_framer__DOT__lane_buf 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_data;
                __Vdly__main__DOT__u_lane_framer__DOT__lane_keep 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_keep;
                vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt 
                    = vlSelf->main__DOT__u_lane_framer__DOT__next_cnt;
                if ((IData)((0x2000000U == (0x3000000U 
                                            & vlSelf->main__DOT__skid_out_packed)))) {
                    main__DOT__u_lane_framer__DOT__latched_len 
                        = (0xffffU & (vlSelf->main__DOT__skid_out_packed 
                                      >> 8U));
                    main__DOT__u_lane_framer__DOT__has_msg_len = 1U;
                }
            }
        }
        vlSelf->main__DOT__u_lane_framer__DOT__lane_keep 
            = __Vdly__main__DOT__u_lane_framer__DOT__lane_keep;
        vlSelf->main__DOT__u_lane_framer__DOT__lane_buf 
            = __Vdly__main__DOT__u_lane_framer__DOT__lane_buf;
        if (vlSelf->main__DOT__u_seq_dedup__DOT__fire_in) {
            if (vlSelf->main__DOT__unw_msg_first) {
                if ((1U & (~ (IData)(vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first)))) {
                    vlSelf->main__DOT__dedup_has_seq = 1U;
                    vlSelf->main__DOT__dedup_exp_seq 
                        = (1ULL + vlSelf->main__DOT__unw_msg_seq);
                }
            }
        }
    } else {
        vlSelf->mon_msg_cnt = 0ULL;
        vlSelf->mon_stall_cnt = 0ULL;
        __Vdly__main__DOT__arb_out_valid = 0U;
        vlSelf->mon_err_cnt = 0ULL;
        __Vdly__main__DOT__u_fifo_b__DOT__rd_ptr = 0U;
        __Vdly__main__DOT__u_fifo_a__DOT__rd_ptr = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__wr_ptr = 0U;
        __VdlySet__main__DOT__u_fifo_b__DOT__mem__v1 = 1U;
        vlSelf->main__DOT__u_fifo_a__DOT__wr_ptr = 0U;
        __VdlySet__main__DOT__u_fifo_a__DOT__mem__v1 = 1U;
        vlSelf->mon_gap_cnt = 0ULL;
        vlSelf->mon_max_lat_cycles = 0U;
        __Vdly__mon_cycle_cnt = 0ULL;
        vlSelf->mon_last_lat_cycles = 0U;
        vlSelf->main__DOT__u_stats__DOT__entry_cycle = 0U;
        __Vdly__main__DOT__u_stats__DOT__in_flight = 0U;
        vlSelf->main__DOT__u_stats__DOT__in_flight 
            = __Vdly__main__DOT__u_stats__DOT__in_flight;
        vlSelf->mon_cycle_cnt = __Vdly__mon_cycle_cnt;
        vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt = 0U;
        vlSelf->main__DOT__u_ab_arb__DOT__sel = 0U;
        vlSelf->frame_out_valid = 0U;
        __Vdly__main__DOT__u_lane_framer__DOT__lane_buf = 0ULL;
        __Vdly__main__DOT__u_lane_framer__DOT__lane_keep = 0U;
        vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt = 0U;
        vlSelf->main__DOT__u_lane_framer__DOT__hold_flush = 0U;
        vlSelf->main__DOT__u_lane_framer__DOT__hold_last = 0U;
        main__DOT__u_lane_framer__DOT__latched_len = 0U;
        main__DOT__u_lane_framer__DOT__has_msg_len = 0U;
        vlSelf->frame_out_data = 0ULL;
        vlSelf->frame_out_keep = 0U;
        vlSelf->frame_out_last = 0U;
        vlSelf->main__DOT__u_lane_framer__DOT__lane_keep 
            = __Vdly__main__DOT__u_lane_framer__DOT__lane_keep;
        vlSelf->main__DOT__u_lane_framer__DOT__lane_buf 
            = __Vdly__main__DOT__u_lane_framer__DOT__lane_buf;
        vlSelf->main__DOT__u_ab_arb__DOT__in_pkt = 0U;
        vlSelf->main__DOT__dedup_has_seq = 0U;
        vlSelf->main__DOT__dedup_exp_seq = 0ULL;
    }
    if (vlSelf->rst_n) {
        if (((IData)(vlSelf->dec_out_valid) & (IData)(vlSelf->dec_out_ready))) {
            vlSelf->dec_out_valid = 0U;
            vlSelf->len_err = 0U;
            vlSelf->unk_type_err = 0U;
        }
        if ((((IData)(vlSelf->main__DOT__framer_in_ready) 
              & (IData)(vlSelf->main__DOT__skid_out_valid)) 
             & (IData)(vlSelf->main__DOT__dec_in_ready))) {
            if ((IData)((0x2000000U == (0x3000000U 
                                        & vlSelf->main__DOT__skid_out_packed)))) {
                vlSelf->main__DOT__u_itch_dec__DOT__latched_len 
                    = (0xffffU & (vlSelf->main__DOT__skid_out_packed 
                                  >> 8U));
            }
            if ((0x1000000U & vlSelf->main__DOT__skid_out_packed)) {
                vlSelf->dec_out_valid = 1U;
                vlSelf->msg_type = vlSelf->main__DOT__u_itch_dec__DOT__eff_type;
                vlSelf->msg_len_out = vlSelf->main__DOT__u_itch_dec__DOT__eff_len;
                vlSelf->stock_locate = ((([&]() {
                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_val 
                                    = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_idx 
                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__Vfuncout 
                                    = ((1U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_idx))
                                        ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__write_val)
                                        : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                       [1U]);
                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__0__Vfuncout)) 
                                         << 8U) | ([&]() {
                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_val 
                                = (0xffU & vlSelf->main__DOT__skid_out_packed);
                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_idx 
                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__Vfuncout 
                                = ((2U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_idx))
                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__write_val)
                                    : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                   [2U]);
                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__1__Vfuncout)));
                vlSelf->unk_type_err = (1U & (~ (IData)(vlSelf->main__DOT__u_itch_dec__DOT__known_type)));
                vlSelf->len_err = ((IData)(vlSelf->main__DOT__u_itch_dec__DOT__known_type) 
                                   & (~ (IData)(vlSelf->main__DOT__u_itch_dec__DOT__exp_len_match)));
                vlSelf->main__DOT__u_itch_dec__DOT__byte_idx = 0U;
                vlSelf->main__DOT__u_itch_dec__DOT__latched_len = 0U;
                vlSelf->tracking_num = ((([&]() {
                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_val 
                                    = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_idx 
                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__Vfuncout 
                                    = ((3U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_idx))
                                        ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__write_val)
                                        : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                       [3U]);
                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__2__Vfuncout)) 
                                         << 8U) | ([&]() {
                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_val 
                                = (0xffU & vlSelf->main__DOT__skid_out_packed);
                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_idx 
                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__Vfuncout 
                                = ((4U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_idx))
                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__write_val)
                                    : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                   [4U]);
                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__3__Vfuncout)));
                vlSelf->timestamp = (((QData)((IData)(
                                                      ((([&]() {
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_val 
                                                    = 
                                                    (0xffU 
                                                     & vlSelf->main__DOT__skid_out_packed);
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_idx 
                                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__Vfuncout 
                                                    = 
                                                    ((5U 
                                                      == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_idx))
                                                      ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__write_val)
                                                      : 
                                                     vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                     [5U]);
                                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__4__Vfuncout)) 
                                                        << 0x18U) 
                                                       | ((([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__Vfuncout 
                                                        = 
                                                        ((6U 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [6U]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__5__Vfuncout)) 
                                                           << 0x10U) 
                                                          | ((([&]() {
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_val 
                                                            = 
                                                            (0xffU 
                                                             & vlSelf->main__DOT__skid_out_packed);
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_idx 
                                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__Vfuncout 
                                                            = 
                                                            ((7U 
                                                              == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_idx))
                                                              ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__write_val)
                                                              : 
                                                             vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                             [7U]);
                                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__6__Vfuncout)) 
                                                              << 8U) 
                                                             | ([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__Vfuncout 
                                                        = 
                                                        ((8U 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [8U]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__7__Vfuncout))))))) 
                                      << 0x10U) | (QData)((IData)(
                                                                  ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__Vfuncout 
                                                = (
                                                   (9U 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [9U]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__8__Vfuncout)) 
                                                                    << 8U) 
                                                                   | ([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__Vfuncout 
                                            = ((0xaU 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0xaU]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__9__Vfuncout))))));
                vlSelf->order_ref = (((QData)((IData)(
                                                      ((([&]() {
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_val 
                                                    = 
                                                    (0xffU 
                                                     & vlSelf->main__DOT__skid_out_packed);
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_idx 
                                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__Vfuncout 
                                                    = 
                                                    ((0xbU 
                                                      == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_idx))
                                                      ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__write_val)
                                                      : 
                                                     vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                     [0xbU]);
                                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__10__Vfuncout)) 
                                                        << 0x18U) 
                                                       | ((([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__Vfuncout 
                                                        = 
                                                        ((0xcU 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [0xcU]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__11__Vfuncout)) 
                                                           << 0x10U) 
                                                          | ((([&]() {
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_val 
                                                            = 
                                                            (0xffU 
                                                             & vlSelf->main__DOT__skid_out_packed);
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_idx 
                                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__Vfuncout 
                                                            = 
                                                            ((0xdU 
                                                              == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_idx))
                                                              ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__write_val)
                                                              : 
                                                             vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                             [0xdU]);
                                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__12__Vfuncout)) 
                                                              << 8U) 
                                                             | ([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__Vfuncout 
                                                        = 
                                                        ((0xeU 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [0xeU]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__13__Vfuncout))))))) 
                                      << 0x20U) | (QData)((IData)(
                                                                  ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__Vfuncout 
                                                = (
                                                   (0xfU 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [0xfU]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__14__Vfuncout)) 
                                                                    << 0x18U) 
                                                                   | ((([&]() {
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_val 
                                                    = 
                                                    (0xffU 
                                                     & vlSelf->main__DOT__skid_out_packed);
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_idx 
                                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__Vfuncout 
                                                    = 
                                                    ((0x10U 
                                                      == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_idx))
                                                      ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__write_val)
                                                      : 
                                                     vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                     [0x10U]);
                                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__15__Vfuncout)) 
                                                                       << 0x10U) 
                                                                      | ((([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__Vfuncout 
                                                        = 
                                                        ((0x11U 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [0x11U]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__16__Vfuncout)) 
                                                                          << 8U) 
                                                                         | ([&]() {
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_val 
                                                    = 
                                                    (0xffU 
                                                     & vlSelf->main__DOT__skid_out_packed);
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_idx 
                                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__Vfuncout 
                                                    = 
                                                    ((0x12U 
                                                      == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_idx))
                                                      ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__write_val)
                                                      : 
                                                     vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                     [0x12U]);
                                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__17__Vfuncout))))))));
                vlSelf->new_order_ref = 0ULL;
                vlSelf->side = 0U;
                vlSelf->shares = 0U;
                vlSelf->price = 0U;
                if ((((0x41U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)) 
                      | (0x46U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
                     | (0x50U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)))) {
                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_val 
                        = (0xffU & vlSelf->main__DOT__skid_out_packed);
                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_idx 
                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__Vfuncout 
                        = ((0x13U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_idx))
                            ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__write_val)
                            : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                           [0x13U]);
                    vlSelf->side = __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__18__Vfuncout;
                    vlSelf->shares = ((([&]() {
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_val 
                                        = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_idx 
                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__Vfuncout 
                                        = ((0x14U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_idx))
                                            ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__write_val)
                                            : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                           [0x14U]);
                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__19__Vfuncout)) 
                                       << 0x18U) | 
                                      ((([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__Vfuncout 
                                            = ((0x15U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x15U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__20__Vfuncout)) 
                                        << 0x10U) | 
                                       ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__Vfuncout 
                                                = (
                                                   (0x16U 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [0x16U]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__21__Vfuncout)) 
                                         << 8U) | ([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__Vfuncout 
                                            = ((0x17U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x17U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__22__Vfuncout)))));
                    vlSelf->price = ((([&]() {
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_val 
                                        = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_idx 
                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__Vfuncout 
                                        = ((0x20U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_idx))
                                            ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__write_val)
                                            : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                           [0x20U]);
                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__23__Vfuncout)) 
                                      << 0x18U) | (
                                                   (([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__Vfuncout 
                                            = ((0x21U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x21U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__24__Vfuncout)) 
                                                    << 0x10U) 
                                                   | ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__Vfuncout 
                                                = (
                                                   (0x22U 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [0x22U]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__25__Vfuncout)) 
                                                       << 8U) 
                                                      | ([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__Vfuncout 
                                            = ((0x23U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x23U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__26__Vfuncout)))));
                } else if ((0x55U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) {
                    vlSelf->new_order_ref = (((QData)((IData)(
                                                              ((([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__Vfuncout 
                                                        = 
                                                        ((0x13U 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [0x13U]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__27__Vfuncout)) 
                                                                << 0x18U) 
                                                               | ((([&]() {
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_val 
                                                            = 
                                                            (0xffU 
                                                             & vlSelf->main__DOT__skid_out_packed);
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_idx 
                                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__Vfuncout 
                                                            = 
                                                            ((0x14U 
                                                              == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_idx))
                                                              ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__write_val)
                                                              : 
                                                             vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                             [0x14U]);
                                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__28__Vfuncout)) 
                                                                   << 0x10U) 
                                                                  | ((([&]() {
                                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_val 
                                                                = 
                                                                (0xffU 
                                                                 & vlSelf->main__DOT__skid_out_packed);
                                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_idx 
                                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__Vfuncout 
                                                                = 
                                                                ((0x15U 
                                                                  == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_idx))
                                                                  ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__write_val)
                                                                  : 
                                                                 vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                                 [0x15U]);
                                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__29__Vfuncout)) 
                                                                      << 8U) 
                                                                     | ([&]() {
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_val 
                                                            = 
                                                            (0xffU 
                                                             & vlSelf->main__DOT__skid_out_packed);
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_idx 
                                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__Vfuncout 
                                                            = 
                                                            ((0x16U 
                                                              == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_idx))
                                                              ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__write_val)
                                                              : 
                                                             vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                             [0x16U]);
                                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__30__Vfuncout))))))) 
                                              << 0x20U) 
                                             | (QData)((IData)(
                                                               ((([&]() {
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_val 
                                                    = 
                                                    (0xffU 
                                                     & vlSelf->main__DOT__skid_out_packed);
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_idx 
                                                    = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__Vfuncout 
                                                    = 
                                                    ((0x17U 
                                                      == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_idx))
                                                      ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__write_val)
                                                      : 
                                                     vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                     [0x17U]);
                                            }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__31__Vfuncout)) 
                                                                 << 0x18U) 
                                                                | ((([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__Vfuncout 
                                                        = 
                                                        ((0x18U 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [0x18U]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__32__Vfuncout)) 
                                                                    << 0x10U) 
                                                                   | ((([&]() {
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_val 
                                                            = 
                                                            (0xffU 
                                                             & vlSelf->main__DOT__skid_out_packed);
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_idx 
                                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__Vfuncout 
                                                            = 
                                                            ((0x19U 
                                                              == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_idx))
                                                              ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__write_val)
                                                              : 
                                                             vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                             [0x19U]);
                                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__33__Vfuncout)) 
                                                                       << 8U) 
                                                                      | ([&]() {
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_val 
                                                        = 
                                                        (0xffU 
                                                         & vlSelf->main__DOT__skid_out_packed);
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_idx 
                                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__Vfuncout 
                                                        = 
                                                        ((0x1aU 
                                                          == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_idx))
                                                          ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__write_val)
                                                          : 
                                                         vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                         [0x1aU]);
                                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__34__Vfuncout))))))));
                    vlSelf->shares = ((([&]() {
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_val 
                                        = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_idx 
                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__Vfuncout 
                                        = ((0x1bU == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_idx))
                                            ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__write_val)
                                            : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                           [0x1bU]);
                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__35__Vfuncout)) 
                                       << 0x18U) | 
                                      ((([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__Vfuncout 
                                            = ((0x1cU 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x1cU]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__36__Vfuncout)) 
                                        << 0x10U) | 
                                       ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__Vfuncout 
                                                = (
                                                   (0x1dU 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [0x1dU]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__37__Vfuncout)) 
                                         << 8U) | ([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__Vfuncout 
                                            = ((0x1eU 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x1eU]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__38__Vfuncout)))));
                    vlSelf->price = ((([&]() {
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_val 
                                        = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_idx 
                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__Vfuncout 
                                        = ((0x1fU == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_idx))
                                            ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__write_val)
                                            : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                           [0x1fU]);
                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__39__Vfuncout)) 
                                      << 0x18U) | (
                                                   (([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__Vfuncout 
                                            = ((0x20U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x20U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__40__Vfuncout)) 
                                                    << 0x10U) 
                                                   | ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__Vfuncout 
                                                = (
                                                   (0x21U 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [0x21U]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__41__Vfuncout)) 
                                                       << 8U) 
                                                      | ([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__Vfuncout 
                                            = ((0x22U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x22U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__42__Vfuncout)))));
                } else if ((((0x45U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)) 
                             | (0x43U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type))) 
                            | (0x58U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__eff_type)))) {
                    vlSelf->shares = ((([&]() {
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_val 
                                        = (0xffU & vlSelf->main__DOT__skid_out_packed);
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_idx 
                                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                    __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__Vfuncout 
                                        = ((0x13U == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_idx))
                                            ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__write_val)
                                            : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                           [0x13U]);
                                }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__43__Vfuncout)) 
                                       << 0x18U) | 
                                      ((([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__Vfuncout 
                                            = ((0x14U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x14U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__44__Vfuncout)) 
                                        << 0x10U) | 
                                       ((([&]() {
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_val 
                                                = (0xffU 
                                                   & vlSelf->main__DOT__skid_out_packed);
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_idx 
                                                = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                            __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__Vfuncout 
                                                = (
                                                   (0x15U 
                                                    == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_idx))
                                                    ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__write_val)
                                                    : 
                                                   vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                                   [0x15U]);
                                        }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__45__Vfuncout)) 
                                         << 8U) | ([&]() {
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_val 
                                            = (0xffU 
                                               & vlSelf->main__DOT__skid_out_packed);
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_idx 
                                            = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                                        __Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__Vfuncout 
                                            = ((0x16U 
                                                == (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_idx))
                                                ? (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__write_val)
                                                : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                                               [0x16U]);
                                    }(), (IData)(__Vfunc_main__DOT__u_itch_dec__DOT__rd_byte__46__Vfuncout)))));
                }
            } else {
                vlSelf->main__DOT__u_itch_dec__DOT__byte_idx 
                    = (0x3fU & ((IData)(1U) + (IData)(vlSelf->main__DOT__u_itch_dec__DOT__cur_idx)));
            }
            if ((0x30U > (IData)(vlSelf->main__DOT__u_itch_dec__DOT__cur_idx))) {
                vlSelf->main__DOT__u_itch_dec__DOT____Vlvbound_h4d10569b__0 
                    = (0xffU & vlSelf->main__DOT__skid_out_packed);
                if ((0x2fU >= (IData)(vlSelf->main__DOT__u_itch_dec__DOT__cur_idx))) {
                    __VdlyVal__main__DOT__u_itch_dec__DOT__buf_mem__v0 
                        = vlSelf->main__DOT__u_itch_dec__DOT____Vlvbound_h4d10569b__0;
                    __VdlyDim0__main__DOT__u_itch_dec__DOT__buf_mem__v0 
                        = vlSelf->main__DOT__u_itch_dec__DOT__cur_idx;
                    __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v0 = 1U;
                }
            }
        }
    } else {
        vlSelf->dec_out_valid = 0U;
        vlSelf->main__DOT__u_itch_dec__DOT__byte_idx = 0U;
        vlSelf->main__DOT__u_itch_dec__DOT__latched_len = 0U;
        vlSelf->msg_type = 0U;
        vlSelf->stock_locate = 0U;
        vlSelf->tracking_num = 0U;
        vlSelf->timestamp = 0ULL;
        vlSelf->order_ref = 0ULL;
        vlSelf->new_order_ref = 0ULL;
        vlSelf->side = 0U;
        vlSelf->shares = 0U;
        vlSelf->price = 0U;
        vlSelf->msg_len_out = 0U;
        vlSelf->len_err = 0U;
        vlSelf->unk_type_err = 0U;
        __VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v1 = 1U;
    }
    if (vlSelf->rst_n) {
        if (((IData)(vlSelf->main__DOT__dedup_out_valid) 
             & (IData)(vlSelf->main__DOT__dedup_out_ready))) {
            vlSelf->main__DOT__dedup_out_valid = 0U;
            vlSelf->main__DOT__dedup_out_gap = 0U;
        }
        if (vlSelf->main__DOT__u_seq_dedup__DOT__fire_in) {
            if (vlSelf->main__DOT__unw_msg_first) {
                if ((1U & (~ (IData)(vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first)))) {
                    vlSelf->main__DOT__dedup_out_valid = 1U;
                    vlSelf->main__DOT__dedup_out_packed 
                        = vlSelf->main__DOT__dedup_in_packed;
                    vlSelf->main__DOT__dedup_out_gap 
                        = vlSelf->main__DOT__u_seq_dedup__DOT__is_gap_first;
                }
                vlSelf->main__DOT__u_seq_dedup__DOT__drop_cur_msg 
                    = vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first;
            } else if ((1U & (~ (IData)(vlSelf->main__DOT__u_seq_dedup__DOT__drop_cur_msg)))) {
                vlSelf->main__DOT__dedup_out_valid = 1U;
                vlSelf->main__DOT__dedup_out_packed 
                    = vlSelf->main__DOT__dedup_in_packed;
                vlSelf->main__DOT__dedup_out_gap = 0U;
            }
        }
        if (vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_in) {
            if ((1U & ((~ (IData)(vlSelf->main__DOT__skid_out_valid)) 
                       | (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out)))) {
                vlSelf->main__DOT__skid_out_valid = 1U;
                vlSelf->main__DOT__skid_out_packed 
                    = vlSelf->main__DOT__skid_in_packed;
            } else {
                __Vdly__main__DOT__u_skid_pre_fork__DOT__skid_data 
                    = vlSelf->main__DOT__skid_in_packed;
            }
        } else if (vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out) {
            if (vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_valid) {
                vlSelf->main__DOT__skid_out_valid = 1U;
                vlSelf->main__DOT__skid_out_packed 
                    = vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_data;
            } else {
                vlSelf->main__DOT__skid_out_valid = 0U;
            }
        }
        if (((IData)(vlSelf->main__DOT__unw_out_valid) 
             & (IData)(vlSelf->main__DOT__unw_out_ready))) {
            vlSelf->main__DOT__unw_out_valid = 0U;
            vlSelf->main__DOT__unw_msg_first = 0U;
            vlSelf->main__DOT__unw_msg_last = 0U;
        }
        if (((IData)(vlSelf->main__DOT__arb_out_valid) 
             & (IData)(vlSelf->main__DOT__arb_out_ready))) {
            if ((4U & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__state))) {
                __Vdly__main__DOT__u_mold_unwrap__DOT__state = 0U;
            } else if ((2U & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__state))) {
                if ((1U & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__state))) {
                    vlSelf->main__DOT__unw_out_valid = 1U;
                    vlSelf->main__DOT__unw_out_byte 
                        = (0xffU & vlSelf->main__DOT__arb_out_data[0U]);
                    vlSelf->main__DOT__unw_msg_first 
                        = ((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__byte_rem) 
                           == (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__cur_len));
                    vlSelf->main__DOT__unw_msg_len 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__cur_len;
                    vlSelf->main__DOT__unw_msg_seq 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__cur_msg_seq;
                    vlSelf->main__DOT__unw_seq_gap 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap;
                    if ((1U == (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__byte_rem))) {
                        vlSelf->main__DOT__unw_msg_last = 1U;
                        __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx 
                            = (0xffffU & ((IData)(1U) 
                                          + (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx)));
                        __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem = 0U;
                        __Vdly__main__DOT__u_mold_unwrap__DOT__state 
                            = (((0xffffU & ((IData)(1U) 
                                            + (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx))) 
                                >= (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt))
                                ? 0U : 1U);
                    } else {
                        vlSelf->main__DOT__unw_msg_last = 0U;
                        __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem 
                            = (0xffffU & ((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__byte_rem) 
                                          - (IData)(1U)));
                    }
                } else {
                    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_len 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len;
                    __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len;
                    vlSelf->main__DOT__unw_msg_len 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len;
                    vlSelf->main__DOT__unw_msg_seq 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__cur_msg_seq;
                    vlSelf->main__DOT__unw_seq_gap 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap;
                    if ((0U == (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len))) {
                        __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx 
                            = (0xffffU & ((IData)(1U) 
                                          + (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx)));
                        __Vdly__main__DOT__u_mold_unwrap__DOT__state 
                            = (((0xffffU & ((IData)(1U) 
                                            + (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx))) 
                                >= (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt))
                                ? 0U : 1U);
                    } else {
                        __Vdly__main__DOT__u_mold_unwrap__DOT__state = 3U;
                    }
                }
            } else if ((1U & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__state))) {
                vlSelf->main__DOT__u_mold_unwrap__DOT__len_hi_reg 
                    = (0xffU & vlSelf->main__DOT__arb_out_data[0U]);
                __Vdly__main__DOT__u_mold_unwrap__DOT__state = 2U;
            } else {
                if (((0xaU <= (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt)) 
                     & (0x11U >= (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt)))) {
                    __Vdly__main__DOT__u_mold_unwrap__DOT__cur_seq 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__next_seq_candidate;
                }
                if ((0x12U == (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt))) {
                    vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt 
                        = ((0xffU & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt)) 
                           | (0xff00U & (vlSelf->main__DOT__arb_out_data[0U] 
                                         << 8U)));
                }
                if ((0x13U == (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt))) {
                    vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt 
                        = vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt;
                    __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx = 0U;
                    __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt = 0U;
                    if (vlSelf->main__DOT__u_mold_unwrap__DOT__has_seq) {
                        if ((0U != (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt))) {
                            if ((vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
                                 > vlSelf->main__DOT__u_mold_unwrap__DOT__exp_seq)) {
                                vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap = 1U;
                                __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq 
                                    = (vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
                                       + (QData)((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt)));
                            } else {
                                if ((vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
                                     == vlSelf->main__DOT__u_mold_unwrap__DOT__exp_seq)) {
                                    __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq 
                                        = (vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
                                           + (QData)((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt)));
                                }
                                vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap = 0U;
                            }
                        } else {
                            vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap = 0U;
                        }
                    } else {
                        vlSelf->main__DOT__u_mold_unwrap__DOT__has_seq = 1U;
                        vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap = 0U;
                        __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq 
                            = ((0U != (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt))
                                ? (vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
                                   + (QData)((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt)))
                                : vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq);
                    }
                    __Vdly__main__DOT__u_mold_unwrap__DOT__state 
                        = ((0U == (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt))
                            ? 0U : 1U);
                } else {
                    __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt 
                        = (0x1fU & ((IData)(1U) + (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt)));
                }
            }
        }
        if (vlSelf->main__DOT__u_ab_arb__DOT__take_a) {
            if (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out) 
                 & (IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push))) {
                vlSelf->main__DOT__arb_out_data[0U] 
                    = vlSelf->main__DOT__u_fifo_a__DOT__mem
                    [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][0U];
                vlSelf->main__DOT__arb_out_data[1U] 
                    = vlSelf->main__DOT__u_fifo_a__DOT__mem
                    [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][1U];
                vlSelf->main__DOT__arb_out_data[2U] 
                    = vlSelf->main__DOT__u_fifo_a__DOT__mem
                    [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][2U];
            }
        } else if (vlSelf->main__DOT__u_ab_arb__DOT__take_b) {
            if (((IData)(vlSelf->main__DOT__u_ab_arb__DOT__pass_out) 
                 & (IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push))) {
                vlSelf->main__DOT__arb_out_data[0U] 
                    = vlSelf->main__DOT__u_fifo_b__DOT__mem
                    [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][0U];
                vlSelf->main__DOT__arb_out_data[1U] 
                    = vlSelf->main__DOT__u_fifo_b__DOT__mem
                    [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][1U];
                vlSelf->main__DOT__arb_out_data[2U] 
                    = vlSelf->main__DOT__u_fifo_b__DOT__mem
                    [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr))][2U];
            }
        }
    } else {
        vlSelf->main__DOT__dedup_out_valid = 0U;
        vlSelf->main__DOT__dedup_out_packed = 0U;
        vlSelf->main__DOT__dedup_out_gap = 0U;
        vlSelf->main__DOT__skid_out_valid = 0U;
        vlSelf->main__DOT__skid_out_packed = 0U;
        __Vdly__main__DOT__u_skid_pre_fork__DOT__skid_data = 0U;
        vlSelf->main__DOT__u_seq_dedup__DOT__drop_cur_msg = 0U;
        vlSelf->main__DOT__unw_out_valid = 0U;
        __Vdly__main__DOT__u_mold_unwrap__DOT__state = 0U;
        __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt = 0U;
        __Vdly__main__DOT__u_mold_unwrap__DOT__cur_seq = 0ULL;
        __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq = 0ULL;
        vlSelf->main__DOT__u_mold_unwrap__DOT__has_seq = 0U;
        vlSelf->main__DOT__u_mold_unwrap__DOT__cur_gap = 0U;
        vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt = 0U;
        __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx = 0U;
        vlSelf->main__DOT__u_mold_unwrap__DOT__cur_len = 0U;
        __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem = 0U;
        vlSelf->main__DOT__u_mold_unwrap__DOT__len_hi_reg = 0U;
        vlSelf->main__DOT__unw_out_byte = 0U;
        vlSelf->main__DOT__unw_msg_first = 0U;
        vlSelf->main__DOT__unw_msg_last = 0U;
        vlSelf->main__DOT__unw_msg_len = 0U;
        vlSelf->main__DOT__unw_msg_seq = 0ULL;
        vlSelf->main__DOT__unw_seq_gap = 0U;
        vlSelf->main__DOT__arb_out_data[0U] = 0U;
        vlSelf->main__DOT__arb_out_data[1U] = 0U;
        vlSelf->main__DOT__arb_out_data[2U] = 0U;
    }
    vlSelf->main__DOT__u_stats__DOT__cur_latency = 
        ((IData)(vlSelf->mon_cycle_cnt) - vlSelf->main__DOT__u_stats__DOT__entry_cycle);
    vlSelf->main__DOT__u_lane_framer__DOT__can_push_out 
        = (1U & ((~ (IData)(vlSelf->frame_out_valid)) 
                 | (IData)(vlSelf->frame_out_ready)));
    vlSelf->main__DOT__u_lane_framer__DOT__beat_full 
        = (8U == vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt);
    if (__VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v0) {
        vlSelf->main__DOT__u_itch_dec__DOT__buf_mem[__VdlyDim0__main__DOT__u_itch_dec__DOT__buf_mem__v0] 
            = __VdlyVal__main__DOT__u_itch_dec__DOT__buf_mem__v0;
    }
    if (__VdlySet__main__DOT__u_itch_dec__DOT__buf_mem__v1) {
        IData/*31:0*/ __Vilp1;
        __Vilp1 = 0U;
        while ((__Vilp1 <= 0x2fU)) {
            vlSelf->main__DOT__u_itch_dec__DOT__buf_mem[__Vilp1] = 0U;
            __Vilp1 = ((IData)(1U) + __Vilp1);
        }
    }
    vlSelf->main__DOT__framer_in_ready = ((~ (IData)(vlSelf->main__DOT__u_lane_framer__DOT__hold_flush)) 
                                          & ((8U != vlSelf->main__DOT__u_lane_framer__DOT__lane_cnt) 
                                             | (IData)(vlSelf->main__DOT__u_lane_framer__DOT__can_push_out)));
    vlSelf->main__DOT__dec_fire = ((IData)(vlSelf->dec_out_ready) 
                                   & (IData)(vlSelf->dec_out_valid));
    vlSelf->main__DOT__dec_in_ready = (1U & ((~ (IData)(vlSelf->dec_out_valid)) 
                                             | (IData)(vlSelf->dec_out_ready)));
    vlSelf->main__DOT__dedup_out_ready = ((1U & (~ (IData)(vlSelf->rst_n))) 
                                          || (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb));
    vlSelf->main__DOT__skid_in_packed = (((IData)(vlSelf->main__DOT__dedup_out_gap) 
                                          << 0x1aU) 
                                         | vlSelf->main__DOT__dedup_out_packed);
    vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_data 
        = __Vdly__main__DOT__u_skid_pre_fork__DOT__skid_data;
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out 
        = (((IData)(vlSelf->main__DOT__dec_in_ready) 
            & (IData)(vlSelf->main__DOT__framer_in_ready)) 
           & (IData)(vlSelf->main__DOT__skid_out_valid));
    vlSelf->main__DOT__u_lane_framer__DOT__fire_in 
        = (((IData)(vlSelf->main__DOT__dec_in_ready) 
            & (IData)(vlSelf->main__DOT__skid_out_valid)) 
           & (IData)(vlSelf->main__DOT__framer_in_ready));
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
    vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_valid 
        = ((IData)(vlSelf->rst_n) && (1U & (~ (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb))));
    vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_in 
        = ((IData)(vlSelf->main__DOT__dedup_out_ready) 
           & (IData)(vlSelf->main__DOT__dedup_out_valid));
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
    vlSelf->main__DOT__u_itch_dec__DOT__eff_type = 
        (0xffU & ((0U == (IData)(vlSelf->main__DOT__u_itch_dec__DOT__cur_idx))
                   ? vlSelf->main__DOT__skid_out_packed
                   : vlSelf->main__DOT__u_itch_dec__DOT__buf_mem
                  [0U]));
    vlSelf->main__DOT__u_mold_unwrap__DOT__byte_rem 
        = __Vdly__main__DOT__u_mold_unwrap__DOT__byte_rem;
    vlSelf->main__DOT__u_mold_unwrap__DOT__hdr_cnt 
        = __Vdly__main__DOT__u_mold_unwrap__DOT__hdr_cnt;
    vlSelf->main__DOT__u_mold_unwrap__DOT__exp_seq 
        = __Vdly__main__DOT__u_mold_unwrap__DOT__exp_seq;
    vlSelf->main__DOT__u_mold_unwrap__DOT__msg_idx 
        = __Vdly__main__DOT__u_mold_unwrap__DOT__msg_idx;
    vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
        = __Vdly__main__DOT__u_mold_unwrap__DOT__cur_seq;
    vlSelf->main__DOT__arb_out_valid = __Vdly__main__DOT__arb_out_valid;
    vlSelf->main__DOT__u_mold_unwrap__DOT__state = __Vdly__main__DOT__u_mold_unwrap__DOT__state;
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
    vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb 
        = (1U & (~ (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__skid_valid)));
    if (vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_in) {
        vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb 
            = (1U & ((~ (IData)(vlSelf->main__DOT__skid_out_valid)) 
                     | (IData)(vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out)));
    } else if (vlSelf->main__DOT__u_skid_pre_fork__DOT__fire_out) {
        vlSelf->main__DOT__u_skid_pre_fork__DOT__in_ready_comb = 1U;
    }
    vlSelf->seq_gap_out = ((IData)(vlSelf->main__DOT__dedup_out_gap) 
                           | (IData)(vlSelf->main__DOT__unw_seq_gap));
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
    main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0 
        = ((IData)(vlSelf->main__DOT__dedup_has_seq) 
           & (IData)(vlSelf->main__DOT__unw_msg_first));
    vlSelf->main__DOT__u_seq_dedup__DOT__is_gap_first 
        = ((IData)(main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0) 
           & (vlSelf->main__DOT__unw_msg_seq > vlSelf->main__DOT__dedup_exp_seq));
    vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first 
        = ((IData)(main__DOT__u_seq_dedup__DOT____VdfgRegularize_hc406e2a3_0_0) 
           & (vlSelf->main__DOT__unw_msg_seq < vlSelf->main__DOT__dedup_exp_seq));
    if (__VdlySet__main__DOT__u_fifo_b__DOT__mem__v0) {
        vlSelf->main__DOT__u_fifo_b__DOT__mem[__VdlyDim0__main__DOT__u_fifo_b__DOT__mem__v0][0U] 
            = __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0[0U];
        vlSelf->main__DOT__u_fifo_b__DOT__mem[__VdlyDim0__main__DOT__u_fifo_b__DOT__mem__v0][1U] 
            = __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0[1U];
        vlSelf->main__DOT__u_fifo_b__DOT__mem[__VdlyDim0__main__DOT__u_fifo_b__DOT__mem__v0][2U] 
            = __VdlyVal__main__DOT__u_fifo_b__DOT__mem__v0[2U];
    }
    if (__VdlySet__main__DOT__u_fifo_b__DOT__mem__v1) {
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[1U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[1U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[1U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[2U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[2U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[2U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[3U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[3U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[3U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[4U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[4U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[4U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[5U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[5U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[5U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[6U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[6U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[6U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[7U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[7U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[7U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[8U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[8U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[8U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[9U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[9U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[9U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xaU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xaU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xaU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xbU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xbU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xbU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xcU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xcU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xcU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xdU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xdU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xdU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xeU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xeU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xeU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xfU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xfU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0xfU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x10U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x10U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x10U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x11U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x11U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x11U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x12U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x12U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x12U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x13U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x13U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x13U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x14U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x14U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x14U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x15U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x15U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x15U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x16U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x16U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x16U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x17U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x17U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x17U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x18U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x18U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x18U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x19U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x19U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x19U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1aU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1aU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1aU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1bU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1bU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1bU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1cU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1cU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1cU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1dU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1dU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1dU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1eU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1eU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1eU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1fU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1fU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x1fU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x20U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x20U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x20U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x21U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x21U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x21U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x22U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x22U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x22U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x23U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x23U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x23U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x24U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x24U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x24U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x25U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x25U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x25U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x26U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x26U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x26U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x27U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x27U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x27U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x28U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x28U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x28U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x29U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x29U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x29U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2aU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2aU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2aU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2bU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2bU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2bU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2cU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2cU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2cU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2dU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2dU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2dU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2eU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2eU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2eU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2fU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2fU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x2fU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x30U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x30U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x30U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x31U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x31U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x31U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x32U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x32U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x32U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x33U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x33U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x33U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x34U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x34U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x34U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x35U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x35U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x35U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x36U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x36U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x36U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x37U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x37U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x37U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x38U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x38U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x38U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x39U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x39U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x39U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3aU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3aU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3aU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3bU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3bU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3bU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3cU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3cU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3cU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3dU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3dU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3dU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3eU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3eU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3eU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3fU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3fU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_b__DOT__mem[0x3fU][2U] = 0U;
    }
    if (__VdlySet__main__DOT__u_fifo_a__DOT__mem__v0) {
        vlSelf->main__DOT__u_fifo_a__DOT__mem[__VdlyDim0__main__DOT__u_fifo_a__DOT__mem__v0][0U] 
            = __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0[0U];
        vlSelf->main__DOT__u_fifo_a__DOT__mem[__VdlyDim0__main__DOT__u_fifo_a__DOT__mem__v0][1U] 
            = __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0[1U];
        vlSelf->main__DOT__u_fifo_a__DOT__mem[__VdlyDim0__main__DOT__u_fifo_a__DOT__mem__v0][2U] 
            = __VdlyVal__main__DOT__u_fifo_a__DOT__mem__v0[2U];
    }
    if (__VdlySet__main__DOT__u_fifo_a__DOT__mem__v1) {
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[1U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[1U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[1U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[2U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[2U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[2U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[3U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[3U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[3U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[4U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[4U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[4U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[5U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[5U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[5U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[6U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[6U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[6U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[7U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[7U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[7U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[8U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[8U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[8U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[9U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[9U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[9U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xaU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xaU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xaU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xbU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xbU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xbU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xcU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xcU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xcU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xdU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xdU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xdU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xeU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xeU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xeU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xfU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xfU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0xfU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x10U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x10U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x10U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x11U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x11U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x11U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x12U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x12U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x12U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x13U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x13U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x13U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x14U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x14U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x14U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x15U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x15U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x15U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x16U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x16U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x16U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x17U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x17U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x17U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x18U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x18U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x18U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x19U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x19U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x19U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1aU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1aU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1aU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1bU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1bU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1bU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1cU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1cU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1cU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1dU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1dU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1dU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1eU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1eU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1eU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1fU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1fU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x1fU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x20U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x20U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x20U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x21U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x21U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x21U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x22U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x22U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x22U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x23U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x23U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x23U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x24U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x24U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x24U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x25U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x25U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x25U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x26U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x26U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x26U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x27U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x27U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x27U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x28U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x28U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x28U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x29U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x29U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x29U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2aU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2aU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2aU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2bU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2bU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2bU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2cU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2cU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2cU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2dU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2dU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2dU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2eU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2eU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2eU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2fU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2fU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x2fU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x30U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x30U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x30U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x31U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x31U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x31U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x32U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x32U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x32U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x33U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x33U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x33U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x34U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x34U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x34U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x35U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x35U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x35U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x36U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x36U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x36U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x37U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x37U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x37U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x38U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x38U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x38U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x39U][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x39U][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x39U][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3aU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3aU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3aU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3bU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3bU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3bU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3cU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3cU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3cU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3dU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3dU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3dU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3eU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3eU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3eU][2U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3fU][0U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3fU][1U] = 0U;
        vlSelf->main__DOT__u_fifo_a__DOT__mem[0x3fU][2U] = 0U;
    }
    vlSelf->main__DOT__u_fifo_b__DOT__rd_ptr = __Vdly__main__DOT__u_fifo_b__DOT__rd_ptr;
    vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr = __Vdly__main__DOT__u_fifo_a__DOT__rd_ptr;
    vlSelf->main__DOT__unw_out_ready = (1U & ((IData)(vlSelf->main__DOT__u_seq_dedup__DOT__is_dup_first) 
                                              | (((~ (IData)(vlSelf->main__DOT__unw_msg_first)) 
                                                  & (IData)(vlSelf->main__DOT__u_seq_dedup__DOT__drop_cur_msg)) 
                                                 | ((~ (IData)(vlSelf->main__DOT__dedup_out_valid)) 
                                                    | (IData)(vlSelf->main__DOT__dedup_out_ready)))));
    vlSelf->main__DOT__u_mold_unwrap__DOT__next_seq_candidate 
        = ((vlSelf->main__DOT__u_mold_unwrap__DOT__cur_seq 
            << 8U) | (QData)((IData)((0xffU & vlSelf->main__DOT__arb_out_data[0U]))));
    vlSelf->main__DOT__u_mold_unwrap__DOT__full_msg_cnt 
        = ((0xff00U & (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__msg_cnt)) 
           | (0xffU & vlSelf->main__DOT__arb_out_data[0U]));
    vlSelf->main__DOT__u_mold_unwrap__DOT__decoded_len 
        = (((IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__len_hi_reg) 
            << 8U) | (0xffU & vlSelf->main__DOT__arb_out_data[0U]));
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
    vlSelf->main__DOT__u_ab_arb__DOT__a_pkt_start = 
        (1U & (vlSelf->main__DOT__u_fifo_a__DOT__mem
               [(0x3fU & (IData)(vlSelf->main__DOT__u_fifo_a__DOT__rd_ptr))][2U] 
               >> 0x18U));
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
    vlSelf->main__DOT__u_seq_dedup__DOT__fire_in = 
        ((IData)(vlSelf->main__DOT__unw_out_valid) 
         & (IData)(vlSelf->main__DOT__unw_out_ready));
    vlSelf->main__DOT__arb_out_ready = (1U & ((3U != (IData)(vlSelf->main__DOT__u_mold_unwrap__DOT__state)) 
                                              | ((~ (IData)(vlSelf->main__DOT__unw_out_valid)) 
                                                 | (IData)(vlSelf->main__DOT__unw_out_ready))));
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
    vlSelf->main__DOT__u_ab_arb__DOT__can_push = (1U 
                                                  & ((~ (IData)(vlSelf->main__DOT__arb_out_valid)) 
                                                     | (IData)(vlSelf->main__DOT__arb_out_ready)));
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1 
        = (1U & ((~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_a)) 
                 & (~ (IData)(vlSelf->main__DOT__u_ab_arb__DOT__hold_b))));
    main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2 
        = (1U & (~ (((0U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                     & (IData)(main__DOT__u_ab_arb__DOT__a_is_exp)) 
                    | ((0U != (IData)(vlSelf->main__DOT__u_fifo_b__DOT__count)) 
                       & (IData)(main__DOT__u_ab_arb__DOT__b_is_exp)))));
    main__DOT__u_ab_arb__DOT__a_can_step = ((IData)(vlSelf->main__DOT__u_ab_arb__DOT__drop_cur_pkt) 
                                            | (IData)(vlSelf->main__DOT__u_ab_arb__DOT__can_push));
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
    main__DOT__u_ab_arb__DOT__start_a = ((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_1) 
                                         & ((0U != (IData)(vlSelf->main__DOT__u_fifo_a__DOT__count)) 
                                            & ((IData)(main__DOT__u_ab_arb__DOT__a_is_exp) 
                                               | (((IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_2) 
                                                   & (IData)(main__DOT__u_ab_arb__DOT__a_is_behind)) 
                                                  | (IData)(main__DOT__u_ab_arb__DOT____VdfgRegularize_ha7e8e503_0_3)))));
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

void Vmain___024root___eval_triggers__act(Vmain___024root* vlSelf);

bool Vmain___024root___eval_phase__act(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vmain___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vmain___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vmain___024root___eval_phase__nba(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vmain___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__ico(Vmain___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__nba(Vmain___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vmain___024root___dump_triggers__act(Vmain___024root* vlSelf);
#endif  // VL_DEBUG

void Vmain___024root___eval(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vmain___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("rtl/main.v", 1, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vmain___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vmain___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("rtl/main.v", 1, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vmain___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("rtl/main.v", 1, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vmain___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vmain___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vmain___024root___eval_debug_assertions(Vmain___024root* vlSelf) {
    (void)vlSelf;  // Prevent unused variable warning
    Vmain__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmain___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst_n & 0xfeU))) {
        Verilated::overWidthError("rst_n");}
    if (VL_UNLIKELY((vlSelf->a_in_valid & 0xfeU))) {
        Verilated::overWidthError("a_in_valid");}
    if (VL_UNLIKELY((vlSelf->a_in_pkt_start & 0xfeU))) {
        Verilated::overWidthError("a_in_pkt_start");}
    if (VL_UNLIKELY((vlSelf->b_in_valid & 0xfeU))) {
        Verilated::overWidthError("b_in_valid");}
    if (VL_UNLIKELY((vlSelf->b_in_pkt_start & 0xfeU))) {
        Verilated::overWidthError("b_in_pkt_start");}
    if (VL_UNLIKELY((vlSelf->frame_out_ready & 0xfeU))) {
        Verilated::overWidthError("frame_out_ready");}
    if (VL_UNLIKELY((vlSelf->dec_out_ready & 0xfeU))) {
        Verilated::overWidthError("dec_out_ready");}
}
#endif  // VL_DEBUG
