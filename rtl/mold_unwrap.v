//mold_unwrap does not buffer the whole message and dump it out at the end. 
//It streams each payload byte out one cycle at a time as it arrives in ST_PAYLOAD, 
//using msg_first and msg_last to mark the boundaries

module mold_unwrap #(
    parameter SEQ_W = 64
) (
    input  wire               clk,
    input  wire               rst_n,

    // Byte-level ingress (after A/B arbitration)
    input  wire               in_valid,
    output wire               in_ready,
    input  wire [7:0]         in_byte,

    // Framed ITCH message byte egress
    output reg                out_valid,
    input  wire               out_ready,
    output reg  [7:0]         out_byte,
    output reg                msg_first,
    output reg                msg_last,
    output reg  [15:0]        msg_len_out,
    output reg  [SEQ_W-1:0]   pkt_seq,
    output reg  [SEQ_W-1:0]   msg_seq,
    output reg                seq_gap
);

    localparam [2:0] ST_HDR      = 3'd0; // 20-byte MoldUDP64 header
    localparam [2:0] ST_LEN_HI   = 3'd1; // 2-byte big-endian msg_len high byte
    localparam [2:0] ST_LEN_LO   = 3'd2; // 2-byte big-endian msg_len low byte
    localparam [2:0] ST_PAYLOAD  = 3'd3; // msg_len bytes of ITCH message

    reg [2:0]         state;
    reg [4:0]         hdr_cnt;
    reg [SEQ_W-1:0]   cur_seq;
    reg [SEQ_W-1:0]   exp_seq;
    reg               has_seq;
    reg               cur_gap;
    reg [15:0]        msg_cnt;
    reg [15:0]        msg_idx;
    reg [15:0]        cur_len;
    reg [15:0]        byte_rem;
    reg [7:0]         len_hi_reg;

    wire              can_accept;
    wire              fire_in;
    wire [SEQ_W-1:0]  next_seq_candidate;
    wire [15:0]       full_msg_cnt;
    wire [15:0]       decoded_len;
    wire [SEQ_W-1:0]  cur_msg_seq;

    assign can_accept         = (state != ST_PAYLOAD) || (~out_valid) || out_ready;
    assign in_ready           = can_accept;
    assign fire_in            = in_valid && in_ready;

    assign next_seq_candidate = {cur_seq[SEQ_W-9:0], in_byte};
    assign full_msg_cnt       = {msg_cnt[15:8], in_byte};
    assign decoded_len        = {len_hi_reg, in_byte};
    assign cur_msg_seq        = cur_seq + {{(SEQ_W-16){1'b0}}, msg_idx};

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state       <= ST_HDR;
            hdr_cnt     <= 5'd0;
            cur_seq     <= {SEQ_W{1'b0}};
            exp_seq     <= {SEQ_W{1'b0}};
            has_seq     <= 1'b0;
            cur_gap     <= 1'b0;
            msg_cnt     <= 16'd0;
            msg_idx     <= 16'd0;
            cur_len     <= 16'd0;
            byte_rem    <= 16'd0;
            len_hi_reg  <= 8'd0;

            out_valid   <= 1'b0;
            out_byte    <= 8'd0;
            msg_first   <= 1'b0;
            msg_last    <= 1'b0;
            msg_len_out <= 16'd0;
            pkt_seq     <= {SEQ_W{1'b0}};
            msg_seq     <= {SEQ_W{1'b0}};
            seq_gap     <= 1'b0;
        end else begin
            if (out_valid && out_ready) begin
                out_valid <= 1'b0;
                msg_first <= 1'b0;
                msg_last  <= 1'b0;
            end

            if (fire_in) begin
                case (state)
                    ST_HDR: begin
                        // Bytes 10..17: 8-byte big-endian Sequence Number
                        if (hdr_cnt >= 5'd10 && hdr_cnt <= 5'd17) begin
                            cur_seq <= next_seq_candidate;
                        end

                        // Byte 18: msg_cnt high byte
                        if (hdr_cnt == 5'd18) begin
                            msg_cnt[15:8] <= in_byte;
                        end

                        // Byte 19: msg_cnt low byte -> finalize packet seq & check gap
                        if (hdr_cnt == 5'd19) begin
                            msg_cnt <= full_msg_cnt;
                            msg_idx <= 16'd0;
                            hdr_cnt <= 5'd0;

                            if (!has_seq) begin
                                has_seq <= 1'b1;
                                cur_gap <= 1'b0;
                                if (full_msg_cnt != 16'd0) begin
                                    exp_seq <= cur_seq + {{(SEQ_W-16){1'b0}}, full_msg_cnt};
                                end else begin
                                    exp_seq <= cur_seq;
                                end
                            end else if (full_msg_cnt != 16'd0) begin
                                if (cur_seq > exp_seq) begin
                                    cur_gap <= 1'b1;
                                    exp_seq <= cur_seq + {{(SEQ_W-16){1'b0}}, full_msg_cnt};
                                end else begin
                                    cur_gap <= 1'b0;
                                    if (cur_seq == exp_seq) begin
                                        exp_seq <= cur_seq + {{(SEQ_W-16){1'b0}}, full_msg_cnt};
                                    end
                                end
                            end else begin
                                cur_gap <= 1'b0;
                            end

                            if (full_msg_cnt == 16'd0) begin
                                state <= ST_HDR;
                            end else begin
                                state <= ST_LEN_HI;
                            end
                        end else begin
                            hdr_cnt <= hdr_cnt + 5'd1;
                        end
                    end

                    ST_LEN_HI: begin
                        len_hi_reg <= in_byte;
                        state      <= ST_LEN_LO;
                    end

                    ST_LEN_LO: begin
                        cur_len     <= decoded_len;
                        byte_rem    <= decoded_len;
                        msg_len_out <= decoded_len;
                        pkt_seq     <= cur_seq;
                        msg_seq     <= cur_msg_seq;
                        seq_gap     <= cur_gap;

                        if (decoded_len == 16'd0) begin
                            msg_idx <= msg_idx + 16'd1;
                            if ((msg_idx + 16'd1) >= msg_cnt) begin
                                state <= ST_HDR;
                            end else begin
                                state <= ST_LEN_HI;
                            end
                        end else begin
                            state <= ST_PAYLOAD;
                        end
                    end

                    ST_PAYLOAD: begin
                        out_valid   <= 1'b1;
                        out_byte    <= in_byte;
                        msg_first   <= (byte_rem == cur_len);
                        msg_last    <= (byte_rem == 16'd1);
                        msg_len_out <= cur_len;
                        pkt_seq     <= cur_seq;
                        msg_seq     <= cur_msg_seq;
                        seq_gap     <= cur_gap;

                        if (byte_rem == 16'd1) begin
                            byte_rem <= 16'd0;
                            msg_idx  <= msg_idx + 16'd1;
                            if ((msg_idx + 16'd1) >= msg_cnt) begin
                                state <= ST_HDR;
                            end else begin
                                state <= ST_LEN_HI;
                            end
                        end else begin
                            byte_rem <= byte_rem - 16'd1;
                        end
                    end

                    default: begin
                        state <= ST_HDR;
                    end
                endcase
            end
        end
    end

endmodule