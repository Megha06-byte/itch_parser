// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VMAIN_H_
#define VERILATED_VMAIN_H_  // guard

#include "verilated.h"

class Vmain__Syms;
class Vmain___024root;

// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) Vmain VL_NOT_FINAL : public VerilatedModel {
  private:
    // Symbol table holding complete model state (owned by this class)
    Vmain__Syms* const vlSymsp;

  public:

    // CONSTEXPR CAPABILITIES
    // Verilated with --trace?
    static constexpr bool traceCapable = false;

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(&clk,0,0);
    VL_IN8(&rst_n,0,0);
    VL_IN8(&a_in_valid,0,0);
    VL_OUT8(&a_in_ready,0,0);
    VL_IN8(&a_in_byte,7,0);
    VL_IN8(&a_in_pkt_start,0,0);
    VL_IN8(&b_in_valid,0,0);
    VL_OUT8(&b_in_ready,0,0);
    VL_IN8(&b_in_byte,7,0);
    VL_IN8(&b_in_pkt_start,0,0);
    VL_OUT8(&frame_out_valid,0,0);
    VL_IN8(&frame_out_ready,0,0);
    VL_OUT8(&frame_out_keep,7,0);
    VL_OUT8(&frame_out_last,0,0);
    VL_OUT8(&dec_out_valid,0,0);
    VL_IN8(&dec_out_ready,0,0);
    VL_OUT8(&msg_type,7,0);
    VL_OUT8(&side,7,0);
    VL_OUT8(&len_err,0,0);
    VL_OUT8(&unk_type_err,0,0);
    VL_OUT8(&seq_gap_out,0,0);
    VL_IN16(&a_in_msg_cnt,15,0);
    VL_IN16(&b_in_msg_cnt,15,0);
    VL_OUT16(&stock_locate,15,0);
    VL_OUT16(&tracking_num,15,0);
    VL_OUT16(&msg_len_out,15,0);
    VL_OUT(&shares,31,0);
    VL_OUT(&price,31,0);
    VL_OUT(&mon_last_lat_cycles,31,0);
    VL_OUT(&mon_max_lat_cycles,31,0);
    VL_IN64(&a_in_seq,63,0);
    VL_IN64(&b_in_seq,63,0);
    VL_OUT64(&frame_out_data,63,0);
    VL_OUT64(&timestamp,47,0);
    VL_OUT64(&order_ref,63,0);
    VL_OUT64(&new_order_ref,63,0);
    VL_OUT64(&mon_cycle_cnt,63,0);
    VL_OUT64(&mon_stall_cnt,63,0);
    VL_OUT64(&mon_msg_cnt,63,0);
    VL_OUT64(&mon_gap_cnt,63,0);
    VL_OUT64(&mon_err_cnt,63,0);

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    Vmain___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit Vmain(VerilatedContext* contextp, const char* name = "TOP");
    explicit Vmain(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~Vmain();
  private:
    VL_UNCOPYABLE(Vmain);  ///< Copying not allowed

  public:
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    /// Are there scheduled events to handle?
    bool eventsPending();
    /// Returns time at next time slot. Aborts if !eventsPending()
    uint64_t nextTimeSlot();
    /// Trace signals in the model; called by application code
    void trace(VerilatedTraceBaseC* tfp, int levels, int options = 0) { contextp()->trace(tfp, levels, options); }
    /// Retrieve name of this model instance (as passed to constructor).
    const char* name() const;

    // Abstract methods from VerilatedModel
    const char* hierName() const override final;
    const char* modelName() const override final;
    unsigned threads() const override final;
    /// Prepare for cloning the model at the process level (e.g. fork in Linux)
    /// Release necessary resources. Called before cloning.
    void prepareClone() const;
    /// Re-init after cloning the model at the process level (e.g. fork in Linux)
    /// Re-allocate necessary resources. Called after cloning.
    void atClone() const;
  private:
    // Internal functions - trace registration
    void traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options);
};

#endif  // guard
