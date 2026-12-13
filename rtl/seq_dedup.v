// module seq_dedup #(
//     parameter WIDTH = 72,
//     parameter SEQ_W = 64
// ) (
//     input  wire               clk,
//     input  wire               rst_n,

//     // Ingress stream
//     input  wire               in_valid,
//     output wire               in_ready,
//     input  wire [WIDTH-1:0]   in_data,
//     input  wire [SEQ_W-1:0]   in_seq,
//     input  wire [15:0]        in_seq_step,
//     input  wire               in_eval_seq,   // 1 on first byte/beat of a new message; 0 on continuation bytes

//     // Deduplicated egress
//     output reg                out_valid,
//     input  wire               out_ready,
//     output reg  [WIDTH-1:0]   out_data,
//     output reg  [SEQ_W-1:0]   out_seq,
//     output reg                out_gap,
//     output reg  [31:0]        dup_drop_cnt,
//     output reg  [31:0]        gap_err_cnt
// );

//     reg  [SEQ_W-1:0]  exp_seq;
//     reg               has_seq;
//     reg               drop_cur_msg;

//     wire              can_push;
//     wire              is_dup_first;
//     wire              is_gap_first;
//     wire              drop_now;
//     wire              fire_in;

//     assign can_push     = (~out_valid) | out_ready;
//     assign is_dup_first = in_eval_seq && has_seq && (in_seq < exp_seq);
//     assign is_gap_first = in_eval_seq && has_seq && (in_seq > exp_seq);
//     assign drop_now     = is_dup_first || ((!in_eval_seq) && drop_cur_msg);

//     assign in_ready     = drop_now || can_push;
//     assign fire_in      = in_valid && in_ready;

//     always @(posedge clk or negedge rst_n) begin
//         if (!rst_n) begin
//             exp_seq      <= {SEQ_W{1'b0}};
//             has_seq      <= 1'b0;
//             drop_cur_msg <= 1'b0;
//             out_valid    <= 1'b0;
//             out_data     <= {WIDTH{1'b0}};
//             out_seq      <= {SEQ_W{1'b0}};
//             out_gap      <= 1'b0;
//             dup_drop_cnt <= 32'd0;
//             gap_err_cnt  <= 32'd0;
//         end else begin
//             if (out_valid && out_ready) begin
//                 out_valid <= 1'b0;
//                 out_gap   <= 1'b0;
//             end

//             if (fire_in) begin
//                 if (in_eval_seq) begin
//                     if (is_dup_first) begin
//                         drop_cur_msg <= 1'b1;
//                         dup_drop_cnt <= dup_drop_cnt + 32'd1;
//                     end else begin
//                         drop_cur_msg <= 1'b0;
//                         out_valid    <= 1'b1;
//                         out_data     <= in_data;
//                         out_seq      <= in_seq;
//                         out_gap      <= is_gap_first;

//                         if (is_gap_first) begin
//                             gap_err_cnt <= gap_err_cnt + 32'd1;
//                         end

//                         exp_seq <= in_seq + {{(SEQ_W-16){1'b0}}, in_seq_step};
//                         has_seq <= 1'b1;
//                     end
//                 end else if (!drop_cur_msg) begin
                     
//                     out_valid <= 1'b1;
//                     out_data  <= in_data;
//                     out_seq   <= in_seq;
//                     out_gap   <= 1'b0;
//                 end
//             end
//         end
//     end

// endmodule

module seq_dedup #(
    parameter WIDTH = 72,
    parameter SEQ_W = 64
) (
    input  wire               clk,
    input  wire               rst_n,

    // Ingress stream
    input  wire               in_valid,
    output wire               in_ready,
    input  wire [WIDTH-1:0]   in_data,
    input  wire [SEQ_W-1:0]   in_seq,
    input  wire [15:0]        in_seq_step,
    input  wire               in_eval_seq,   // 1 on first byte/beat of a new message; 0 on continuation bytes

    // Deduplicated egress
    output reg                out_valid,
    input  wire               out_ready,
    output reg  [WIDTH-1:0]   out_data,
    output reg  [SEQ_W-1:0]   out_seq,
    output reg                out_gap,
    output reg  [31:0]        dup_drop_cnt,
    output reg  [31:0]        gap_err_cnt,
    output reg  [SEQ_W-1:0]   exp_seq,
    output reg                has_seq
);

    reg               drop_cur_msg;

    wire              can_push;
    wire              is_dup_first;
    wire              is_gap_first;
    wire              drop_now;
    wire              fire_in;

    assign can_push     = (~out_valid) | out_ready;
    assign is_dup_first = in_eval_seq && has_seq && (in_seq < exp_seq);
    assign is_gap_first = in_eval_seq && has_seq && (in_seq > exp_seq);
    assign drop_now     = is_dup_first || ((!in_eval_seq) && drop_cur_msg);

    assign in_ready     = drop_now || can_push;
    assign fire_in      = in_valid && in_ready;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            exp_seq      <= {SEQ_W{1'b0}};
            has_seq      <= 1'b0;
            drop_cur_msg <= 1'b0;
            out_valid    <= 1'b0;
            out_data     <= {WIDTH{1'b0}};
            out_seq      <= {SEQ_W{1'b0}};
            out_gap      <= 1'b0;
            dup_drop_cnt <= 32'd0;
            gap_err_cnt  <= 32'd0;
        end else begin
            if (out_valid && out_ready) begin
                out_valid <= 1'b0;
                out_gap   <= 1'b0;
            end

            if (fire_in) begin
                if (in_eval_seq) begin
                    if (is_dup_first) begin
                        drop_cur_msg <= 1'b1;
                        dup_drop_cnt <= dup_drop_cnt + 32'd1;
                    end else begin
                        drop_cur_msg <= 1'b0;
                        out_valid    <= 1'b1;
                        out_data     <= in_data;
                        out_seq      <= in_seq;
                        out_gap      <= is_gap_first;

                        if (is_gap_first) begin
                            gap_err_cnt <= gap_err_cnt + 32'd1;
                        end

                        exp_seq <= in_seq + {{(SEQ_W-16){1'b0}}, in_seq_step};
                        has_seq <= 1'b1;
                    end
                end else if (!drop_cur_msg) begin
                    out_valid <= 1'b1;
                    out_data  <= in_data;
                    out_seq   <= in_seq;
                    out_gap   <= 1'b0;
                end
            end
        end
    end

endmodule