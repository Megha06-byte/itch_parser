module skid_buffer #(
    parameter WIDTH = 34
) (
    input  wire             clk,
    input  wire             rst_n,

    // Ingress interface (upstream)
    input  wire             in_valid,
    output reg              in_ready,
    input  wire [WIDTH-1:0] in_data,

    // Egress interface (downstream)
    output reg              out_valid,
    input  wire             out_ready,
    output reg  [WIDTH-1:0] out_data
);

    reg [WIDTH-1:0] skid_data;
    reg             skid_valid;
    reg             in_ready_comb;

    wire            fire_in;
    wire            fire_out;

    assign fire_in  = in_valid && in_ready;
    assign fire_out = out_valid && out_ready;

    // Combinational next-cycle ready lookahead
    always @(*) begin
        in_ready_comb = ~skid_valid;
        if (fire_in) begin
            if (!out_valid || fire_out) begin
                in_ready_comb = 1'b1;
            end else begin
                in_ready_comb = 1'b0;
            end
        end else if (fire_out) begin
            in_ready_comb = 1'b1;
        end
    end

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            in_ready   <= 1'b1;
            out_valid  <= 1'b0;
            out_data   <= {WIDTH{1'b0}};
            skid_valid <= 1'b0;
            skid_data  <= {WIDTH{1'b0}};
        end else begin
            in_ready   <= in_ready_comb;
            skid_valid <= ~in_ready_comb;

            if (fire_in) begin
                if (!out_valid || fire_out) begin
                    out_valid <= 1'b1;
                    out_data  <= in_data;
                end else begin
                    skid_data <= in_data;
                end
            end else if (fire_out) begin
                if (skid_valid) begin
                    out_valid <= 1'b1;
                    out_data  <= skid_data;
                end else begin
                    out_valid <= 1'b0;
                end
            end
        end
    end

endmodule