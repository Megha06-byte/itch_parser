`timescale 1ns/1ps
// =============================================================================
// order_book.sv - pipelined limit order book: order CAM + sorted price levels
//
// Two structures:
//   * Order table : N order slots {valid, ref, side, price, qty}. Looked up by
//                   order reference with N parallel comparators (a CAM).
//   * Price levels: per side, NL levels {valid, price, total qty} kept SORTED
//                   (bids high->low, asks low->high). An insert or delete is a
//                   parallel shift: every level picks its next value from
//                   {itself, new, level i-1, level i+1} in the same cycle.
//                   Best bid / best ask is simply level 0 -> no search tree.
//
// Pipeline (one message per cycle in, one BBO per message out, in order):
//   S1  CAM      : in_order_ref vs all N slots in parallel -> one-hot match.
//                  Forwarding from S2 covers an order added / renamed by the
//                  message directly ahead.
//   S2  Table    : read matched slot (one-hot AND-OR), update the slot, pick a
//                  free slot (~v & (v+1), carry chain), emit level ops:
//                    A/F -> add(side, px, shares)
//                    E/C/X -> remove(side, px, shares)   D -> remove(.., qty)
//                    U -> remove(old px, qty) + add(new px, new shares)
//                    other / miss / other symbol -> nop (still gets a BBO)
//   Q            : small op queue (U makes 2 ops; S3 accepts 1 op per cycle)
//   S3a Compare  : op price vs all NL levels of its side in parallel ->
//                  better / equal vectors, any-equal, level-empties flags.
//   S3b Apply    : B's vectors are corrected for the shift the op ahead (A)
//                  just made, then every level updates in parallel; BBO out.
//
// Throughput: 1 op per cycle. The only bubble: a remove directly behind an
// op at the same price on the same side (its level qty is changing).
//
// Latency: in_msg_valid -> bbo_valid = 4 cycles (no queueing).
// Assumes valid ITCH: executed / cancelled shares <= remaining order qty.
// =============================================================================

// -----------------------------------------------------------------------------
// One side of the book: NL sorted price levels, S3a compare + S3b apply
//
// S3a compares op B against the levels as they are THIS cycle, while op A (in
// S3b) may be shifting them at the same edge. Instead of stalling, S3b
// corrects B's vectors with A's recorded per-level move code:
//   KEEP: level unchanged      DN : level took i-1 (A inserted above)
//   NEW : A's new level        UP : level took i+1 (A deleted at/above)
// so better'/eq' are B's compare results against the levels after A.
// In a sorted book the shift masks need no prefix logic:
//   "equal price exists above i"  = anyeq' & !better'[i] & !eq'[i]
//   "deleted level at/above i"    = del'   & !better'[i]
// Only a remove right behind another op at the SAME price on the same side
// is held one cycle (its level quantity just changed) - see order_book.
// -----------------------------------------------------------------------------
module price_side #(
    parameter int NL     = 32,
    parameter bit IS_BID = 1
) (
    input  logic        clk,
    input  logic        rst_n,

    // S3a: op being compared (op_a register in order_book)
    input  logic [31:0] a_px,
    input  logic [31:0] a_amt,
    input  logic        a_add,
    input  logic        a_go,         // op_a is an add/remove for this side
    input  logic        cap,          // op_a advances into S3b at this edge

    // Top of book (level 0)
    output logic        top_v,
    output logic [31:0] top_px,
    output logic [39:0] top_qty,

    // Level-0 candidates for the merged strategy: level 0 after this cycle's
    // S3b op is one of {keep, new, level 1 (shift up), qty + delta}
    output logic        c_go,         // S3b op applies to this side
    output logic [2:0]  c_sel,        // lsel[0]: 0 keep 1 new 3 up 4 arith
    output logic        c_l1_v,
    output logic [31:0] c_l1_px,
    output logic [39:0] c_l1_q,
    output logic [41:0] c_l1_q3,
    output logic [31:0] c_new_px,
    output logic [39:0] c_new_q,
    output logic [41:0] c_new_q3,
    output logic [39:0] c_ar_q,
    output logic [41:0] c_ar_q3,
    output logic [41:0] top_q3,       // 3 x top_qty (stored, no multiplier)

    // S3b status pulses
    output logic        ovf,          // a level fell off the end / price dropped
    output logic        miss          // remove for a price that is not in the book
);
    localparam logic [1:0] KEEP = 2'd0, DN = 2'd1, NEW = 2'd2, UP = 2'd3;

    logic [NL-1:0]       lv_v;
    logic [NL-1:0][31:0] lv_px;
    logic [NL-1:0][39:0] lv_qty;
    logic [NL-1:0][41:0] lv_q3;             // 3 x lv_qty, maintained alongside

    // S3b registers (declared early: S3a compares against b_px = op A's price)
    logic [NL-1:0] b_better, b_eq;
    logic          b_go;                    // S3b op applies to this side (registered)
    logic          b_add, b_anyeq, b_del, b_eqlast, b_cab_better, b_cab_eq;
    logic [31:0]   b_px, b_amt;
    logic [39:0]   b_delta;                 // +amt (add) / -amt (remove), 2's complement
    logic [41:0]   b_amt3, b_delta3;        // 3 x amt, 3 x delta
    logic [NL-1:0][1:0] r_code;            // A's per-level move (last S3b op)
    logic          r_ins, r_dela;           // A inserted / deleted a level

    // ---------------- S3a: parallel compare against every level ----------------
    logic [NL-1:0] a_better, a_eq, a_zle;
    always_comb begin
        for (int i = 0; i < NL; i++) begin
            a_better[i] = lv_v[i] && (IS_BID ? (lv_px[i] > a_px) : (lv_px[i] < a_px));
            a_eq[i]     = lv_v[i] && (lv_px[i] == a_px);
            a_zle[i]    = (lv_qty[i] <= {8'd0, a_amt});
        end
    end
    wire a_anyeq      = |a_eq;
    wire a_del        = !a_add && |(a_eq & a_zle);       // remove empties its level
    // op B vs op A (in S3b now): is A's price better / equal (for A's NEW level)
    wire a_cab_better = IS_BID ? (b_px > a_px) : (b_px < a_px);
    wire a_cab_eq     = (b_px == a_px);

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) b_go <= 1'b0;
        else        b_go <= cap && a_go;
    end

    // captured every cycle (no enable): only b_go decides whether S3b acts,
    // so the stall decision does not have to fan out to these registers
    always_ff @(posedge clk) begin
        b_better     <= a_better;
        b_eq         <= a_eq;
        b_anyeq      <= a_anyeq;
        b_del        <= a_del;
        b_eqlast     <= a_eq[NL-1];
        b_cab_better <= a_cab_better;
        b_cab_eq     <= a_cab_eq;
        b_add        <= a_add;
        b_px         <= a_px;
        b_amt        <= a_amt;
        b_delta      <= a_add ? {8'd0, a_amt} : (40'd0 - {8'd0, a_amt});
        b_amt3       <= {10'd0, a_amt} + {9'd0, a_amt, 1'b0};
        b_delta3     <= a_add ? ({10'd0, a_amt} + {9'd0, a_amt, 1'b0})
                              : (42'd0 - ({10'd0, a_amt} + {9'd0, a_amt, 1'b0}));
    end

    // qty arithmetic on registered operands only (control picks the result
    // at the final mux, so it never has to travel through the carry chain)
    logic [NL-1:0][39:0] q_arith;
    always_comb begin
        for (int i = 0; i < NL; i++) q_arith[i] = lv_qty[i] + b_delta;
    end
    logic [NL-1:0][41:0] q3_arith;
    always_comb begin
        for (int i = 0; i < NL; i++) q3_arith[i] = lv_q3[i] + b_delta3;
    end

    // ---------------- S3b: correct B's vectors for A's move ----------------
    logic [NL-1:0] cb, ce;                 // better', eq' (vs levels after A)
    always_comb begin
        for (int i = 0; i < NL; i++) begin
            case (r_code[i])
                DN:      begin cb[i] = (i > 0) ? b_better[(i > 0) ? i-1 : 0] : 1'b0;
                               ce[i] = (i > 0) ? b_eq[(i > 0) ? i-1 : 0]     : 1'b0; end
                NEW:     begin cb[i] = b_cab_better; ce[i] = b_cab_eq; end
                UP:      begin cb[i] = (i < NL-1) ? b_better[(i < NL-1) ? i+1 : i] : 1'b0;
                               ce[i] = (i < NL-1) ? b_eq[(i < NL-1) ? i+1 : i]     : 1'b0; end
                default: begin cb[i] = b_better[i]; ce[i] = b_eq[i]; end
            endcase
        end
    end
    wire lost_last = r_ins && b_eqlast;                 // B's level pushed off the end
    wire anyeq_c   = ((b_anyeq && !(r_dela && b_cab_eq)) || (r_ins && b_cab_eq)) && !lost_last;
    wire del_c     = b_del && !lost_last;

    // ---------------- S3b: every level picks its next value in parallel ----------
    logic [NL-1:0][1:0] code;               // this op's move, for the next op
    logic [NL-1:0]      do_qadd, do_qsub, do_new, do_dn, do_up;
    wire  [NL-1:0]      pb = {cb[NL-2:0], 1'b1};    // level above is better (or i==0)
    always_comb begin
        for (int i = 0; i < NL; i++) begin
            do_qadd[i] = 1'b0; do_qsub[i] = 1'b0; do_new[i] = 1'b0;
            do_dn[i]   = 1'b0; do_up[i]   = 1'b0;
            if (b_go) begin
                if (b_add) begin
                    if (anyeq_c)    do_qadd[i] = ce[i];
                    else if (!cb[i]) begin
                        if (pb[i])  do_new[i]  = 1'b1;      // insert point
                        else        do_dn[i]   = 1'b1;      // shift down
                    end
                end else begin
                    if (del_c && !cb[i]) do_up[i]   = 1'b1; // shift up
                    else                 do_qsub[i] = ce[i];
                end
            end
            code[i] = do_new[i] ? NEW : do_dn[i] ? DN : do_up[i] ? UP : KEEP;
        end
    end

    // per-level select: 0 keep, 1 new, 2 take i-1, 3 take i+1 (or empty), 4 qty+delta
    // written as an explicit select + data mux (no priority chain)
    logic [NL-1:0][2:0] lsel;
    always_comb begin
        for (int i = 0; i < NL; i++)
            lsel[i] = do_new[i] ? 3'd1 : do_dn[i] ? 3'd2 : do_up[i] ? 3'd3 :
                      (do_qadd[i] || do_qsub[i]) ? 3'd4 : 3'd0;
    end

    genvar g;
    generate
        for (g = 0; g < NL; g++) begin : g_lvl
            localparam int GP = (g > 0)    ? g-1 : 0;
            localparam int GN = (g < NL-1) ? g+1 : g;
            logic        v_n;
            logic [31:0] px_n;
            logic [39:0] q_n;
            logic [41:0] q3_n;
            always_comb begin
                case (lsel[g])
                    3'd1:    begin v_n = 1'b1;     px_n = b_px;      q_n = {8'd0, b_amt}; q3_n = b_amt3;      end
                    3'd2:    begin v_n = lv_v[GP]; px_n = lv_px[GP]; q_n = lv_qty[GP];    q3_n = lv_q3[GP];   end
                    3'd3:    begin v_n = (g < NL-1) ? lv_v[GN] : 1'b0;
                                   px_n = lv_px[GN]; q_n = lv_qty[GN];                    q3_n = lv_q3[GN];   end
                    3'd4:    begin v_n = lv_v[g];  px_n = lv_px[g];  q_n = q_arith[g];    q3_n = q3_arith[g]; end
                    default: begin v_n = lv_v[g];  px_n = lv_px[g];  q_n = lv_qty[g];     q3_n = lv_q3[g];    end
                endcase
            end
            always_ff @(posedge clk or negedge rst_n) begin
                if (!rst_n) begin
                    lv_v[g]   <= 1'b0;
                    lv_px[g]  <= '0;
                    lv_qty[g] <= '0;
                    lv_q3[g]  <= '0;
                end else begin
                    lv_q3[g]  <= q3_n;
                    lv_v[g]   <= v_n;
                    lv_px[g]  <= px_n;
                    lv_qty[g] <= q_n;
                end
            end
        end
    endgenerate

    // record this op's move for the op behind it
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            r_code <= '0;
            r_ins  <= 1'b0;
            r_dela <= 1'b0;
        end else begin
            r_code <= code;
            r_ins  <= |do_new;
            r_dela <= b_go && !b_add && del_c;
        end
    end

    assign ovf  = b_go &&  b_add && !anyeq_c && lv_v[NL-1];
    assign miss = b_go && !b_add && !anyeq_c;

    assign top_v   = lv_v[0];
    assign top_px  = lv_px[0];
    assign top_qty = lv_qty[0];
    assign top_q3  = lv_q3[0];

    assign c_go     = b_go;
    assign c_sel    = lsel[0];
    assign c_l1_v   = (NL > 1) ? lv_v[1] : 1'b0;
    assign c_l1_px  = lv_px[(NL > 1) ? 1 : 0];
    assign c_l1_q   = lv_qty[(NL > 1) ? 1 : 0];
    assign c_l1_q3  = lv_q3[(NL > 1) ? 1 : 0];
    assign c_new_px = b_px;
    assign c_new_q  = {8'd0, b_amt};
    assign c_new_q3 = b_amt3;
    assign c_ar_q   = q_arith[0];
    assign c_ar_q3  = q3_arith[0];
endmodule


// -----------------------------------------------------------------------------
// Order book
// -----------------------------------------------------------------------------
module order_book #(
    parameter int N  = 64,      // order slots
    parameter int NL = 32,      // price levels per side
    parameter int QD = 16       // op queue depth (power of 2)
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic [15:0] cfg_stock_locate,     // symbol this book tracks

    // Decoded messages from itch_parser_axis (registered there)
    input  logic        in_msg_valid,
    input  logic [7:0]  in_msg_type,
    input  logic [15:0] in_stock_locate,
    input  logic [63:0] in_order_ref_num,
    input  logic [63:0] in_new_order_ref_num,
    input  logic        in_buy_sell,
    input  logic [31:0] in_shares,
    input  logic [31:0] in_price,
    input  logic [63:0] in_seq_num,

    // Top of book after each message (one pulse per message, in order)
    output logic        bbo_valid,
    output logic [63:0] bbo_seq_num,
    output logic [7:0]  bbo_msg_type,
    output logic        bid_present,
    output logic [31:0] best_bid_px,
    output logic [39:0] best_bid_qty,
    output logic        ask_present,
    output logic [31:0] best_ask_px,
    output logic [39:0] best_ask_qty,
    output logic [15:0] bbo_live_orders,      // live orders after that msg

    // Strategy decision, merged into S3b: same edge as bbo_valid
    output logic        dec_valid,
    output logic [1:0]  dec_action,           // 0 HOLD 1 BUY 2 SELL 3 QUOTE
    output logic [31:0] dec_bid_px,
    output logic [31:0] dec_ask_px,
    output logic [31:0] dec_qty,
    output logic [63:0] dec_seq_num,
    output logic        book_alert,           // crossed / locked book seen (sticky)

    // Status
    output logic [15:0] live_orders,          // live orders (as of the last BBO)
    output logic [31:0] miss_count,           // ref / price level not found
    output logic [31:0] overflow_count        // order table, level array or queue full
);
    localparam logic [1:0] K_NOP = 2'd0, K_ADD = 2'd1, K_REM = 2'd2;
    localparam int QA = $clog2(QD);

    typedef struct packed {
        logic [1:0]  kind;
        logic        side;      // 1 = bid
        logic [31:0] px;
        logic [31:0] amt;       // qty added / removed at the level
        logic [31:0] oqty;      // order qty before this msg (E/C/X full-fill check)
        logic        last;      // last op of its message -> emit BBO
        logic        f_addok, f_del, f_exec, f_miss, f_ovf;
        logic [63:0] seq;
        logic [7:0]  mtype;
    } op_t;

    // =========================================================================
    // Order table
    // =========================================================================
    logic [N-1:0]       s_valid, s_buy;
    logic [N-1:0][63:0] s_ref;
    logic [N-1:0][31:0] s_px, s_qty;

    // =========================================================================
    // S1: CAM lookup
    // =========================================================================
    wire mine    = in_msg_valid && (in_stock_locate == cfg_stock_locate);
    wire i_add   = mine && (in_msg_type == "A" || in_msg_type == "F");
    wire i_exec  = mine && (in_msg_type == "E" || in_msg_type == "C" || in_msg_type == "X");
    wire i_del   = mine && (in_msg_type == "D");
    wire i_repl  = mine && (in_msg_type == "U");

    logic [N-1:0] cam;
    always_comb begin
        for (int i = 0; i < N; i++)
            cam[i] = s_valid[i] && (s_ref[i] == in_order_ref_num);
    end

    // S1 -> S2 registers
    logic         p1_v, p1_add, p1_exec, p1_del, p1_repl, p1_buy;
    logic [63:0]  p1_ref, p1_nref, p1_seq;
    logic [31:0]  p1_sh, p1_px;
    logic [7:0]   p1_type;
    logic [N-1:0] p1_match;

    // Free slot for the NEXT add, chosen here in S1 and registered: lowest
    // zero of s_valid, also excluding the slot S2 is filling this cycle
    // (one carry-chain increment). Slots S2 frees this cycle are simply not
    // offered yet - any free slot will do.
    logic [N-1:0] p1_free;
    wire  [N-1:0] busy    = s_valid | (p1_add ? p1_free : '0);
    wire  [N-1:0] free_n  = ~busy & (busy + 1'b1);
    wire          has_free = |p1_free;

    // forwarding: S2 is adding / renaming the order S1 is looking up
    wire fwd_add = p1_v && p1_add  && (p1_ref  == in_order_ref_num);
    wire fwd_rep = p1_v && p1_repl && (p1_nref == in_order_ref_num);
    wire [N-1:0] match_n = fwd_add ? p1_free : (fwd_rep ? p1_match : cam);

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            p1_v <= 1'b0; p1_add <= 1'b0; p1_exec <= 1'b0; p1_del <= 1'b0; p1_repl <= 1'b0;
            p1_match <= '0;
            p1_free  <= '0;
        end else begin
            p1_free  <= free_n;
            p1_v     <= in_msg_valid;
            p1_add   <= i_add;
            p1_exec  <= i_exec;
            p1_del   <= i_del;
            p1_repl  <= i_repl;
            p1_match <= (i_exec || i_del || i_repl) ? match_n : '0;
        end
    end
    always_ff @(posedge clk) begin
        p1_buy  <= in_buy_sell;
        p1_ref  <= in_order_ref_num;
        p1_nref <= in_new_order_ref_num;
        p1_seq  <= in_seq_num;
        p1_sh   <= in_shares;
        p1_px   <= in_price;
        p1_type <= in_msg_type;
    end

    // =========================================================================
    // S2: order table read / update, level-op generation
    // =========================================================================
    logic        hit, sel_buy;
    logic [31:0] sel_px, sel_qty;
    always_comb begin
        sel_px  = '0;
        sel_qty = '0;
        for (int i = 0; i < N; i++) begin
            sel_px  = sel_px  | (s_px[i]  & {32{p1_match[i]}});
            sel_qty = sel_qty | (s_qty[i] & {32{p1_match[i]}});
        end
        hit     = |p1_match;
        sel_buy = |(p1_match & s_buy);
    end

    wire add_ok = p1_add && has_free;
    wire need   = p1_exec || p1_del || p1_repl;

    op_t n1, n2;
    wire n1v = p1_v;
    wire n2v = p1_v && p1_repl && hit;
    always_comb begin
        n1.kind    = add_ok ? K_ADD : ((need && hit) ? K_REM : K_NOP);
        n1.side    = p1_add ? p1_buy : sel_buy;
        n1.px      = p1_add ? p1_px  : sel_px;
        n1.amt     = (p1_add || p1_exec) ? p1_sh : sel_qty;
        n1.oqty    = sel_qty;
        n1.last    = !(p1_repl && hit);
        n1.f_addok = add_ok;
        n1.f_del   = p1_del  && hit;
        n1.f_exec  = p1_exec && hit;
        n1.f_miss  = need && !hit;
        n1.f_ovf   = p1_add && !has_free;
        n1.seq     = p1_seq;
        n1.mtype   = p1_type;

        n2         = '0;                         // U: add at the new price
        n2.kind    = K_ADD;
        n2.side    = sel_buy;
        n2.px      = p1_px;
        n2.amt     = p1_sh;
        n2.last    = 1'b1;
        n2.seq     = p1_seq;
        n2.mtype   = p1_type;
    end

    // order table update (all slots in parallel)
    genvar g;
    generate
        for (g = 0; g < N; g++) begin : g_slot
            always_ff @(posedge clk or negedge rst_n) begin
                if (!rst_n) begin
                    s_valid[g] <= 1'b0;
                    s_buy[g]   <= 1'b0;
                    s_ref[g]   <= '0;
                    s_px[g]    <= '0;
                    s_qty[g]   <= '0;
                end else if (p1_add && p1_free[g]) begin
                    s_valid[g] <= 1'b1;
                    s_buy[g]   <= p1_buy;
                    s_ref[g]   <= p1_ref;
                    s_px[g]    <= p1_px;
                    s_qty[g]   <= p1_sh;
                end else if (p1_match[g]) begin
                    if (p1_del) begin
                        s_valid[g] <= 1'b0;
                    end else if (p1_exec) begin
                        if (s_qty[g] <= p1_sh) s_valid[g] <= 1'b0;
                        else                   s_qty[g]   <= s_qty[g] - p1_sh;
                    end else if (p1_repl) begin
                        s_ref[g] <= p1_nref;
                        s_px[g]  <= p1_px;
                        s_qty[g] <= p1_sh;
                    end
                end
            end
        end
    endgenerate

    // =========================================================================
    // Op queue + S3a (op_a) + S3b (op_b)
    // =========================================================================
    op_t            q_mem [QD];
    logic [QA-1:0]  q_rp, q_wp;
    logic [QA:0]    q_cnt;
    logic           q_ovf;

    op_t  op_a, op_b;
    logic op_a_v, op_b_v;

    wire a_struct = (op_a.kind != K_NOP);
    wire b_struct = (op_b.kind != K_NOP);
    // only a REMOVE right behind an op at the same price on the same side waits
    // (that level's quantity is changing this cycle); everything else flows.
    // blk_pre uses only cheap register terms; the 32-bit price compare is the
    // late input, so every control below is computed both ways and 'blocked'
    // only picks the result in the last LUT.
    wire blk_pre  = op_a_v && (op_a.kind == K_REM) && op_b_v && b_struct &&
                    (op_a.side == op_b.side);
    wire blocked  = blk_pre && (op_a.px == op_b.px);
    wire a_adv    = op_a_v && !blocked;
    wire q_ne     = (q_cnt != 0);

    // ---- outcome if NOT blocked (op_a free to take the next op) ----
    wire take_nb  = !q_ne && n1v && !n2v;          // n1 bypasses the queue (not U)
    wire pop_nb   = q_ne;
    wire push1_nb = n1v && !take_nb;
    // ---- outcome if blocked: op_a held, everything new is queued ----
    wire push1_bl = n1v;
    // ---- op_a 'free' if empty, regardless of blocked ----
    wire a_empty  = !op_a_v;
    wire take_n1  = (a_empty || !blocked) && take_nb;
    wire pop      = (a_empty || !blocked) && pop_nb;
    wire push1    = (a_empty || !blocked) ? push1_nb : push1_bl;
    wire push2    = n2v;

    wire [QA-1:0] q_wp_p1  = q_wp + 1'b1;
    wire [QA-1:0] q_wp_p2  = q_wp + 2'd2;
    wire [QA-1:0] q_rp_p1  = q_rp + 1'b1;
    wire [QA:0]   q_cnt_p1 = q_cnt + 1'b1;
    wire [QA:0]   q_cnt_p2 = q_cnt + 2'd2;
    wire [QA:0]   q_cnt_m1 = q_cnt - 1'b1;

    function automatic logic [QA:0] cnt_next(input logic p1, input logic p2, input logic pp,
                                             input logic [QA:0] c,  input logic [QA:0] cp1,
                                             input logic [QA:0] cp2, input logic [QA:0] cm1);
        case ({p1, p2, pp})
            3'b100, 3'b010, 3'b111: return cp1;
            3'b110:                 return cp2;
            3'b001:                 return cm1;
            default:                return c;
        endcase
    endfunction
    function automatic logic [QA-1:0] wp_next(input logic p1, input logic p2,
                                              input logic [QA-1:0] w, input logic [QA-1:0] wp1,
                                              input logic [QA-1:0] wp2);
        case ({p1, p2})
            2'b10, 2'b01: return wp1;
            2'b11:        return wp2;
            default:      return w;
        endcase
    endfunction

    wire [QA:0]   cnt_nb = cnt_next(push1_nb, push2, pop_nb, q_cnt, q_cnt_p1, q_cnt_p2, q_cnt_m1);
    wire [QA:0]   cnt_bl = cnt_next(push1_bl, push2, 1'b0,   q_cnt, q_cnt_p1, q_cnt_p2, q_cnt_m1);
    wire [QA-1:0] wp_nb  = wp_next(push1_nb, push2, q_wp, q_wp_p1, q_wp_p2);
    wire [QA-1:0] wp_bl  = wp_next(push1_bl, push2, q_wp, q_wp_p1, q_wp_p2);
    wire [QA-1:0] rp_nb  = pop_nb ? q_rp_p1 : q_rp;

    // next op_a if not blocked / empty
    op_t  op_a_nb;
    logic op_a_v_nb;
    always_comb begin
        if (pop_nb)       begin op_a_nb = q_mem[q_rp]; op_a_v_nb = 1'b1;    end
        else              begin op_a_nb = n1;          op_a_v_nb = take_nb; end
    end
    wire go_nb = a_empty || !blocked;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            q_rp   <= '0;
            q_wp   <= '0;
            q_cnt  <= '0;
            q_ovf  <= 1'b0;
            op_a_v <= 1'b0;
            op_b_v <= 1'b0;
        end else begin
            // late select by 'blocked' (via go_nb)
            op_a   <= go_nb ? op_a_nb   : op_a;
            op_a_v <= go_nb ? op_a_v_nb : op_a_v;
            q_rp   <= go_nb ? rp_nb     : q_rp;
            q_wp   <= go_nb ? wp_nb     : wp_bl;
            q_cnt  <= go_nb ? cnt_nb    : cnt_bl;

            // queue writes: n1 at wp, n2 at wp+1 (U is always queued, so n2
            // never needs a different address); written unconditionally -
            // only the pointer decides whether they count
            if (n1v) q_mem[q_wp]    <= n1;
            if (n2v) q_mem[q_wp_p1] <= n2;

            // diagnostic: a push that would not fit (only possible when nearly full)
            q_ovf <= (q_cnt >= (QA+1)'(QD - 1)) &&
                     ((push1 && push2) || ((push1 || push2) && !pop && q_cnt == (QA+1)'(QD)));

            // S3a -> S3b (fields copied every cycle, only the valid is gated)
            op_b_v <= a_adv;
            op_b   <= op_a;
        end
    end

    // =========================================================================
    // Price levels (S3a compare / S3b apply live inside price_side)
    // =========================================================================
    wire a_add = (op_a.kind == K_ADD);
    logic bid_ovf, bid_miss, ask_ovf, ask_miss;
    logic        bc_go, ac_go, bc_l1_v, ac_l1_v;
    logic [2:0]  bc_sel, ac_sel;
    logic [31:0] bc_l1_px, ac_l1_px, bc_new_px, ac_new_px;
    logic [39:0] bc_l1_q, ac_l1_q, bc_new_q, ac_new_q, bc_ar_q, ac_ar_q;
    logic [41:0] bc_l1_q3, ac_l1_q3, bc_new_q3, ac_new_q3, bc_ar_q3, ac_ar_q3;
    logic [41:0] bid_q3, ask_q3;

    price_side #(.NL(NL), .IS_BID(1)) u_bids (
        .clk, .rst_n,
        .a_px(op_a.px), .a_amt(op_a.amt), .a_add(a_add),
        .a_go(a_struct && op_a.side), .cap(a_adv),
        .top_v(bid_present), .top_px(best_bid_px), .top_qty(best_bid_qty),
        .c_go(bc_go), .c_sel(bc_sel), .c_l1_v(bc_l1_v), .c_l1_px(bc_l1_px),
        .c_l1_q(bc_l1_q), .c_l1_q3(bc_l1_q3), .c_new_px(bc_new_px), .c_new_q(bc_new_q),
        .c_new_q3(bc_new_q3), .c_ar_q(bc_ar_q), .c_ar_q3(bc_ar_q3), .top_q3(bid_q3),
        .ovf(bid_ovf), .miss(bid_miss)
    );

    price_side #(.NL(NL), .IS_BID(0)) u_asks (
        .clk, .rst_n,
        .a_px(op_a.px), .a_amt(op_a.amt), .a_add(a_add),
        .a_go(a_struct && !op_a.side), .cap(a_adv),
        .top_v(ask_present), .top_px(best_ask_px), .top_qty(best_ask_qty),
        .c_go(ac_go), .c_sel(ac_sel), .c_l1_v(ac_l1_v), .c_l1_px(ac_l1_px),
        .c_l1_q(ac_l1_q), .c_l1_q3(ac_l1_q3), .c_new_px(ac_new_px), .c_new_q(ac_new_q),
        .c_new_q3(ac_new_q3), .c_ar_q(ac_ar_q), .c_ar_q3(ac_ar_q3), .top_q3(ask_q3),
        .ovf(ask_ovf), .miss(ask_miss)
    );

    // =========================================================================
    // S3b: BBO tag, live-order count, counters
    // =========================================================================
    wire        rm_full = op_b.f_del || (op_b.f_exec && (op_b.oqty <= op_b.amt));
    wire [15:0] live_n  = live_orders + 16'(op_b.f_addok) - 16'(rm_full);

    // status pulses are registered first, then accumulated (off the S3b path)
    logic [1:0] miss_r, ovf_r;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            bbo_valid       <= 1'b0;
            bbo_seq_num     <= '0;
            bbo_msg_type    <= '0;
            bbo_live_orders <= '0;
            live_orders     <= '0;
            miss_count      <= '0;
            overflow_count  <= '0;
            miss_r          <= '0;
            ovf_r           <= '0;
        end else begin
            bbo_valid <= op_b_v && op_b.last;
            if (op_b_v) begin
                live_orders <= live_n;
                if (op_b.last) begin
                    bbo_seq_num     <= op_b.seq;
                    bbo_msg_type    <= op_b.mtype;
                    bbo_live_orders <= live_n;
                end
            end
            miss_r <= 2'(op_b_v && op_b.f_miss) + 2'(bid_miss) + 2'(ask_miss);
            ovf_r  <= 2'(op_b_v && op_b.f_ovf)  + 2'(bid_ovf)  + 2'(ask_ovf) + 2'(q_ovf);
            miss_count     <= miss_count     + 32'(miss_r);
            overflow_count <= overflow_count + 32'(ovf_r);
        end
    end

    // =========================================================================
    // Merged strategy (S3b): evaluate on every possible new top of book in
    // parallel, then pick the one the level update actually produces.
    //   Rules (same as the old hft_strategy):
    //   crossed/locked or one-sided -> HOLD (alert if crossed)
    //   bid_qty >= 3 x ask_qty      -> BUY  min(ask_qty,100) @ best ask
    //   ask_qty >= 3 x bid_qty      -> SELL min(bid_qty,100) @ best bid
    //   spread  >= 2 ticks          -> QUOTE 100 @ bid+1tick / ask-1tick
    // 3 x qty is stored per level, so imbalance is a plain compare.
    // =========================================================================
    localparam int TICK = 100, MIN_SPREAD_TICKS = 2, MAX_TAKE = 100, QUOTE_QTY = 100;

    typedef struct packed {
        logic [1:0]  act;
        logic [31:0] dbid, dask, dqty;
        logic        crossed;
    } dec_t;

    function automatic dec_t strat(input logic bv, input logic [31:0] bpx,
                                   input logic [39:0] bq, input logic [41:0] bq3,
                                   input logic av, input logic [31:0] apx,
                                   input logic [39:0] aq, input logic [41:0] aq3);
        dec_t d;
        logic two, cr, buy, sell, quote;
        two   = bv && av;
        cr    = two && (bpx >= apx);
        buy   = two && !cr && ({2'b0, bq} >= aq3);
        sell  = two && !cr && !buy && ({2'b0, aq} >= bq3);
        quote = two && !cr && !buy && !sell && ((apx - bpx) >= 32'(MIN_SPREAD_TICKS * TICK));
        d = '0;
        d.crossed = cr;
        if (buy) begin
            d.act  = 2'd1;
            d.dask = apx;
            d.dqty = (aq > 40'(MAX_TAKE)) ? 32'(MAX_TAKE) : aq[31:0];
        end else if (sell) begin
            d.act  = 2'd2;
            d.dbid = bpx;
            d.dqty = (bq > 40'(MAX_TAKE)) ? 32'(MAX_TAKE) : bq[31:0];
        end else if (quote) begin
            d.act  = 2'd3;
            d.dbid = bpx + 32'(TICK);
            d.dask = apx - 32'(TICK);
            d.dqty = 32'(QUOTE_QTY);
        end
        return d;
    endfunction

    dec_t d_keep, d_bnew, d_bup, d_bar, d_anew, d_aup, d_aar, d_sel;
    always_comb begin
        d_keep = strat(bid_present, best_bid_px, best_bid_qty, bid_q3,
                       ask_present, best_ask_px, best_ask_qty, ask_q3);
        d_bnew = strat(1'b1,        bc_new_px,   bc_new_q,     bc_new_q3,
                       ask_present, best_ask_px, best_ask_qty, ask_q3);
        d_bup  = strat(bc_l1_v,     bc_l1_px,    bc_l1_q,      bc_l1_q3,
                       ask_present, best_ask_px, best_ask_qty, ask_q3);
        d_bar  = strat(bid_present, best_bid_px, bc_ar_q,      bc_ar_q3,
                       ask_present, best_ask_px, best_ask_qty, ask_q3);
        d_anew = strat(bid_present, best_bid_px, best_bid_qty, bid_q3,
                       1'b1,        ac_new_px,   ac_new_q,     ac_new_q3);
        d_aup  = strat(bid_present, best_bid_px, best_bid_qty, bid_q3,
                       ac_l1_v,     ac_l1_px,    ac_l1_q,      ac_l1_q3);
        d_aar  = strat(bid_present, best_bid_px, best_bid_qty, bid_q3,
                       ask_present, best_ask_px, ac_ar_q,      ac_ar_q3);
        d_sel = d_keep;
        if (bc_go) begin
            case (bc_sel)
                3'd1: d_sel = d_bnew;
                3'd3: d_sel = d_bup;
                3'd4: d_sel = d_bar;
                default: ;
            endcase
        end else if (ac_go) begin
            case (ac_sel)
                3'd1: d_sel = d_anew;
                3'd3: d_sel = d_aup;
                3'd4: d_sel = d_aar;
                default: ;
            endcase
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            dec_valid   <= 1'b0;
            dec_action  <= '0;
            dec_bid_px  <= '0;
            dec_ask_px  <= '0;
            dec_qty     <= '0;
            dec_seq_num <= '0;
            book_alert  <= 1'b0;
        end else begin
            dec_valid <= op_b_v && op_b.last;
            if (op_b_v && op_b.last) begin
                dec_action  <= d_sel.act;
                dec_bid_px  <= d_sel.dbid;
                dec_ask_px  <= d_sel.dask;
                dec_qty     <= d_sel.dqty;
                dec_seq_num <= op_b.seq;
                if (d_sel.crossed) book_alert <= 1'b1;
            end
        end
    end

endmodule

