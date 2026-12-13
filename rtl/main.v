module main #(
    parameter FIFO_DEPTH  = 64,
    parameter FIFO_ADDR_W = 6,
    parameter LANE_DATA_W = 64,
    parameter LANE_KEEP_W = LANE_DATA_W / 8
) (
    input  wire                     clk,
    input  wire                     rst_n,

    // Feed A ingress (MoldUDP64 byte + packet metadata)
    input  wire                     a_in_valid,
    output wire                     a_in_ready,
    input  wire [7:0]               a_in_byte,
    input  wire                     a_in_pkt_start,
    input  wire [63:0]              a_in_seq,
    input  wire [15:0]              a_in_msg_cnt,

    // Feed B ingress (MoldUDP64 byte + packet metadata)
    input  wire                     b_in_valid,
    output wire                     b_in_ready,
    input  wire [7:0]               b_in_byte,
    input  wire                     b_in_pkt_start,
    input  wire [63:0]              b_in_seq,
    input  wire [15:0]              b_in_msg_cnt,

    // Framed AXI4-Stream-style beat egress (tap/debug or downstream bus)
    output wire                     frame_out_valid,
    input  wire                     frame_out_ready,
    output wire [LANE_DATA_W-1:0]   frame_out_data,
    output wire [LANE_KEEP_W-1:0]   frame_out_keep,
    output wire                     frame_out_last,

    // Decoded ITCH 5.0 message egress
    output wire                     dec_out_valid,
    input  wire                     dec_out_ready,
    output wire [7:0]               msg_type,
    output wire [15:0]              stock_locate,
    output wire [15:0]              tracking_num,
    output wire [47:0]              timestamp,
    output wire [63:0]              order_ref,
    output wire [63:0]              new_order_ref,
    output wire [7:0]               side,
    output wire [31:0]              shares,
    output wire [31:0]              price,
    output wire [15:0]              msg_len_out,
    output wire                     len_err,
    output wire                     unk_type_err,
    output wire                     seq_gap_out,

    // Telemetry & latency counters
    output wire [63:0]              mon_cycle_cnt,
    output wire [63:0]              mon_stall_cnt,
    output wire [63:0]              mon_msg_cnt,
    output wire [63:0]              mon_gap_cnt,
    output wire [63:0]              mon_err_cnt,
    output wire [31:0]              mon_last_lat_cycles,
    output wire [31:0]              mon_max_lat_cycles
);

    // Pack per-byte ingress metadata into FWFT FIFO:
    // [88]    : pkt_start
    // [87:24] : seq (64b)
    // [23:8]  : msg_cnt (16b)
    // [7:0]   : byte (8b)
    localparam integer META_W     = 89;
    localparam integer MSG_BYTE_W = 26;

    wire [META_W-1:0] a_fifo_wr_data;
    wire [META_W-1:0] a_fifo_dout;
    wire              a_fifo_full;
    wire              a_fifo_empty;
    wire              a_fifo_dout_valid;
    wire              a_fifo_rd_en;

    wire [META_W-1:0] b_fifo_wr_data;
    wire [META_W-1:0] b_fifo_dout;
    wire              b_fifo_full;
    wire              b_fifo_empty;
    wire              b_fifo_dout_valid;
    wire              b_fifo_rd_en;

    assign a_fifo_wr_data = {a_in_pkt_start, a_in_seq, a_in_msg_cnt, a_in_byte};
    assign b_fifo_wr_data = {b_in_pkt_start, b_in_seq, b_in_msg_cnt, b_in_byte};

    assign a_in_ready = (~a_fifo_full) | a_fifo_rd_en;
    assign b_in_ready = (~b_fifo_full) | b_fifo_rd_en;

    fwft_fifo #(
        .WIDTH  (META_W),
        .DEPTH  (FIFO_DEPTH),
        .ADDR_W (FIFO_ADDR_W)
    ) u_fifo_a (
        .clk          (clk),
        .rst_n        (rst_n),
        .wr_en        (a_in_valid),
        .wr_data      (a_fifo_wr_data),
        .full         (a_fifo_full),
        .almost_full  (),
        .rd_en        (a_fifo_rd_en),
        .dout_valid   (a_fifo_dout_valid),
        .dout         (a_fifo_dout),
        .empty        (a_fifo_empty),
        .almost_empty ()
    );

    fwft_fifo #(
        .WIDTH  (META_W),
        .DEPTH  (FIFO_DEPTH),
        .ADDR_W (FIFO_ADDR_W)
    ) u_fifo_b (
        .clk          (clk),
        .rst_n        (rst_n),
        .wr_en        (b_in_valid),
        .wr_data      (b_fifo_wr_data),
        .full         (b_fifo_full),
        .almost_full  (),
        .rd_en        (b_fifo_rd_en),
        .dout_valid   (b_fifo_dout_valid),
        .dout         (b_fifo_dout),
        .empty        (b_fifo_empty),
        .almost_empty ()
    );

    // 1. Arbitrate between Feed A and Feed B FWFT FIFOs
    wire              arb_out_valid;
    wire              arb_out_ready;
    wire [META_W-1:0] arb_out_data;
    wire              arb_out_from_b;
    wire [63:0]       dedup_exp_seq;
    wire              dedup_has_seq;

    ab_arbiter #(
        .WIDTH         (META_W),
        .SEQ_W         (64),
        .SEQ_LSB       (24),
        .PKT_START_BIT (88)
    ) u_ab_arb (
        .clk        (clk),
        .rst_n      (rst_n),
        .has_seq    (dedup_has_seq),
        .exp_seq    (dedup_exp_seq),
        .a_valid    (a_fifo_dout_valid),
        .a_ready    (a_fifo_rd_en),
        .a_data     (a_fifo_dout),
        .b_valid    (b_fifo_dout_valid),
        .b_ready    (b_fifo_rd_en),
        .b_data     (b_fifo_dout),
        .out_valid  (arb_out_valid),
        .out_ready  (arb_out_ready),
        .out_data   (arb_out_data),
        .out_from_b (arb_out_from_b)
    );

    // 2. Unwrap MoldUDP64 header & length prefixes into ITCH message bytes
    wire              unw_out_valid;
    wire              unw_out_ready;
    wire [7:0]        unw_out_byte;
    wire              unw_msg_first;
    wire              unw_msg_last;
    wire [15:0]       unw_msg_len;
    wire [63:0]       unw_pkt_seq;
    wire [63:0]       unw_msg_seq;
    wire              unw_seq_gap;

    mold_unwrap #(
        .SEQ_W (64)
    ) u_mold_unwrap (
        .clk         (clk),
        .rst_n       (rst_n),
        .in_valid    (arb_out_valid),
        .in_ready    (arb_out_ready),
        .in_byte     (arb_out_data[7:0]),
        .out_valid   (unw_out_valid),
        .out_ready   (unw_out_ready),
        .out_byte    (unw_out_byte),
        .msg_first   (unw_msg_first),
        .msg_last    (unw_msg_last),
        .msg_len_out (unw_msg_len),
        .pkt_seq     (unw_pkt_seq),
        .msg_seq     (unw_msg_seq),
        .seq_gap     (unw_seq_gap)
    );

    // 3. Deduplicate on unwrapped ITCH message sequence (step = 1 per message)
    // Pack {msg_first, msg_last, msg_len[15:0], byte[7:0]} -> 26 bits
    wire [MSG_BYTE_W-1:0] dedup_in_packed;
    wire                  dedup_out_valid;
    wire                  dedup_out_ready;
    wire [MSG_BYTE_W-1:0] dedup_out_packed;
    wire [63:0]           dedup_out_seq;
    wire                  dedup_out_gap;

    assign dedup_in_packed = {unw_msg_first, unw_msg_last, unw_msg_len, unw_out_byte};

    seq_dedup #(
        .WIDTH (MSG_BYTE_W),
        .SEQ_W (64)
    ) u_seq_dedup (
        .clk          (clk),
        .rst_n        (rst_n),
        .in_valid     (unw_out_valid),
        .in_ready     (unw_out_ready),
        .in_data      (dedup_in_packed),
        .in_seq       (unw_msg_seq),
        .in_seq_step  (16'd1),
        .in_eval_seq  (unw_msg_first),
        .out_valid    (dedup_out_valid),
        .out_ready    (dedup_out_ready),
        .out_data     (dedup_out_packed),
        .out_seq      (dedup_out_seq),
        .out_gap      (dedup_out_gap),
        .dup_drop_cnt (),
        .gap_err_cnt  (),
        .exp_seq      (dedup_exp_seq),
        .has_seq      (dedup_has_seq)
    );

    assign seq_gap_out = unw_seq_gap | dedup_out_gap;

    // 4. Registered-ready 2-entry skid buffer before downstream fork
    wire                  skid_out_valid;
    wire                  skid_out_ready;
    wire [MSG_BYTE_W:0]   skid_in_packed;
    wire [MSG_BYTE_W:0]   skid_out_packed;

    assign skid_in_packed = {dedup_out_gap, dedup_out_packed};

    skid_buffer #(
        .WIDTH (MSG_BYTE_W + 1)
    ) u_skid_pre_fork (
        .clk       (clk),
        .rst_n     (rst_n),
        .in_valid  (dedup_out_valid),
        .in_ready  (dedup_out_ready),
        .in_data   (skid_in_packed),
        .out_valid (skid_out_valid),
        .out_ready (skid_out_ready),
        .out_data  (skid_out_packed)
    );

    wire        fork_byte_valid;
    wire        fork_byte_ready;
    wire [7:0]  fork_byte;
    wire        fork_msg_first;
    wire        fork_msg_last;
    wire [15:0] fork_msg_len;

    assign fork_byte_valid = skid_out_valid;
    assign skid_out_ready  = fork_byte_ready;
    assign fork_byte       = skid_out_packed[7:0];
    assign fork_msg_len    = skid_out_packed[23:8];
    assign fork_msg_last   = skid_out_packed[24];
    assign fork_msg_first  = skid_out_packed[25];

    // 5. Fork ITCH message byte stream to both lane_framer and itch_decode
    wire        framer_in_ready;
    wire        dec_in_ready;
    wire        framer_in_valid;
    wire        dec_in_valid;
    wire [15:0] framer_msg_len_unused;

    assign fork_byte_ready = framer_in_ready && dec_in_ready;
    assign framer_in_valid = fork_byte_valid && dec_in_ready;
    assign dec_in_valid    = fork_byte_valid && framer_in_ready;

    lane_framer #(
        .DATA_W (LANE_DATA_W),
        .KEEP_W (LANE_KEEP_W)
    ) u_lane_framer (
        .clk         (clk),
        .rst_n       (rst_n),
        .in_valid    (framer_in_valid),
        .in_ready    (framer_in_ready),
        .in_byte     (fork_byte),
        .in_msg_first(fork_msg_first),
        .in_msg_last (fork_msg_last),
        .in_msg_len  (fork_msg_len),
        .out_valid   (frame_out_valid),
        .out_ready   (frame_out_ready),
        .out_data    (frame_out_data),
        .out_keep    (frame_out_keep),
        .out_last    (frame_out_last),
        .out_msg_len (framer_msg_len_unused)
    );

    itch_decode u_itch_dec (
        .clk          (clk),
        .rst_n        (rst_n),
        .in_valid     (dec_in_valid),
        .in_ready     (dec_in_ready),
        .in_byte      (fork_byte),
        .in_msg_first (fork_msg_first),
        .in_msg_last  (fork_msg_last),
        .in_msg_len   (fork_msg_len),
        .out_valid    (dec_out_valid),
        .out_ready    (dec_out_ready),
        .msg_type     (msg_type),
        .stock_locate (stock_locate),
        .tracking_num (tracking_num),
        .timestamp    (timestamp),
        .order_ref    (order_ref),
        .new_order_ref(new_order_ref),
        .side         (side),
        .shares       (shares),
        .price        (price),
        .msg_len_out  (msg_len_out),
        .len_err      (len_err),
        .unk_type_err (unk_type_err)
    );

    // 6. Telemetry & latency monitor (single-cycle strobes on handshake fire)
    wire pkt_entry_fire;
    wire dec_fire;
    wire gap_event_pulse;
    wire len_err_event;
    wire unk_err_event;
    wire _unused_misc;

    assign pkt_entry_fire  = (a_in_valid && a_in_ready && a_in_pkt_start) ||
                             (b_in_valid && b_in_ready && b_in_pkt_start);
    assign dec_fire        = dec_out_valid && dec_out_ready;
    assign gap_event_pulse = dedup_out_valid && dedup_out_ready && dedup_out_gap;
    assign len_err_event   = dec_fire && len_err;
    assign unk_err_event   = dec_fire && unk_type_err;

    assign _unused_misc    = arb_out_from_b ^ (^unw_pkt_seq) ^ (^dedup_out_seq) ^
                             a_fifo_empty ^ b_fifo_empty ^ skid_out_packed[MSG_BYTE_W];

    stats #(
        .CNT_W (64)
    ) u_stats (
        .clk                (clk),
        .rst_n              (rst_n),
        .pkt_start_fire     (pkt_entry_fire),
        .out_valid          (dec_out_valid),
        .out_ready          (dec_out_ready),
        .msg_decoded_fire   (dec_fire),
        .seq_gap_pulse      (gap_event_pulse),
        .len_err_pulse      (len_err_event),
        .unk_type_err_pulse (unk_err_event),
        .cycle_cnt          (mon_cycle_cnt),
        .stall_cnt          (mon_stall_cnt),
        .msg_cnt            (mon_msg_cnt),
        .gap_cnt            (mon_gap_cnt),
        .err_cnt            (mon_err_cnt),
        .last_latency_cycles(mon_last_lat_cycles),
        .max_latency_cycles (mon_max_lat_cycles)
    );

endmodule