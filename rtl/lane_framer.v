module lane_framer #(
    parameter DATA_W = 64,
    parameter KEEP_W = DATA_W / 8
) (
    input  wire               clk,
    input  wire               rst_n,

    // Byte-stream ingress
    input  wire               in_valid,
    output wire               in_ready,
    input  wire [7:0]         in_byte,
    input  wire               in_msg_first,
    input  wire               in_msg_last,
    input  wire [15:0]        in_msg_len,

    // AXI4-Stream-style framed beat egress
    output reg                out_valid,
    input  wire               out_ready,
    output reg  [DATA_W-1:0]  out_data,
    output reg  [KEEP_W-1:0]  out_keep,
    output reg                out_last,
    output reg  [15:0]        out_msg_len
);

    reg [DATA_W-1:0]  lane_buf;
    reg [KEEP_W-1:0]  lane_keep;
    reg [31:0]        lane_cnt;
    reg [15:0]        latched_len;
    reg               has_msg_len;

    wire              can_push_out;
    wire              beat_full;
    wire              fire_in;
    wire [15:0]       active_len;

    assign can_push_out = (~out_valid) || out_ready;
    assign beat_full    = (lane_cnt == KEEP_W);
    assign in_ready     = (~beat_full) || can_push_out;
    assign fire_in      = in_valid && in_ready;
    assign active_len   = has_msg_len ? latched_len : in_msg_len;

    integer b;
    reg [DATA_W-1:0]  next_data;
    reg [KEEP_W-1:0]  next_keep;
    reg [31:0]        next_cnt;

    always @(*) begin
        next_data = lane_buf;
        next_keep = lane_keep;
        next_cnt  = lane_cnt;

        if (fire_in) begin
            if (beat_full) begin
                next_data      = {DATA_W{1'b0}};
                next_keep      = {KEEP_W{1'b0}};
                next_data[7:0] = in_byte;
                next_keep[0]   = 1'b1;
                next_cnt       = 32'd1;
            end else begin
                for (b = 0; b < KEEP_W; b = b + 1) begin
                    if (b == lane_cnt) begin
                        next_data[8*b +: 8] = in_byte;
                        next_keep[b]        = 1'b1;
                    end
                end
                next_cnt = lane_cnt + 32'd1;
            end
        end
    end

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            lane_buf    <= {DATA_W{1'b0}};
            lane_keep   <= {KEEP_W{1'b0}};
            lane_cnt    <= 32'd0;
            latched_len <= 16'd0;
            has_msg_len <= 1'b0;

            out_valid   <= 1'b0;
            out_data    <= {DATA_W{1'b0}};
            out_keep    <= {KEEP_W{1'b0}};
            out_last    <= 1'b0;
            out_msg_len <= 16'd0;
        end else begin
            if (out_valid && out_ready) begin
                out_valid <= 1'b0;
                out_last  <= 1'b0;
            end

            if (can_push_out) begin
                if (fire_in && ((next_cnt == KEEP_W) || in_msg_last)) begin
                    out_valid   <= 1'b1;
                    out_data    <= next_data;
                    out_keep    <= next_keep;
                    out_last    <= in_msg_last;
                    out_msg_len <= active_len;

                    lane_buf    <= {DATA_W{1'b0}};
                    lane_keep   <= {KEEP_W{1'b0}};
                    lane_cnt    <= 32'd0;
                    has_msg_len <= 1'b0;
                end else if ((!fire_in) && beat_full) begin
                    out_valid   <= 1'b1;
                    out_data    <= lane_buf;
                    out_keep    <= lane_keep;
                    out_last    <= 1'b0;
                    out_msg_len <= latched_len;

                    lane_buf    <= {DATA_W{1'b0}};
                    lane_keep   <= {KEEP_W{1'b0}};
                    lane_cnt    <= 32'd0;
                    has_msg_len <= 1'b0;
                end else if (fire_in) begin
                    lane_buf    <= next_data;
                    lane_keep   <= next_keep;
                    lane_cnt    <= next_cnt;
                    if (in_msg_first && !in_msg_last) begin
                        latched_len <= in_msg_len;
                        has_msg_len <= 1'b1;
                    end
                end
            end
        end
    end

endmodule