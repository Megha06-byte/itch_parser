`timescale 1ns/1ps
// =============================================================================
// main.sv - Top level (AXI4-Stream width = DATA_W)
//
//   Feed A (AXIS) --> itch_parser_axis (A) --\
//                                             msg_dedup --> order_book --> BBO
//   Feed B (AXIS) --> itch_parser_axis (B) --/   (A/B per      (+ merged     + decision
//                                                 message)      strategy)
//
// Both feeds are decoded in parallel straight off the wire (no packet
// store-and-forward); duplicates are dropped per message by sequence number.
// The strategy decision is produced in the order book's last stage, on the
// same edge as the best bid/ask.
// =============================================================================
module main #(
    parameter int DATA_W      = 64,     // AXI4-Stream width: 8, 64 or 128
    parameter int GAP_TIMEOUT = 256,
    parameter int BOOK_SLOTS  = 64
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic [15:0] cfg_stock_locate,   // symbol the book tracks

    // Feed A
    input  logic [DATA_W-1:0]   s_axis_a_tdata,
    input  logic [DATA_W/8-1:0] s_axis_a_tkeep,
    input  logic        s_axis_a_tvalid,
    output logic        s_axis_a_tready,
    input  logic        s_axis_a_tlast,

    // Feed B
    input  logic [DATA_W-1:0]   s_axis_b_tdata,
    input  logic [DATA_W/8-1:0] s_axis_b_tkeep,
    input  logic        s_axis_b_tvalid,
    output logic        s_axis_b_tready,
    input  logic        s_axis_b_tlast,

    // Arbitrated decoded ITCH messages (into the order book)
    output logic        out_msg_valid,
    output logic [7:0]  out_msg_type,
    output logic [15:0] out_stock_locate,
    output logic [47:0] out_timestamp,
    output logic [63:0] out_order_ref_num,
    output logic [63:0] out_new_order_ref_num,
    output logic        out_buy_sell,
    output logic [31:0] out_shares,
    output logic [31:0] out_price,
    output logic [63:0] out_stock_ticker,
    output logic [63:0] out_match_num,
    output logic [63:0] out_seq_num,

    // Status
    output logic [63:0] current_seq_num,
    output logic [63:0] expected_seq_num,
    output logic [31:0] gap_count,
    output logic [31:0] dup_drop_count,
    output logic [31:0] msg_count,
    output logic [31:0] parse_err_count,

    // Top of book (after every message)
    output logic        bbo_valid,
    output logic [63:0] bbo_seq_num,
    output logic        bid_present,
    output logic [31:0] best_bid_px,
    output logic [39:0] best_bid_qty,
    output logic        ask_present,
    output logic [31:0] best_ask_px,
    output logic [39:0] best_ask_qty,
    output logic [15:0] live_orders,        // aligned with bbo_valid
    output logic [31:0] book_miss_count,
    output logic [31:0] book_overflow_count,

    // Strategy decision (same edge as bbo_valid)
    output logic        dec_valid,
    output logic [1:0]  dec_action,         // 0 HOLD 1 BUY 2 SELL 3 QUOTE
    output logic [31:0] dec_bid_px,
    output logic [31:0] dec_ask_px,
    output logic [31:0] dec_qty,
    output logic [63:0] dec_seq_num,
    output logic        book_alert
);

    // ---------------- per-feed parsers ----------------
    logic        a_ev_v, b_ev_v, a_mv, b_mv, a_buy, b_buy;
    logic [1:0]  a_ev_n, b_ev_n;
    logic [63:0] a_ev_seq, b_ev_seq, a_seq, b_seq;
    logic [7:0]  a_type, b_type;
    logic [15:0] a_loc, b_loc;
    logic [47:0] a_ts, b_ts;
    logic [63:0] a_ref, b_ref, a_nref, b_nref, a_stk, b_stk, a_mat, b_mat;
    logic [31:0] a_sh, b_sh, a_px, b_px;
    logic [31:0] a_err, b_err;

    itch_parser_axis #(.DATA_W(DATA_W)) u_parser_a (
        .clk, .rst_n,
        .s_axis_tdata (s_axis_a_tdata), .s_axis_tkeep (s_axis_a_tkeep),
        .s_axis_tvalid(s_axis_a_tvalid), .s_axis_tready(s_axis_a_tready),
        .s_axis_tlast (s_axis_a_tlast),
        .out_msg_valid(a_mv), .out_msg_type(a_type), .out_stock_locate(a_loc),
        .out_timestamp(a_ts), .out_order_ref_num(a_ref), .out_new_order_ref_num(a_nref),
        .out_buy_sell(a_buy), .out_shares(a_sh), .out_price(a_px),
        .out_stock_ticker(a_stk), .out_match_num(a_mat), .out_seq_num(a_seq),
        .out_ev_valid(a_ev_v), .out_ev_seq(a_ev_seq), .out_ev_n(a_ev_n),
        .msg_count(), .parse_err_count(a_err)
    );

    itch_parser_axis #(.DATA_W(DATA_W)) u_parser_b (
        .clk, .rst_n,
        .s_axis_tdata (s_axis_b_tdata), .s_axis_tkeep (s_axis_b_tkeep),
        .s_axis_tvalid(s_axis_b_tvalid), .s_axis_tready(s_axis_b_tready),
        .s_axis_tlast (s_axis_b_tlast),
        .out_msg_valid(b_mv), .out_msg_type(b_type), .out_stock_locate(b_loc),
        .out_timestamp(b_ts), .out_order_ref_num(b_ref), .out_new_order_ref_num(b_nref),
        .out_buy_sell(b_buy), .out_shares(b_sh), .out_price(b_px),
        .out_stock_ticker(b_stk), .out_match_num(b_mat), .out_seq_num(b_seq),
        .out_ev_valid(b_ev_v), .out_ev_seq(b_ev_seq), .out_ev_n(b_ev_n),
        .msg_count(), .parse_err_count(b_err)
    );

    assign parse_err_count = a_err + b_err;

    // ---------------- message-level A/B de-duplication ----------------
    msg_dedup #(.GAP_TIMEOUT(GAP_TIMEOUT)) u_dedup (
        .clk, .rst_n,
        .a_ev_valid(a_ev_v), .a_ev_seq(a_ev_seq), .a_ev_n(a_ev_n), .a_msg_valid(a_mv),
        .a_msg_type(a_type), .a_stock_locate(a_loc), .a_timestamp(a_ts),
        .a_order_ref_num(a_ref), .a_new_order_ref_num(a_nref), .a_buy_sell(a_buy),
        .a_shares(a_sh), .a_price(a_px), .a_stock_ticker(a_stk), .a_match_num(a_mat),
        .b_ev_valid(b_ev_v), .b_ev_seq(b_ev_seq), .b_ev_n(b_ev_n), .b_msg_valid(b_mv),
        .b_msg_type(b_type), .b_stock_locate(b_loc), .b_timestamp(b_ts),
        .b_order_ref_num(b_ref), .b_new_order_ref_num(b_nref), .b_buy_sell(b_buy),
        .b_shares(b_sh), .b_price(b_px), .b_stock_ticker(b_stk), .b_match_num(b_mat),
        .out_msg_valid, .out_msg_type, .out_stock_locate, .out_timestamp,
        .out_order_ref_num, .out_new_order_ref_num, .out_buy_sell, .out_shares,
        .out_price, .out_stock_ticker, .out_match_num, .out_seq_num,
        .current_seq_num, .expected_seq_num, .gap_count, .dup_drop_count, .msg_count
    );

    // ---------------- order book + merged strategy ----------------
    order_book #(.N(BOOK_SLOTS)) u_book (
        .clk, .rst_n, .cfg_stock_locate,
        .in_msg_valid         (out_msg_valid),
        .in_msg_type          (out_msg_type),
        .in_stock_locate      (out_stock_locate),
        .in_order_ref_num     (out_order_ref_num),
        .in_new_order_ref_num (out_new_order_ref_num),
        .in_buy_sell          (out_buy_sell),
        .in_shares            (out_shares),
        .in_price             (out_price),
        .in_seq_num           (out_seq_num),
        .bbo_valid, .bbo_seq_num, .bbo_msg_type (),
        .bid_present, .best_bid_px, .best_bid_qty,
        .ask_present, .best_ask_px, .best_ask_qty,
        .bbo_live_orders (live_orders),
        .dec_valid, .dec_action, .dec_bid_px, .dec_ask_px, .dec_qty, .dec_seq_num,
        .book_alert,
        .live_orders     (),
        .miss_count      (book_miss_count),
        .overflow_count  (book_overflow_count)
    );

endmodule
