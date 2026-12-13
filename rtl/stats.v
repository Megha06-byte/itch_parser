module stats #(
    parameter CNT_W = 64
) (
    input  wire             clk,
    input  wire             rst_n,

    // Ingress event (e.g., first byte / packet entry into parser)
    input  wire             pkt_start_fire,

    // Downstream handshake & decode events
    input  wire             out_valid,
    input  wire             out_ready,
    input  wire             msg_decoded_fire,
    input  wire             seq_gap_pulse,
    input  wire             len_err_pulse,
    input  wire             unk_type_err_pulse,

    // Telemetry counters
    output reg  [CNT_W-1:0] cycle_cnt,
    output reg  [CNT_W-1:0] stall_cnt,
    output reg  [CNT_W-1:0] msg_cnt,
    output reg  [CNT_W-1:0] gap_cnt,
    output reg  [CNT_W-1:0] err_cnt,
    output reg  [31:0]      last_latency_cycles,
    output reg  [31:0]      max_latency_cycles
);

    reg [31:0]  entry_cycle;
    reg         in_flight;

    wire        out_fire;
    wire        out_stalled;
    wire [31:0] cur_latency;

    assign out_fire    = out_valid && out_ready;
    assign out_stalled = out_valid && (~out_ready);
    assign cur_latency = cycle_cnt[31:0] - entry_cycle;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            cycle_cnt          <= {CNT_W{1'b0}};
            stall_cnt          <= {CNT_W{1'b0}};
            msg_cnt            <= {CNT_W{1'b0}};
            gap_cnt            <= {CNT_W{1'b0}};
            err_cnt            <= {CNT_W{1'b0}};
            last_latency_cycles <= 32'd0;
            max_latency_cycles  <= 32'd0;
            entry_cycle        <= 32'd0;
            in_flight          <= 1'b0;
        end else begin
            cycle_cnt <= cycle_cnt + 1'b1;

            if (out_stalled) begin
                stall_cnt <= stall_cnt + 1'b1;
            end

            if (pkt_start_fire && !in_flight) begin
                entry_cycle <= cycle_cnt[31:0];
                in_flight   <= 1'b1;
            end

            if (msg_decoded_fire || out_fire) begin
                msg_cnt <= msg_cnt + 1'b1;
                if (in_flight) begin
                    last_latency_cycles <= cur_latency;
                    if (cur_latency > max_latency_cycles) begin
                        max_latency_cycles <= cur_latency;
                    end
                    in_flight <= 1'b0;
                end
            end

            if (seq_gap_pulse) begin
                gap_cnt <= gap_cnt + 1'b1;
            end

            if (len_err_pulse || unk_type_err_pulse) begin
                err_cnt <= err_cnt + 1'b1;
            end
        end
    end

endmodule