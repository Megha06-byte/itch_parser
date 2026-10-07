`timescale 1ns/1ps
// =============================================================================
// msg_dedup.sv - A/B line arbitration at MESSAGE level
//
// Each feed has its own itch_parser_axis decoding straight off the wire (no
// header store-and-forward). Each parser reports framing events: "this beat
// completed messages seq .. seq+n-1", plus the decoded order-book message if
// the first of them is one. This block forwards each sequence number once:
//
//   E = next expected sequence number
//   event [lo, lo+n) :  lo+n <= E      -> duplicate (other feed was first): drop
//                       lo   <= E      -> in order: accept, E <= lo+n
//                                         (forward the decoded msg if lo == E)
//                       lo   >  E      -> gap: hold it; if the other feed has
//                                         also skipped past E (or nothing comes
//                                         for GAP_TIMEOUT cycles) jump E ahead
//
// One accepted event per cycle (A preferred), duplicates dropped on both feeds
// in the same cycle. Each feed has a small first-word-fall-through event FIFO
// with bypass, so with nothing queued an event is decided the cycle it
// arrives. Latency: 1 cycle (registered output).
// Sequence comparisons use 32-bit differences (valid within a 2^31 window).
// =============================================================================
module msg_dedup #(
    parameter int QD          = 16,          // per-feed event FIFO depth (power of 2)
    parameter int GAP_TIMEOUT = 256
) (
    input  logic        clk,
    input  logic        rst_n,

    // ---- feed A parser outputs ----
    input  logic        a_ev_valid,
    input  logic [63:0] a_ev_seq,
    input  logic [1:0]  a_ev_n,
    input  logic        a_msg_valid,
    input  logic [7:0]  a_msg_type,
    input  logic [15:0] a_stock_locate,
    input  logic [47:0] a_timestamp,
    input  logic [63:0] a_order_ref_num,
    input  logic [63:0] a_new_order_ref_num,
    input  logic        a_buy_sell,
    input  logic [31:0] a_shares,
    input  logic [31:0] a_price,
    input  logic [63:0] a_stock_ticker,
    input  logic [63:0] a_match_num,

    // ---- feed B parser outputs ----
    input  logic        b_ev_valid,
    input  logic [63:0] b_ev_seq,
    input  logic [1:0]  b_ev_n,
    input  logic        b_msg_valid,
    input  logic [7:0]  b_msg_type,
    input  logic [15:0] b_stock_locate,
    input  logic [47:0] b_timestamp,
    input  logic [63:0] b_order_ref_num,
    input  logic [63:0] b_new_order_ref_num,
    input  logic        b_buy_sell,
    input  logic [31:0] b_shares,
    input  logic [31:0] b_price,
    input  logic [63:0] b_stock_ticker,
    input  logic [63:0] b_match_num,

    // ---- arbitrated decoded messages (same format as the parser) ----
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

    // ---- status ----
    output logic [63:0] current_seq_num,     // last sequence number forwarded (1 cycle behind)
    output logic [63:0] expected_seq_num,    // E
    output logic [31:0] gap_count,           // jumps over messages lost on both feeds
    output logic [31:0] dup_drop_count,      // duplicate events dropped
    output logic [31:0] msg_count            // decoded messages forwarded
);
    localparam int QA = $clog2(QD);

    typedef struct packed {
        logic [63:0] seq;
        logic [1:0]  n;
        logic        dec;
        logic [7:0]  mtype;
        logic [15:0] locate;
        logic [47:0] ts;
        logic [63:0] ref_num;
        logic [63:0] nref;
        logic        buy;
        logic [31:0] shares;
        logic [31:0] price;
        logic [63:0] stock;
        logic [63:0] match_num;
    } ev_t;

    ev_t in_a, in_b;
    always_comb begin
        in_a.seq = a_ev_seq;       in_a.n = a_ev_n;           in_a.dec = a_msg_valid;
        in_a.mtype = a_msg_type;   in_a.locate = a_stock_locate;
        in_a.ts = a_timestamp;     in_a.ref_num = a_order_ref_num;
        in_a.nref = a_new_order_ref_num;  in_a.buy = a_buy_sell;
        in_a.shares = a_shares;    in_a.price = a_price;
        in_a.stock = a_stock_ticker;      in_a.match_num = a_match_num;

        in_b.seq = b_ev_seq;       in_b.n = b_ev_n;           in_b.dec = b_msg_valid;
        in_b.mtype = b_msg_type;   in_b.locate = b_stock_locate;
        in_b.ts = b_timestamp;     in_b.ref_num = b_order_ref_num;
        in_b.nref = b_new_order_ref_num;  in_b.buy = b_buy_sell;
        in_b.shares = b_shares;    in_b.price = b_price;
        in_b.stock = b_stock_ticker;      in_b.match_num = b_match_num;
    end

    // ---------------- per-feed FWFT FIFOs with bypass ----------------
    ev_t           qa [QD], qb [QD];
    logic [QA-1:0] ra, wa, rb, wb;
    logic [QA:0]   ca, cb;

    logic ne_a, ne_b;                       // registered (ca != 0), (cb != 0)
    wire  ha_v = ne_a || a_ev_valid;
    wire  hb_v = ne_b || b_ev_valid;
    ev_t  ha, hb;
    assign ha = ne_a ? qa[ra] : in_a;
    assign hb = ne_b ? qb[rb] : in_b;

    // ---------------- classify heads against E ----------------
    logic [63:0] E;
    wire signed [31:0] da_lo = signed'(ha.seq[31:0] - E[31:0]);
    wire signed [31:0] db_lo = signed'(hb.seq[31:0] - E[31:0]);
    // lo + n <= E  <=>  da_lo <= -n  (n is 1 or 2): sign bit, plus "not -1" for n=2
    wire a_m1 = (da_lo == -32'sd1);
    wire b_m1 = (db_lo == -32'sd1);
    wire dupA = ha_v && da_lo[31] && !(ha.n == 2'd2 && a_m1);
    wire dupB = hb_v && db_lo[31] && !(hb.n == 2'd2 && b_m1);
    // next expected if this head is taken - computed in parallel, selected late
    wire [63:0] hi_a = ha.seq + 64'(ha.n);
    wire [63:0] hi_b = hb.seq + 64'(hb.n);
    wire okA  = ha_v && !dupA && (da_lo <= 0);
    wire okB  = hb_v && !dupB && (db_lo <= 0);
    wire gapA = ha_v && (da_lo > 0);
    wire gapB = hb_v && (db_lo > 0);

    wire selA = okA;
    wire selB = okB && !okA;
    ev_t sel;
    assign sel = selA ? ha : hb;
    wire  sel_v   = selA || selB;
    wire  sel_fwd = sel_v && sel.dec && (selA ? (da_lo == 0) : (db_lo == 0));

    // gap handling
    logic [$clog2(GAP_TIMEOUT+1)-1:0] gap_timer;
    wire  waiting   = !sel_v && (gapA || gapB);
    wire  both_past = gapA && gapB;                      // other feed skipped too
    wire  timed_out = gap_timer >= GAP_TIMEOUT;
    wire  jump      = waiting && (both_past || timed_out);
    wire [63:0] jump_to = (gapA && gapB) ? ((da_lo <= db_lo) ? ha.seq : hb.seq)
                                         : (gapA ? ha.seq : hb.seq);

    // consumption: selected event or duplicates leave their FIFO / bypass
    logic       jump_r;
    logic [1:0] dup_r;
    wire consA = selA || dupA;
    wire consB = selB || dupB;
    wire        pushA = a_ev_valid && !(!ne_a && consA);
    wire        popA  = ne_a && consA;
    wire        pushB = b_ev_valid && !(!ne_b && consB);
    wire        popB  = ne_b && consB;
    // count / not-empty: candidates precomputed, push/pop pick one at the end
    wire [QA:0] ca_p1 = ca + 1'b1, ca_m1 = ca - 1'b1;
    wire [QA:0] cb_p1 = cb + 1'b1, cb_m1 = cb - 1'b1;
    wire [QA:0] ca_n  = (pushA && !popA) ? ca_p1 : (!pushA && popA) ? ca_m1 : ca;
    wire [QA:0] cb_n  = (pushB && !popB) ? cb_p1 : (!pushB && popB) ? cb_m1 : cb;
    wire        nea_n = (pushA && !popA) ? 1'b1 : (!pushA && popA) ? (ca != 1) : ne_a;
    wire        neb_n = (pushB && !popB) ? 1'b1 : (!pushB && popB) ? (cb != 1) : ne_b;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            ra <= '0; wa <= '0; ca <= '0; ne_a <= 1'b0;
            rb <= '0; wb <= '0; cb <= '0; ne_b <= 1'b0;
            E               <= 64'd1;
            gap_timer       <= '0;
            gap_count       <= '0;
            dup_drop_count  <= '0;
            msg_count       <= '0;
            current_seq_num <= '0;
            out_msg_valid   <= 1'b0;
            jump_r          <= 1'b0;
            dup_r           <= '0;
        end else begin
            // ---- FIFO A: push incoming unless it was consumed via bypass ----
            if (a_ev_valid && !(!ne_a && consA)) begin
                qa[wa] <= in_a;
                wa     <= wa + 1'b1;
            end
            if (ne_a && consA) ra <= ra + 1'b1;
            ca   <= ca_n;
            ne_a <= nea_n;
            // ---- FIFO B ----
            if (b_ev_valid && !(!ne_b && consB)) begin
                qb[wb] <= in_b;
                wb     <= wb + 1'b1;
            end
            if (ne_b && consB) rb <= rb + 1'b1;
            cb   <= cb_n;
            ne_b <= neb_n;

            // ---- expected sequence ----
            if (selA) begin
                E               <= hi_a;
            end else if (selB) begin
                E               <= hi_b;
            end else if (jump) begin
                E <= jump_to;
            end
            // status: last sequence forwarded, one cycle behind E (off the select path)
            current_seq_num <= E - 64'd1;
            gap_timer      <= (waiting && !jump) ? gap_timer + 1'b1 : '0;
            // counters: pulses registered first, accumulated one cycle later
            jump_r         <= jump;
            dup_r          <= 2'(dupA) + 2'(dupB);
            gap_count      <= gap_count + 32'(jump_r);
            dup_drop_count <= dup_drop_count + 32'(dup_r);
            msg_count      <= msg_count + 32'(out_msg_valid);

            // ---- registered output ----
            out_msg_valid <= sel_fwd;
        end
    end

    always_ff @(posedge clk) begin
        out_msg_type          <= sel.mtype;
        out_stock_locate      <= sel.locate;
        out_timestamp         <= sel.ts;
        out_order_ref_num     <= sel.ref_num;
        out_new_order_ref_num <= sel.nref;
        out_buy_sell          <= sel.buy;
        out_shares            <= sel.shares;
        out_price             <= sel.price;
        out_stock_ticker      <= sel.stock;
        out_match_num         <= sel.match_num;
        out_seq_num           <= sel.seq;
    end

    assign expected_seq_num = E;

endmodule
