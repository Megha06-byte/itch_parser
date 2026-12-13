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
    reg               hold_flush;
    reg               hold_last;
    reg [15:0]        latched_len;
    reg               has_msg_len;

    wire              can_push_out;
    wire              beat_full;
    wire              fire_in;
    wire [15:0]       active_len;

    assign can_push_out = (~out_valid) || out_ready;
    assign beat_full    = (lane_cnt == KEEP_W);
    // Only accept a byte if we are not holding an unpushed beat waiting on output ready
    assign in_ready     = (~hold_flush) && ((~beat_full) || can_push_out);
    assign fire_in      = in_valid && in_ready;
    assign active_len   = has_msg_len ? latched_len : in_msg_len;

    integer b;
    reg [DATA_W-1:0]  next_data;
    reg [KEEP_W-1:0]  next_keep;
    reg [31:0]        next_cnt;
    reg               next_flush;

    always @(*) begin
        next_data  = lane_buf;
        next_keep  = lane_keep;
        next_cnt   = lane_cnt;
        next_flush = 1'b0;

        if (fire_in) begin
            if (beat_full) begin
                // Previous full beat is being pushed out this cycle; start fresh with in_byte
                next_data      = {DATA_W{1'b0}};
                next_keep      = {KEEP_W{1'b0}};
                next_data[7:0] = in_byte;
                next_keep[0]   = 1'b1;
                next_cnt       = 32'd1;
                next_flush     = in_msg_last;
            end else begin
                for (b = 0; b < KEEP_W; b = b + 1) begin
                    if (b == lane_cnt) begin
                        next_data[8*b +: 8] = in_byte;
                        next_keep[b]        = 1'b1;
                    end
                end
                next_cnt   = lane_cnt + 32'd1;
                next_flush = (next_cnt == KEEP_W) || in_msg_last;
            end
        end
    end

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            lane_buf    <= {DATA_W{1'b0}};
            lane_keep   <= {KEEP_W{1'b0}};
            lane_cnt    <= 32'd0;
            hold_flush  <= 1'b0;
            hold_last   <= 1'b0;
            latched_len <= 16'd0;
            has_msg_len <= 1'b0;

            out_valid   <= 1'b0;
            out_data    <= {DATA_W{1'b0}};
            out_keep    <= {KEEP_W{1'b0}};
            out_last    <= 1'b0;
            out_msg_len <= 16'd0;
        end else begin
            // Clear out_valid when downstream consumes the current beat
            if (out_valid && out_ready) begin
                out_valid <= 1'b0;
                out_last  <= 1'b0;
            end

            // Case 1: A beat was already ready to flush (either full beat or msg_last)
            if (hold_flush) begin
                if (can_push_out) begin
                    out_valid   <= 1'b1;
                    out_data    <= lane_buf;
                    out_keep    <= lane_keep;
                    out_last    <= hold_last;
                    out_msg_len <= active_len;

                    lane_buf    <= {DATA_W{1'b0}};
                    lane_keep   <= {KEEP_W{1'b0}};
                    lane_cnt    <= 32'd0;
                    hold_flush  <= 1'b0;
                    hold_last   <= 1'b0;
                    has_msg_len <= 1'b0;
                end
            end
            // Case 2: Beat is full from earlier bytes and no new byte is firing into it
            else if (beat_full && !fire_in) begin
                if (can_push_out) begin
                    out_valid   <= 1'b1;
                    out_data    <= lane_buf;
                    out_keep    <= lane_keep;
                    out_last    <= 1'b0;
                    out_msg_len <= active_len;

                    lane_buf    <= {DATA_W{1'b0}};
                    lane_keep   <= {KEEP_W{1'b0}};
                    lane_cnt    <= 32'd0;
                    hold_last   <= 1'b0;
                    has_msg_len <= 1'b0;
                end else begin
                    hold_flush  <= 1'b1;
                    hold_last   <= 1'b0;
                end
            end
            // Case 3: New byte accepted this cycle
            else if (fire_in) begin
                if (beat_full && can_push_out) begin
                    // Push the completed 8-byte beat out, and buffer in_byte as lane 0 of the next beat
                    out_valid   <= 1'b1;
                    out_data    <= lane_buf;
                    out_keep    <= lane_keep;
                    out_last    <= 1'b0;
                    out_msg_len <= active_len;

                    lane_buf    <= next_data;
                    lane_keep   <= next_keep;
                    lane_cnt    <= next_cnt;
                    hold_flush  <= next_flush;
                    hold_last   <= in_msg_last;
                    if (in_msg_first && !in_msg_last) begin
                        latched_len <= in_msg_len;
                        has_msg_len <= 1'b1;
                    end else if (in_msg_last) begin
                        has_msg_len <= 1'b0;
                    end
                end else if (next_flush) begin
                    // Completed beat or partial beat ending on in_msg_last
                    if (can_push_out) begin
                        out_valid   <= 1'b1;
                        out_data    <= next_data;
                        out_keep    <= next_keep;
                        out_last    <= in_msg_last;
                        out_msg_len <= active_len;

                        lane_buf    <= {DATA_W{1'b0}};
                        lane_keep   <= {KEEP_W{1'b0}};
                        lane_cnt    <= 32'd0;
                        hold_flush  <= 1'b0;
                        hold_last   <= 1'b0;
                        has_msg_len <= 1'b0;
                    end else begin
                        // Downstream stalled: hold the assembled beat in lane_buf until can_push_out
                        lane_buf    <= next_data;
                        lane_keep   <= next_keep;
                        lane_cnt    <= next_cnt;
                        hold_flush  <= 1'b1;
                        hold_last   <= in_msg_last;
                        if (in_msg_first && !in_msg_last) begin
                            latched_len <= in_msg_len;
                            has_msg_len <= 1'b1;
                        end
                    end
                end else begin
                    // Partial mid-message beat: accumulate byte into lane_buf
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