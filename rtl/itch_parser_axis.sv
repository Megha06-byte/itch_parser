`timescale 1ns/1ps
// =============================================================================
// itch_parser_axis.sv
// NASDAQ TotalView-ITCH 5.0 decoder over MoldUDP64 - AXI4-Stream, DATA_W bits
//
// Input : MoldUDP64 packets, byte i of a beat on tdata[8*i +: 8], packets start
//         at lane 0, last beat partial via tkeep (low lanes).
// Output: one-cycle out_msg_valid pulse per order-book message, 2 clock edges
//         after the beat holding the message's last byte. One beat per cycle
//         (s_axis_tready is always 1).
//
// CASE-WISE FRAMING
//   Every ITCH 5.0 message type has a fixed size, so a message's extent is
//   known from its TYPE byte - no 16-bit length field to assemble and add.
//     * Per lane, in parallel: "if a type byte sits in lane i, that message
//       ends at lane i + LEN(type) - 1"  (a case lookup per lane).
//     * The beat-to-beat recurrence only SELECTS one of those precomputed
//       answers:  type byte at t  ->  end e = lend[t]  ->  next type at e + 3
//       (2-byte length field of the next message, then its type byte).
//   Stages:
//     P1 framing : recurrence above + header capture, all offsets relative to
//                  the current beat (small signed numbers).
//     P2 extract : byte routing into the message buffer and field decode,
//                  from P1's registered offsets.
//   The MoldUDP64 length fields are skipped (the type table is authoritative);
//   an unknown type byte is a framing error (rest of the packet is skipped).
//
// Decoded types: A F E C X D U P (others are framed and skipped).
// Price is the raw ITCH Price(4): 4 implied decimals (1293300 = $129.3300).
// =============================================================================
module itch_parser_axis #(
    parameter int DATA_W        = 64,   // 8 .. 128, multiple of 8
    parameter int MAX_MSG_BYTES = 48    // bytes buffered per message (>= 44)
) (
    input  logic                clk,
    input  logic                rst_n,

    // AXI4-Stream Slave Interface
    input  logic [DATA_W-1:0]   s_axis_tdata,
    input  logic [DATA_W/8-1:0] s_axis_tkeep,
    input  logic                s_axis_tvalid,
    output logic                s_axis_tready,
    input  logic                s_axis_tlast,

    // Decoded NASDAQ ITCH outputs (towards the order book)
    output logic        out_msg_valid,
    output logic [7:0]  out_msg_type,
    output logic [15:0] out_stock_locate,
    output logic [47:0] out_timestamp,        // ns since midnight
    output logic [63:0] out_order_ref_num,
    output logic [63:0] out_new_order_ref_num, // 'U' only
    output logic        out_buy_sell,         // 1 = Buy ('B'), A/F/P only
    output logic [31:0] out_shares,
    output logic [31:0] out_price,
    output logic [63:0] out_stock_ticker,     // A/F/P only (8 ASCII, space padded)
    output logic [63:0] out_match_num,        // E/C/P only
    output logic [63:0] out_seq_num,          // MoldUDP64 seq of this message

    // Framing events (every message, decoded or not) - for A/B de-duplication:
    // this beat completed messages out_ev_seq .. out_ev_seq + out_ev_n - 1;
    // out_msg_valid (if set) is the first of them (seq = out_ev_seq)
    output logic        out_ev_valid,
    output logic [63:0] out_ev_seq,
    output logic [1:0]  out_ev_n,

    // Status
    output logic [31:0] msg_count,            // messages emitted
    output logic [31:0] parse_err_count       // framing errors
);
    localparam int BYTES = DATA_W / 8;
    localparam int MB    = MAX_MSG_BYTES;
    localparam int LW    = (BYTES > 1) ? $clog2(BYTES) : 1;
    // shortest ITCH message is 12 B (+2 B length) -> at most 2 ends per 16-byte beat
    localparam int NE    = (BYTES >= 14) ? 2 : 1;
    localparam int NS    = 2 * NE + 1;              // steps per beat: read, end, read, ...

    initial begin
        if (DATA_W % 8 != 0 || BYTES > 16)
            $fatal(1, "itch_parser_axis: DATA_W must be a multiple of 8, <= 128");
    end

    assign s_axis_tready = 1'b1;
    wire beat = s_axis_tvalid;
    wire last = s_axis_tlast;

    // ITCH 5.0 message sizes by type (0 = unknown)
    function automatic logic [6:0] itch_len(input logic [7:0] t);
        case (t)
            "S": return 7'd12;  "R": return 7'd39;  "H": return 7'd25;  "Y": return 7'd20;
            "L": return 7'd26;  "V": return 7'd35;  "W": return 7'd12;  "K": return 7'd28;
            "J": return 7'd35;  "h": return 7'd21;  "A": return 7'd36;  "F": return 7'd40;
            "E": return 7'd31;  "C": return 7'd36;  "X": return 7'd23;  "D": return 7'd19;
            "U": return 7'd35;  "P": return 7'd44;  "Q": return 7'd40;  "B": return 7'd19;
            "I": return 7'd50;  "N": return 7'd20;  "O": return 7'd48;
            default: return 7'd0;
        endcase
    endfunction

    function automatic logic [7:0] lane_at(input logic [DATA_W-1:0] d, input logic [LW-1:0] sel);
        logic [7:0] b;
        b = d[7:0];
        for (int i = 1; i < BYTES; i++)
            if (sel == LW'(i)) b = d[8*i +: 8];
        return b;
    endfunction

    // =========================================================================
    // P1: framing
    // =========================================================================
    // per-lane lookup (parallel, data only): end lane if a type byte is in lane i
    logic signed [BYTES-1:0][9:0] lend;     // end lane (this beat) if type byte in lane i
    logic signed [BYTES-1:0][9:0] lendn;    // same, relative to the NEXT beat (constant per case)
    logic        [BYTES-1:0]      lknown;
    genvar gl;
    generate
        for (gl = 0; gl < BYTES; gl++) begin : g_lane
            wire [6:0] L = itch_len(s_axis_tdata[8*gl +: 8]);
            assign lknown[gl] = (L != 7'd0);
            assign lend[gl]   = 10'(gl) + 10'(L) - 10'd1;
            // i + LEN - 1 - BYTES folds into the case table: no adder in the loop
            assign lendn[gl]  = 10'(gl) + 10'(L) - 10'd1 - 10'(BYTES);
        end
    endgenerate

    // state, offsets relative to the start of the current beat
    logic signed [9:0] e_q;      // end of the open message (or of the header)
    logic signed [9:0] t_q;      // type byte of the open message / next pending one
    logic              open_q;   // a message (or the header) is open
    logic              hdr_q;    // the open "message" is the 20-byte header
    logic              bad_q;    // unknown type seen: skip to end of packet
    logic [15:0]       rem_q;    // messages whose type is still to be read
    logic [15:0]       pos_q;    // absolute packet offset of lane 0 (header capture only)
    logic [63:0]       seq_q;    // seq of the next message to end
    logic [15:0]       cnt_q;    // header message-count capture

    // header capture by absolute offset (off the recurrence)
    logic [63:0] seq_n;
    logic [15:0] cnt_n;
    logic [4:0]  nb;
    always_comb begin
        seq_n = seq_q;
        cnt_n = cnt_q;
        nb    = '0;
        for (int i = 0; i < BYTES; i++) begin
            if (s_axis_tkeep[i]) begin
                nb = 5'(i + 1);
                if (pos_q + 16'(i) >= 16'd10 && pos_q + 16'(i) <= 16'd17)
                    seq_n[8*(17 - (pos_q + 16'(i))) +: 8] = s_axis_tdata[8*i +: 8];
                if (pos_q + 16'(i) == 16'd18) cnt_n[15:8] = s_axis_tdata[8*i +: 8];
                if (pos_q + 16'(i) == 16'd19) cnt_n[7:0]  = s_axis_tdata[8*i +: 8];
            end
        end
    end
    // messages left to read: the header count while the header is open
    wire [15:0] rem_in = hdr_q ? cnt_n : rem_q;

    // the recurrence
    logic signed [9:0] e, t;          // end / type offsets after this beat (this-beat relative)
    logic signed [9:0] e_nx, t_nx;    // same, relative to the next beat
    logic              op, h, bd;
    logic [1:0]        nreads, nends;
    logic              endany;        // header or a message ended in this beat
    logic [NE-1:0]     okv;           // k-th message ending in this beat

    generate
    if (BYTES < 12) begin : g_simple
        // A message (>= 12 B) whose type arrives in a beat cannot end in that
        // beat, so per beat: maybe END the open message, then maybe READ one
        // type byte. The READ only selects a precomputed per-lane answer.
        wire              end_now = beat && open_q && (e_q < BYTES);
        wire signed [9:0] t_rd    = end_now ? (e_q + 10'sd3) : t_q;
        wire              can_rd  = beat && !bad_q && (end_now || !open_q) &&
                                    (t_rd >= 0) && (t_rd < BYTES);
        wire [LW-1:0]     ln      = t_rd[LW-1:0];
        wire              rd_ok   = can_rd && s_axis_tkeep[ln] && lknown[ln];
        wire              rd_bad  = can_rd && s_axis_tkeep[ln] && !lknown[ln];
        always_comb begin
            okv    = '0;
            okv[0] = end_now && !hdr_q;
            nends  = 2'(end_now && !hdr_q);
            endany = end_now;
            nreads = 2'(rd_ok || rd_bad);
            h      = hdr_q && !end_now;
            bd     = bad_q || rd_bad;
            op     = rd_ok || (open_q && !end_now);
            t      = t_rd;
            e      = rd_ok ? lend[ln] : e_q;
            e_nx   = rd_ok ? lendn[ln] : (e_q - 10'(BYTES));
            t_nx   = t_rd - 10'(BYTES);
        end
    end else begin : g_general
        // up to two message ends per beat: read -> end -> read -> end -> read
        always_comb begin
            e = e_q;  t = t_q;  op = open_q;  h = hdr_q;  bd = bad_q;
            nreads = '0;  nends = '0;  okv = '0;  endany = 1'b0;
            for (int s = 0; s < NS; s++) begin
                if ((s % 2) == 0) begin
                    if (beat && !op && !bd && t >= 0 && t < BYTES &&
                        s_axis_tkeep[t[LW-1:0]]) begin
                        if (lknown[t[LW-1:0]]) begin
                            e  = lend[t[LW-1:0]];
                            op = 1'b1;
                        end else begin
                            bd = 1'b1;
                        end
                        nreads = nreads + 2'd1;
                    end
                end else begin
                    if (beat && op && e < BYTES) begin
                        if (!h) begin
                            okv[nends[0]] = 1'b1;
                            nends = nends + 2'd1;
                        end
                        h  = 1'b0;
                        op = 1'b0;
                        endany = 1'b1;
                        t  = e + 10'sd3;
                    end
                end
            end
            e_nx = e - 10'(BYTES);
            t_nx = t - 10'(BYTES);
        end
    end
    endgenerate

    // byte offset (in this beat) of body byte 0 of the slot-0 message, and of
    // the message left open after this beat (both = their type byte)
    wire signed [9:0] d0_n = t_q;
    wire signed [9:0] dn_n = t;
    wire              pkt_err = beat && last && (op || bd || ((hdr_q ? cnt_n : rem_q) != 16'(nreads)));

    // late-select seq / remaining updates
    // A message never ends in a beat that carries header seq bytes (10..17):
    // the first message ends at byte >= 33. So increments run on the register.
    wire [63:0] seq_p1 = seq_q + 64'd1;
    wire [63:0] seq_p2 = seq_q + 64'd2;
    wire [15:0] rem_m1 = rem_in - 16'd1;
    wire [15:0] rem_m2 = rem_in - 16'd2;

    // ---------------- P1 -> P2 registers ----------------
    logic              r_v, r_ok0, r_pkterr;
    logic [DATA_W-1:0] r_data;
    logic [4:0]        r_nb;
    logic [63:0]       r_seq;
    logic [1:0]        r_nends;
    logic              r_endany;
    logic signed [9:0] r_d0, r_dn;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            e_q      <= 10'sd19;
            t_q      <= '0;
            open_q   <= 1'b1;
            hdr_q    <= 1'b1;
            bad_q    <= 1'b0;
            rem_q    <= '0;
            pos_q    <= '0;
            seq_q    <= '0;
            cnt_q    <= '0;
            r_v      <= 1'b0;
            r_ok0    <= 1'b0;
            r_pkterr <= 1'b0;
        end else begin
            r_v      <= beat;
            r_ok0    <= okv[0];
            r_pkterr <= pkt_err;
            if (beat) begin
                seq_q <= (nends == 2'd2) ? seq_p2 : (nends == 2'd1) ? seq_p1 : seq_n;
                cnt_q <= cnt_n;
                if (last) begin
                    e_q    <= 10'sd19;
                    t_q    <= '0;
                    open_q <= 1'b1;
                    hdr_q  <= 1'b1;
                    bad_q  <= 1'b0;
                    rem_q  <= '0;
                    pos_q  <= '0;
                end else begin
                    e_q    <= e_nx;
                    t_q    <= t_nx;
                    open_q <= op;
                    hdr_q  <= h;
                    bad_q  <= bd;
                    rem_q  <= (nreads == 2'd2) ? rem_m2 : (nreads == 2'd1) ? rem_m1 : rem_in;
                    pos_q  <= pos_q + 16'(BYTES);
                end
            end
        end
    end

    always_ff @(posedge clk) begin
        r_data  <= s_axis_tdata;
        r_nb    <= nb;
        r_seq   <= seq_n;
        r_nends <= nends;
        r_endany <= endany;
        r_d0    <= d0_n;
        r_dn    <= dn_n;
    end

    // =========================================================================
    // P2: byte routing + decode
    // =========================================================================
    logic [8*MB-1:0] buf_q;   // body of open message, byte j at [8*(MB-1-j) +: 8]
    logic [8*MB-1:0] dec_buf, nxt_buf;

    genvar gj;
    generate
        for (gj = 0; gj < MB; gj++) begin : g_byte
            localparam logic signed [9:0] JJ = gj;
            wire signed [9:0] nbs = $signed({5'd0, r_nb});
            wire signed [9:0] i0  = r_d0 + JJ;           // lane of body byte j
            wire signed [9:0] i1  = r_dn + JJ;
            wire in0 = (i0 >= 0) && (i0 < nbs);
            wire in1 = (i1 >= 0) && (i1 < nbs);
            wire [7:0] b0  = lane_at(r_data, i0[LW-1:0]);
            wire [7:0] b1  = lane_at(r_data, i1[LW-1:0]);
            wire [7:0] old = buf_q[8*(MB-1-gj) +: 8];
            // first message ending here (decode source): old bytes + this beat
            assign dec_buf[8*(MB-1-gj) +: 8] = in0 ? b0 : old;
            // message left open after this beat
            // (a new message starts after anything ends - header included)
            assign nxt_buf[8*(MB-1-gj) +: 8] = !r_endany ? (in0 ? b0 : old)
                                                         : (in1 ? b1 : 8'h00);
        end
    endgenerate

    // Big-endian field of n bytes (n <= 8) starting at message offset off
    function automatic logic [63:0] fld(input logic [8*MB-1:0] v,
                                        input int off, input int n);
        logic [8*MB-1:0] tt;
        tt = v >> (8 * (MB - off - n));
        return (n == 8) ? tt[63:0] : (tt[63:0] & ((64'd1 << (8 * n)) - 64'd1));
    endfunction

    wire [7:0] mtype   = dec_buf[8*MB-1 -: 8];
    wire       decoded = (mtype == "A") || (mtype == "F") || (mtype == "E") || (mtype == "C") ||
                         (mtype == "X") || (mtype == "D") || (mtype == "U") || (mtype == "P");
    wire       emit    = r_ok0 && decoded;

    logic err_r;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            buf_q           <= '0;
            parse_err_count <= '0;
            err_r           <= 1'b0;
        end else begin
            if (r_v) buf_q <= nxt_buf;
            err_r           <= r_v && r_pkterr;
            parse_err_count <= parse_err_count + 32'(err_r);
        end
    end

    // ---------------- decode & output register ----------------
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            out_msg_valid         <= 1'b0;
            out_msg_type          <= '0;
            out_stock_locate      <= '0;
            out_timestamp         <= '0;
            out_order_ref_num     <= '0;
            out_new_order_ref_num <= '0;
            out_buy_sell          <= 1'b0;
            out_shares            <= '0;
            out_price             <= '0;
            out_stock_ticker      <= '0;
            out_match_num         <= '0;
            out_seq_num           <= '0;
            msg_count             <= '0;
            out_ev_valid          <= 1'b0;
            out_ev_seq            <= '0;
            out_ev_n              <= '0;
        end else begin
            out_msg_valid <= emit;
            out_ev_valid  <= r_v && r_ok0;
            out_ev_seq    <= r_seq;
            out_ev_n      <= r_nends;
            msg_count     <= msg_count + 32'(out_msg_valid);

            if (emit) begin
                out_msg_type          <= mtype;
                out_stock_locate      <= fld(dec_buf, 1, 2);
                out_timestamp         <= fld(dec_buf, 5, 6);
                out_order_ref_num     <= fld(dec_buf, 11, 8);
                out_seq_num           <= r_seq;
                out_new_order_ref_num <= '0;
                out_buy_sell          <= 1'b0;
                out_shares            <= '0;
                out_price             <= '0;
                out_stock_ticker      <= '0;
                out_match_num         <= '0;

                case (mtype)
                    "A", "F", "P": begin
                        out_buy_sell     <= (fld(dec_buf, 19, 1) == "B");
                        out_shares       <= fld(dec_buf, 20, 4);
                        out_stock_ticker <= fld(dec_buf, 24, 8);
                        out_price        <= fld(dec_buf, 32, 4);
                        if (mtype == "P") out_match_num <= fld(dec_buf, 36, 8);
                    end
                    "E": begin
                        out_shares    <= fld(dec_buf, 19, 4);
                        out_match_num <= fld(dec_buf, 23, 8);
                    end
                    "C": begin
                        out_shares    <= fld(dec_buf, 19, 4);
                        out_match_num <= fld(dec_buf, 23, 8);
                        out_price     <= fld(dec_buf, 32, 4);
                    end
                    "X": begin
                        out_shares    <= fld(dec_buf, 19, 4);
                    end
                    "U": begin
                        out_new_order_ref_num <= fld(dec_buf, 19, 8);
                        out_shares            <= fld(dec_buf, 27, 4);
                        out_price             <= fld(dec_buf, 31, 4);
                    end
                    default: ;  // 'D': order ref only
                endcase
            end
        end
    end

endmodule
