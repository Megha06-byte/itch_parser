module itch_decode (
    input  wire         clk,
    input  wire         rst_n,

    // Byte-level ITCH message ingress
    input  wire         in_valid,
    output wire         in_ready,
    input  wire [7:0]   in_byte,
    input  wire         in_msg_first,
    input  wire         in_msg_last,
    input  wire [15:0]  in_msg_len,

    // Decoded ITCH message egress
    output reg          out_valid,
    input  wire         out_ready,
    output reg  [7:0]   msg_type,
    output reg  [15:0]  stock_locate,
    output reg  [15:0]  tracking_num,
    output reg  [47:0]  timestamp,
    output reg  [63:0]  order_ref,
    output reg  [63:0]  new_order_ref,
    output reg  [7:0]   side,
    output reg  [31:0]  shares,
    output reg  [31:0]  price,
    output reg  [15:0]  msg_len_out,
    output reg          len_err,
    output reg          unk_type_err
);

    // ITCH 5.0 ASCII message types
    localparam [7:0] MSG_ADD_NO_MPID  = 8'h41; // 'A' (36 bytes)
    localparam [7:0] MSG_ADD_MPID     = 8'h46; // 'F' (40 bytes)
    localparam [7:0] MSG_EXEC_ORDER   = 8'h45; // 'E' (31 bytes)
    localparam [7:0] MSG_EXEC_PRICE   = 8'h43; // 'C' (36 bytes)
    localparam [7:0] MSG_CXL_ORDER    = 8'h58; // 'X' (23 bytes)
    localparam [7:0] MSG_DEL_ORDER    = 8'h44; // 'D' (19 bytes)
    localparam [7:0] MSG_RPL_ORDER    = 8'h55; // 'U' (35 bytes)
    localparam [7:0] MSG_TRADE_NON_CR = 8'h50; // 'P' (44 bytes)

    reg [7:0]   buf_mem [0:47];
    reg [5:0]   byte_idx;
    reg [15:0]  latched_len;

    wire        can_push;
    wire        fire_in;
    wire [5:0]  cur_idx;
    wire [7:0]  eff_type;
    wire [15:0] eff_len;
    reg         exp_len_match;
    reg         known_type;

    assign can_push = (~out_valid) | out_ready;
    assign in_ready = can_push;
    assign fire_in  = in_valid && in_ready;

    assign cur_idx  = in_msg_first ? 6'd0 : byte_idx;
    assign eff_type = (cur_idx == 6'd0) ? in_byte : buf_mem[0];
    assign eff_len  = in_msg_first ? in_msg_len : latched_len;

    function [7:0] rd_byte;
        input [5:0] idx;
        input [5:0] write_idx;
        input [7:0] write_val;
        begin
            if (idx == write_idx) begin
                rd_byte = write_val;
            end else if (idx < 6'd48) begin
                rd_byte = buf_mem[idx];
            end else begin
                rd_byte = 8'd0;
            end
        end
    endfunction

    always @(*) begin
        exp_len_match = 1'b0;
        known_type    = 1'b0;

        case (eff_type)
            MSG_ADD_NO_MPID: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd36);
            end
            MSG_ADD_MPID: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd40);
            end
            MSG_EXEC_ORDER: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd31);
            end
            MSG_EXEC_PRICE: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd36);
            end
            MSG_CXL_ORDER: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd23);
            end
            MSG_DEL_ORDER: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd19);
            end
            MSG_RPL_ORDER: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd35);
            end
            MSG_TRADE_NON_CR: begin
                known_type    = 1'b1;
                exp_len_match = (eff_len == 16'd44);
            end
            default: begin
                known_type    = 1'b0;
                exp_len_match = 1'b0;
            end
        endcase
    end

    integer k;
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            byte_idx      <= 6'd0;
            latched_len   <= 16'd0;
            out_valid     <= 1'b0;
            msg_type      <= 8'd0;
            stock_locate  <= 16'd0;
            tracking_num  <= 16'd0;
            timestamp     <= 48'd0;
            order_ref     <= 64'd0;
            new_order_ref <= 64'd0;
            side          <= 8'd0;
            shares        <= 32'd0;
            price         <= 32'd0;
            msg_len_out   <= 16'd0;
            len_err       <= 1'b0;
            unk_type_err  <= 1'b0;

            for (k = 0; k < 48; k = k + 1) begin
                buf_mem[k] <= 8'd0;
            end
        end else begin
            if (out_valid && out_ready) begin
                out_valid    <= 1'b0;
                len_err      <= 1'b0;
                unk_type_err <= 1'b0;
            end

            if (fire_in) begin
                if (cur_idx < 6'd48) begin
                    buf_mem[cur_idx] <= in_byte;
                end

                if (in_msg_first && !in_msg_last) begin
                    latched_len <= in_msg_len;
                end

                if (in_msg_last) begin
                    out_valid    <= 1'b1;
                    msg_type     <= eff_type;
                    msg_len_out  <= eff_len;

                    stock_locate <= {rd_byte(6'd1, cur_idx, in_byte), rd_byte(6'd2, cur_idx, in_byte)};
                    tracking_num <= {rd_byte(6'd3, cur_idx, in_byte), rd_byte(6'd4, cur_idx, in_byte)};
                    timestamp    <= {rd_byte(6'd5,  cur_idx, in_byte), rd_byte(6'd6,  cur_idx, in_byte),
                                     rd_byte(6'd7,  cur_idx, in_byte), rd_byte(6'd8,  cur_idx, in_byte),
                                     rd_byte(6'd9,  cur_idx, in_byte), rd_byte(6'd10, cur_idx, in_byte)};
                    order_ref    <= {rd_byte(6'd11, cur_idx, in_byte), rd_byte(6'd12, cur_idx, in_byte),
                                     rd_byte(6'd13, cur_idx, in_byte), rd_byte(6'd14, cur_idx, in_byte),
                                     rd_byte(6'd15, cur_idx, in_byte), rd_byte(6'd16, cur_idx, in_byte),
                                     rd_byte(6'd17, cur_idx, in_byte), rd_byte(6'd18, cur_idx, in_byte)};

                    new_order_ref <= 64'd0;
                    side          <= 8'd0;
                    shares        <= 32'd0;
                    price         <= 32'd0;

                    if (eff_type == MSG_ADD_NO_MPID ||
                        eff_type == MSG_ADD_MPID    ||
                        eff_type == MSG_TRADE_NON_CR) begin
                        side   <= rd_byte(6'd19, cur_idx, in_byte);
                        shares <= {rd_byte(6'd20, cur_idx, in_byte), rd_byte(6'd21, cur_idx, in_byte),
                                   rd_byte(6'd22, cur_idx, in_byte), rd_byte(6'd23, cur_idx, in_byte)};
                        price  <= {rd_byte(6'd32, cur_idx, in_byte), rd_byte(6'd33, cur_idx, in_byte),
                                   rd_byte(6'd34, cur_idx, in_byte), rd_byte(6'd35, cur_idx, in_byte)};
                    end else if (eff_type == MSG_RPL_ORDER) begin
                        new_order_ref <= {rd_byte(6'd19, cur_idx, in_byte), rd_byte(6'd20, cur_idx, in_byte),
                                          rd_byte(6'd21, cur_idx, in_byte), rd_byte(6'd22, cur_idx, in_byte),
                                          rd_byte(6'd23, cur_idx, in_byte), rd_byte(6'd24, cur_idx, in_byte),
                                          rd_byte(6'd25, cur_idx, in_byte), rd_byte(6'd26, cur_idx, in_byte)};
                        shares        <= {rd_byte(6'd27, cur_idx, in_byte), rd_byte(6'd28, cur_idx, in_byte),
                                          rd_byte(6'd29, cur_idx, in_byte), rd_byte(6'd30, cur_idx, in_byte)};
                        price         <= {rd_byte(6'd31, cur_idx, in_byte), rd_byte(6'd32, cur_idx, in_byte),
                                          rd_byte(6'd33, cur_idx, in_byte), rd_byte(6'd34, cur_idx, in_byte)};
                    end else if (eff_type == MSG_EXEC_ORDER ||
                                 eff_type == MSG_EXEC_PRICE ||
                                 eff_type == MSG_CXL_ORDER) begin
                        shares <= {rd_byte(6'd19, cur_idx, in_byte), rd_byte(6'd20, cur_idx, in_byte),
                                   rd_byte(6'd21, cur_idx, in_byte), rd_byte(6'd22, cur_idx, in_byte)};
                    end

                    unk_type_err <= ~known_type;
                    len_err      <= known_type & (~exp_len_match);
                    byte_idx     <= 6'd0;
                    latched_len  <= 16'd0;
                end else begin
                    byte_idx <= cur_idx + 6'd1;
                end
            end
        end
    end

endmodule