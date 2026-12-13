// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vmain__pch.h"

//============================================================
// Constructors

Vmain::Vmain(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vmain__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , rst_n{vlSymsp->TOP.rst_n}
    , a_in_valid{vlSymsp->TOP.a_in_valid}
    , a_in_ready{vlSymsp->TOP.a_in_ready}
    , a_in_byte{vlSymsp->TOP.a_in_byte}
    , a_in_pkt_start{vlSymsp->TOP.a_in_pkt_start}
    , b_in_valid{vlSymsp->TOP.b_in_valid}
    , b_in_ready{vlSymsp->TOP.b_in_ready}
    , b_in_byte{vlSymsp->TOP.b_in_byte}
    , b_in_pkt_start{vlSymsp->TOP.b_in_pkt_start}
    , frame_out_valid{vlSymsp->TOP.frame_out_valid}
    , frame_out_ready{vlSymsp->TOP.frame_out_ready}
    , frame_out_keep{vlSymsp->TOP.frame_out_keep}
    , frame_out_last{vlSymsp->TOP.frame_out_last}
    , dec_out_valid{vlSymsp->TOP.dec_out_valid}
    , dec_out_ready{vlSymsp->TOP.dec_out_ready}
    , msg_type{vlSymsp->TOP.msg_type}
    , side{vlSymsp->TOP.side}
    , len_err{vlSymsp->TOP.len_err}
    , unk_type_err{vlSymsp->TOP.unk_type_err}
    , seq_gap_out{vlSymsp->TOP.seq_gap_out}
    , a_in_msg_cnt{vlSymsp->TOP.a_in_msg_cnt}
    , b_in_msg_cnt{vlSymsp->TOP.b_in_msg_cnt}
    , stock_locate{vlSymsp->TOP.stock_locate}
    , tracking_num{vlSymsp->TOP.tracking_num}
    , msg_len_out{vlSymsp->TOP.msg_len_out}
    , shares{vlSymsp->TOP.shares}
    , price{vlSymsp->TOP.price}
    , mon_last_lat_cycles{vlSymsp->TOP.mon_last_lat_cycles}
    , mon_max_lat_cycles{vlSymsp->TOP.mon_max_lat_cycles}
    , a_in_seq{vlSymsp->TOP.a_in_seq}
    , b_in_seq{vlSymsp->TOP.b_in_seq}
    , frame_out_data{vlSymsp->TOP.frame_out_data}
    , timestamp{vlSymsp->TOP.timestamp}
    , order_ref{vlSymsp->TOP.order_ref}
    , new_order_ref{vlSymsp->TOP.new_order_ref}
    , mon_cycle_cnt{vlSymsp->TOP.mon_cycle_cnt}
    , mon_stall_cnt{vlSymsp->TOP.mon_stall_cnt}
    , mon_msg_cnt{vlSymsp->TOP.mon_msg_cnt}
    , mon_gap_cnt{vlSymsp->TOP.mon_gap_cnt}
    , mon_err_cnt{vlSymsp->TOP.mon_err_cnt}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vmain::Vmain(const char* _vcname__)
    : Vmain(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vmain::~Vmain() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vmain___024root___eval_debug_assertions(Vmain___024root* vlSelf);
#endif  // VL_DEBUG
void Vmain___024root___eval_static(Vmain___024root* vlSelf);
void Vmain___024root___eval_initial(Vmain___024root* vlSelf);
void Vmain___024root___eval_settle(Vmain___024root* vlSelf);
void Vmain___024root___eval(Vmain___024root* vlSelf);

void Vmain::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vmain::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vmain___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vmain___024root___eval_static(&(vlSymsp->TOP));
        Vmain___024root___eval_initial(&(vlSymsp->TOP));
        Vmain___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vmain___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vmain::eventsPending() { return false; }

uint64_t Vmain::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vmain::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vmain___024root___eval_final(Vmain___024root* vlSelf);

VL_ATTR_COLD void Vmain::final() {
    Vmain___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vmain::hierName() const { return vlSymsp->name(); }
const char* Vmain::modelName() const { return "Vmain"; }
unsigned Vmain::threads() const { return 1; }
void Vmain::prepareClone() const { contextp()->prepareClone(); }
void Vmain::atClone() const {
    contextp()->threadPoolpOnClone();
}
