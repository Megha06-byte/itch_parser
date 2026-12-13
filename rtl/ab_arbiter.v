module ab_arbiter #(
    parameter WIDTH = 72
) (
    input  wire             clk,
    input  wire             rst_n,

    // Feed A ingress
    input  wire             a_valid,
    output wire             a_ready,
    input  wire [WIDTH-1:0] a_data,

    // Feed B ingress
    input  wire             b_valid,
    output wire             b_ready,
    input  wire [WIDTH-1:0] b_data,

    // Arbitrated egress
    output reg              out_valid,
    input  wire             out_ready,
    output reg  [WIDTH-1:0] out_data,
    output reg              out_from_b
);

    localparam SEL_A = 1'b0;
    localparam SEL_B = 1'b1;

    reg        sel;
    reg        locked;
    reg        take_a;
    reg        take_b;
    wire       can_push;

    assign can_push = (~out_valid) | out_ready;

    // Ready depends only on downstream availability and lock/arbitration state, not on *_valid
    assign a_ready  = can_push && (!locked || (sel == SEL_A) || !b_valid);
    assign b_ready  = can_push && (!locked || (sel == SEL_B) || !a_valid);

    always @(*) begin
        take_a = 1'b0;
        take_b = 1'b0;

        if (can_push) begin
            if (locked) begin
                if ((sel == SEL_A) && a_valid && a_ready) begin
                    take_a = 1'b1;
                end else if ((sel == SEL_B) && b_valid && b_ready) begin
                    take_b = 1'b1;
                end else if (a_valid && a_ready) begin
                    take_a = 1'b1;
                end else if (b_valid && b_ready) begin
                    take_b = 1'b1;
                end
            end else begin
                if (a_valid && a_ready) begin
                    take_a = 1'b1;
                end else if (b_valid && b_ready) begin
                    take_b = 1'b1;
                end
            end
        end
    end

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            sel        <= SEL_A;
            locked     <= 1'b0;
            out_valid  <= 1'b0;
            out_data   <= {WIDTH{1'b0}};
            out_from_b <= 1'b0;
        end else if (can_push) begin
            if (take_a) begin
                out_valid  <= 1'b1;
                out_data   <= a_data;
                out_from_b <= 1'b0;
                sel        <= SEL_A;
                locked     <= 1'b1;
            end else if (take_b) begin
                out_valid  <= 1'b1;
                out_data   <= b_data;
                out_from_b <= 1'b1;
                sel        <= SEL_B;
                locked     <= 1'b1;
            end else begin
                out_valid  <= 1'b0;
                locked     <= 1'b0;
            end
        end
    end

endmodule