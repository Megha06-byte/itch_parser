`timescale 1ns/1ps
// =============================================================================
// hft_strategy.sv
// Simple top-of-book decision logic, one decision per book update (1 cycle).
//
// Rules, evaluated in priority order on the post-update best bid/ask:
//   1. book one-sided, crossed or locked        -> HOLD   (book_alert if X/L)
//   2. bid_qty >= IMB_RATIO * ask_qty            -> BUY    (take best ask)
//      (heavy buying interest: price likely to tick up)
//   3. ask_qty >= IMB_RATIO * bid_qty            -> SELL   (hit best bid)
//   4. spread  >= MIN_SPREAD_TICKS ticks          -> QUOTE  (market-make:
//      bid at best_bid + 1 tick, ask at best_ask - 1 tick, i.e. improve the
//      inside on both sides)
//   5. otherwise                                 -> HOLD
// Take size is capped at MAX_TAKE; quotes use QUOTE_QTY.
// This is a demonstration signal for latency/correctness testing, not a
// profitable trading strategy.
// =============================================================================
module hft_strategy #(
    parameter int TICK             = 100,   // $0.01 in ITCH price units
    parameter int IMB_RATIO        = 3,
    parameter int MIN_SPREAD_TICKS = 2,
    parameter int MAX_TAKE         = 100,
    parameter int QUOTE_QTY        = 100
) (
    input  logic        clk,
    input  logic        rst_n,

    input  logic        bbo_valid,
    input  logic [63:0] bbo_seq_num,
    input  logic        bid_present,
    input  logic [31:0] best_bid_px,
    input  logic [39:0] best_bid_qty,
    input  logic        ask_present,
    input  logic [31:0] best_ask_px,
    input  logic [39:0] best_ask_qty,

    output logic        dec_valid,
    output logic [1:0]  dec_action,      // 0 HOLD, 1 BUY, 2 SELL, 3 QUOTE
    output logic [31:0] dec_bid_px,      // BUY: n/a  SELL: hit px  QUOTE: our bid
    output logic [31:0] dec_ask_px,      // BUY: take px SELL: n/a  QUOTE: our ask
    output logic [31:0] dec_qty,
    output logic [63:0] dec_seq_num,
    output logic        book_alert,      // crossed / locked book seen
    output logic [31:0] cnt_buy, cnt_sell, cnt_quote, cnt_hold
);
    localparam logic [1:0] HOLD = 2'd0, BUY = 2'd1, SELL = 2'd2, QUOTE = 2'd3;

    wire        two_sided = bid_present && ask_present;
    wire        crossed   = two_sided && (best_bid_px >= best_ask_px);
    wire [31:0] spread    = best_ask_px - best_bid_px;
    wire [45:0] ask_scaled = 46'(best_ask_qty) * IMB_RATIO;
    wire [45:0] bid_scaled = 46'(best_bid_qty) * IMB_RATIO;
    wire        buy_sig   = two_sided && !crossed && (46'(best_bid_qty) >= ask_scaled);
    wire        sell_sig  = two_sided && !crossed && !buy_sig && (46'(best_ask_qty) >= bid_scaled);
    wire        quote_sig = two_sided && !crossed && !buy_sig && !sell_sig &&
                            (spread >= 32'(MIN_SPREAD_TICKS * TICK));

    function automatic logic [31:0] cap(input logic [39:0] q, input int m);
        return (q > 40'(m)) ? 32'(m) : q[31:0];
    endfunction

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            dec_valid   <= 1'b0;
            dec_action  <= HOLD;
            dec_bid_px  <= '0;
            dec_ask_px  <= '0;
            dec_qty     <= '0;
            dec_seq_num <= '0;
            book_alert  <= 1'b0;
            cnt_buy     <= '0;
            cnt_sell    <= '0;
            cnt_quote   <= '0;
            cnt_hold    <= '0;
        end else begin
            dec_valid <= bbo_valid;
            if (bbo_valid) begin
                dec_seq_num <= bbo_seq_num;
                dec_bid_px  <= '0;
                dec_ask_px  <= '0;
                dec_qty     <= '0;
                if (crossed) book_alert <= 1'b1;

                if (buy_sig) begin
                    dec_action <= BUY;
                    dec_ask_px <= best_ask_px;
                    dec_qty    <= cap(best_ask_qty, MAX_TAKE);
                    cnt_buy    <= cnt_buy + 1'b1;
                end else if (sell_sig) begin
                    dec_action <= SELL;
                    dec_bid_px <= best_bid_px;
                    dec_qty    <= cap(best_bid_qty, MAX_TAKE);
                    cnt_sell   <= cnt_sell + 1'b1;
                end else if (quote_sig) begin
                    dec_action <= QUOTE;
                    dec_bid_px <= best_bid_px + TICK;
                    dec_ask_px <= best_ask_px - TICK;
                    dec_qty    <= QUOTE_QTY;
                    cnt_quote  <= cnt_quote + 1'b1;
                end else begin
                    dec_action <= HOLD;
                    cnt_hold   <= cnt_hold + 1'b1;
                end
            end
        end
    end
endmodule
