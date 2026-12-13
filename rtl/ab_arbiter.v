module ab_arbiter #(
    parameter WIDTH         = 89,
    parameter SEQ_W         = 64,
    parameter SEQ_LSB       = 24,
    parameter PKT_START_BIT = 88
) (
    input  wire               clk,
    input  wire               rst_n,

    // Sequence reference from seq_dedup
    input  wire               has_seq,
    input  wire [SEQ_W-1:0]   exp_seq,

    // Feed A ingress
    input  wire               a_valid,
    output wire               a_ready,
    input  wire [WIDTH-1:0]   a_data,

    // Feed B ingress
    input  wire               b_valid,
    output wire               b_ready,
    input  wire [WIDTH-1:0]   b_data,

    // Arbitrated egress
    output reg                out_valid,
    input  wire               out_ready,
    output reg  [WIDTH-1:0]   out_data,
    output reg                out_from_b
);

    localparam SEL_A = 1'b0;
    localparam SEL_B = 1'b1;

    wire [SEQ_W-1:0] a_seq;
    wire [SEQ_W-1:0] b_seq;
    wire             a_pkt_start;
    wire             b_pkt_start;

    generate
        if (WIDTH >= (SEQ_LSB + SEQ_W)) begin : gen_seq_extract
            assign a_seq = a_data[SEQ_LSB +: SEQ_W];
            assign b_seq = b_data[SEQ_LSB +: SEQ_W];
        end else begin : gen_no_seq
            assign a_seq = {SEQ_W{1'b0}};
            assign b_seq = {SEQ_W{1'b0}};
        end

        if (WIDTH > PKT_START_BIT) begin : gen_pkt_start
            assign a_pkt_start = a_data[PKT_START_BIT];
            assign b_pkt_start = b_data[PKT_START_BIT];
        end else begin : gen_no_pkt_start
            assign a_pkt_start = 1'b0;
            assign b_pkt_start = 1'b0;
        end
    endgenerate

    wire a_is_exp    = (!has_seq) || (a_seq == exp_seq);
    wire b_is_exp    = (!has_seq) || (b_seq == exp_seq);
    wire a_is_behind = has_seq && (a_seq < exp_seq);
    wire b_is_behind = has_seq && (b_seq < exp_seq);
    wire a_is_ahead  = has_seq && (a_seq > exp_seq);
    wire b_is_ahead  = has_seq && (b_seq > exp_seq);

    reg  sel;
    reg  in_pkt;
    reg  drop_cur_pkt;
    reg  take_a;
    reg  take_b;
    reg  pass_out;
    wire can_push;

    assign can_push = (~out_valid) | out_ready;

    // Hold packet lock mid-packet unless a new pkt_start arrives on the selected feed
    wire hold_a = in_pkt && (sel == SEL_A) && a_valid && !a_pkt_start;
    wire hold_b = in_pkt && (sel == SEL_B) && b_valid && !b_pkt_start;

    // Priority at packet boundary:
    // 1. Exact expected sequence (A preferred over B)
    // 2. Lagging feed (< exp_seq) so it can advance past stale packets (discarded)
    // 3. Fallback if neither feed has <= exp_seq (both ahead/missing exp_seq)
    wire any_exp    = (a_valid && a_is_exp) || (b_valid && b_is_exp);
    wire any_behind = (a_valid && a_is_behind) || (b_valid && b_is_behind);
    wire both_ahead = (!a_valid || a_is_ahead) && (!b_valid || b_is_ahead) && (a_valid || b_valid);

    wire start_a = !hold_a && !hold_b && a_valid && (
                       a_is_exp ||
                       (!any_exp && a_is_behind) ||
                       (!any_exp && !any_behind && both_ahead)
                   );

    wire start_b = !hold_a && !hold_b && !start_a && b_valid && (
                       b_is_exp ||
                       (!any_exp && b_is_behind) ||
                       (!any_exp && !any_behind && both_ahead)
                   );

    wire cand_a = hold_a || start_a;
    wire cand_b = hold_b || start_b;

    // When dropping a stale packet, don't block on downstream out_valid/out_ready
    wire a_can_step = drop_cur_pkt || can_push;
    wire b_can_step = drop_cur_pkt || can_push;

    assign a_ready = a_can_step && cand_a;
    assign b_ready = b_can_step && cand_b;

    always @(*) begin
        take_a   = 1'b0;
        take_b   = 1'b0;
        pass_out = 1'b0;

        if (cand_a && a_can_step) begin
            take_a   = 1'b1;
            pass_out = hold_a ? !drop_cur_pkt : a_is_exp;
        end else if (cand_b && b_can_step) begin
            take_b   = 1'b1;
            pass_out = hold_b ? !drop_cur_pkt : b_is_exp;
        end
    end

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            sel          <= SEL_A;
            in_pkt       <= 1'b0;
            drop_cur_pkt <= 1'b0;
            out_valid    <= 1'b0;
            out_data     <= {WIDTH{1'b0}};
            out_from_b   <= 1'b0;
        end else begin
            if (out_valid && out_ready && !(can_push && (take_a || take_b) && pass_out)) begin
                out_valid <= 1'b0;
            end

            if (take_a) begin
                sel          <= SEL_A;
                in_pkt       <= a_pkt_start ? 1'b1 : (hold_a ? 1'b1 : 1'b0);
                drop_cur_pkt <= !pass_out;
                out_from_b   <= 1'b0;
                if (pass_out && can_push) begin
                    out_valid <= 1'b1;
                    out_data  <= a_data;
                end else if (can_push && !pass_out) begin
                    out_valid <= 1'b0;
                end
            end else if (take_b) begin
                sel          <= SEL_B;
                in_pkt       <= b_pkt_start ? 1'b1 : (hold_b ? 1'b1 : 1'b0);
                drop_cur_pkt <= !pass_out;
                out_from_b   <= 1'b1;
                if (pass_out && can_push) begin
                    out_valid <= 1'b1;
                    out_data  <= b_data;
                end else if (can_push && !pass_out) begin
                    out_valid <= 1'b0;
                end
            end else if (can_push) begin
                out_valid    <= 1'b0;
                in_pkt       <= 1'b0;
                drop_cur_pkt <= 1'b0;
            end
        end
    end

endmodule