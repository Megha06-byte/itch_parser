module fwft_fifo #(
    parameter WIDTH       = 72,
    parameter DEPTH       = 16,
    parameter ADDR_W      = 4,
    parameter AFULL_THRES = 14,
    parameter AEMPT_THRES = 2
) (
    input  wire             clk,
    input  wire             rst_n,

    // Write / Ingress side
    input  wire             wr_en,
    input  wire [WIDTH-1:0] wr_data,
    output wire             full,
    output wire             almost_full,

    // Read / FWFT Egress side
    input  wire             rd_en,
    output wire             dout_valid,
    output wire [WIDTH-1:0] dout,
    output wire             empty,
    output wire             almost_empty
);

    reg [WIDTH-1:0] mem [0:DEPTH-1];
    reg [ADDR_W:0]  wr_ptr;
    reg [ADDR_W:0]  rd_ptr;

    wire [ADDR_W:0] count;
    wire            do_read;
    wire            do_write;

    assign count        = wr_ptr - rd_ptr;
    assign empty        = (count == {(ADDR_W+1){1'b0}});
    assign full         = (count == DEPTH[ADDR_W:0]);
    assign almost_full  = (count >= AFULL_THRES[ADDR_W:0]);
    assign almost_empty = (count <= AEMPT_THRES[ADDR_W:0]);

    assign dout_valid   = ~empty;
    assign dout         = mem[rd_ptr[ADDR_W-1:0]];

    assign do_read      = rd_en & (~empty);
    assign do_write     = wr_en & ((~full) | do_read);

    integer i;
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_ptr <= {(ADDR_W+1){1'b0}};
            rd_ptr <= {(ADDR_W+1){1'b0}};
            for (i = 0; i < DEPTH; i = i + 1) begin
                mem[i] <= {WIDTH{1'b0}};
            end
        end else begin
            if (do_write) begin
                mem[wr_ptr[ADDR_W-1:0]] <= wr_data;
                wr_ptr <= wr_ptr + 1'b1;
            end
            if (do_read) begin
                rd_ptr <= rd_ptr + 1'b1;
            end
        end
    end

endmodule