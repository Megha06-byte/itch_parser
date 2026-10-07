`timescale 1ns/1ps
// =============================================================================
// arbiter_axis.sv
// A/B line arbiter for NASDAQ MoldUDP64 feeds - AXI4-Stream, DATA_W bits wide
//
// AXI4-Stream byte-lane convention: byte i of a beat is tdata[8*i +: 8]
// (lane 0 = first byte on the wire). Every packet starts at lane 0 of a new
// beat; only the last beat (tlast) may be partial, with tkeep = contiguous
// low lanes (e.g. 8'b0000_0111).
//
// Each feed carries identical MoldUDP64 packets:
//   [0:9]   Session        (10 B ASCII)
//   [10:17] Sequence Number (8 B, big-endian) = seq of the 1st message
//   [18:19] Message Count   (2 B, big-endian)
//   [20.. ] { MsgLen(2 B) , ITCH message(MsgLen B) } x MessageCount
//
// Policy ("first arrival wins"):
//   * seq == expected  -> forward that packet, expected <= seq + count
//   * seq <  expected  -> duplicate (already delivered by other feed) -> drop
//   * seq >  expected  -> gap: wait GAP_TIMEOUT cycles for the other feed to
//                         deliver the missing packet; if it doesn't (or both
//                         feeds are already past it) jump ahead, count a gap.
//   * count == 0 (heartbeat) or runt packets (< 20 B) -> drop
//
// The 20-byte header is store-and-forwarded (ceil(20/BYTES) beats), the rest
// of the packet is cut-through: beat 0 leaves on the edge after the header
// beat's descriptor is visible, so latency = header beats + 1 cycle.
// Consecutive in-sequence packets are forwarded back-to-back (no idle beat).
// =============================================================================

// -----------------------------------------------------------------------------
// Per-feed receiver: beat FIFO + MoldUDP64 header capture + descriptor FIFO
// -----------------------------------------------------------------------------
module mold_feed_rx #(
    parameter int DATA_W = 64,
    parameter int DEPTH  = 64,      // beat FIFO depth (power of 2)
    parameter int DDEPTH = 16       // packet descriptor FIFO depth (power of 2)
) (
    input  logic                clk,
    input  logic                rst_n,

    // AXI4-Stream slave (from the network)
    input  logic [DATA_W-1:0]   s_tdata,
    input  logic [DATA_W/8-1:0] s_tkeep,
    input  logic                s_tvalid,
    output logic                s_tready,
    input  logic                s_tlast,

    // Beat FIFO read side (first-word fall-through)
    output logic [DATA_W-1:0]   q_data,
    output logic [DATA_W/8-1:0] q_keep,
    output logic                q_last,
    output logic                q_valid,
    input  logic                q_pop,

    // Packet descriptor (one per packet, pushed once the 20-byte header is in)
    output logic                d_valid,
    output logic [63:0]         d_seq,
    output logic [15:0]         d_cnt,
    output logic                d_ok,      // 0 = runt packet (< 20 bytes)
    input  logic                d_pop
);
    localparam int BYTES = DATA_W / 8;
    localparam int AW    = $clog2(DEPTH);
    localparam int DAW   = $clog2(DDEPTH);
    localparam int QW    = DATA_W + BYTES + 1;

    // ---------------- beat FIFO ----------------
    logic [QW-1:0] mem [DEPTH];
    logic [AW:0]   wp, rp;
    wire  [AW:0]   used  = wp - rp;
    wire           full  = (used == DEPTH[AW:0]);

    // ---------------- descriptor FIFO ----------------
    logic [80:0]  dmem [DDEPTH];   // {ok, cnt[15:0], seq[63:0]}
    logic [DAW:0] dwp, drp;
    wire  [DAW:0] dused = dwp - drp;
    wire          dfull = (dused == DDEPTH[DAW:0]);

    assign s_tready = !full && !dfull;
    wire   wr       = s_tvalid && s_tready;

    assign q_valid = (wp != rp);
    assign {q_last, q_keep, q_data} = mem[rp[AW-1:0]];

    assign d_valid = (dwp != drp);
    assign {d_ok, d_cnt, d_seq} = dmem[drp[DAW-1:0]];

    // ---------------- header capture (per-lane, by byte offset) ----------------
    logic [15:0] pos;          // packet byte offset of this beat's lane 0 (saturating)
    logic [63:0] seq_q;
    logic [15:0] cnt_q;

    logic [63:0] seq_n;
    logic [15:0] cnt_n;
    logic [15:0] nbytes;
    always_comb begin
        seq_n  = seq_q;
        cnt_n  = cnt_q;
        nbytes = '0;
        for (int i = 0; i < BYTES; i++) begin
            if (s_tkeep[i]) begin
                nbytes = 16'(i + 1);
                if (pos + i >= 10 && pos + i <= 17)
                    seq_n[8*(17 - (pos + i)) +: 8] = s_tdata[8*i +: 8];
                if (pos + i == 18) cnt_n[15:8] = s_tdata[8*i +: 8];
                if (pos + i == 19) cnt_n[7:0]  = s_tdata[8*i +: 8];
            end
        end
    end

    wire hdr_done_now = (pos <= 16'd19) && (pos + nbytes > 16'd19);
    wire runt_now     = s_tlast && (pos + nbytes <= 16'd19);

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wp    <= '0;
            rp    <= '0;
            dwp   <= '0;
            drp   <= '0;
            pos   <= '0;
            seq_q <= '0;
            cnt_q <= '0;
        end else begin
            if (wr) begin
                mem[wp[AW-1:0]] <= {s_tlast, s_tkeep, s_tdata};
                wp    <= wp + 1'b1;
                seq_q <= seq_n;
                cnt_q <= cnt_n;

                if (hdr_done_now) begin
                    dmem[dwp[DAW-1:0]] <= {1'b1, cnt_n, seq_n};
                    dwp <= dwp + 1'b1;
                end else if (runt_now) begin
                    dmem[dwp[DAW-1:0]] <= {1'b0, 16'd0, 64'd0};
                    dwp <= dwp + 1'b1;
                end

                if (s_tlast)          pos <= '0;
                else if (pos < 16'd64) pos <= pos + 16'(BYTES);
            end

            if (q_pop && q_valid) rp  <= rp  + 1'b1;
            if (d_pop && d_valid) drp <= drp + 1'b1;
        end
    end
endmodule


// -----------------------------------------------------------------------------
// A/B arbiter
// -----------------------------------------------------------------------------
module arbiter_axis #(
    parameter int DATA_W      = 64,       // 8, 64 or 128 (any multiple of 8)
    parameter int FIFO_DEPTH  = 64,       // beats per feed
    parameter int GAP_TIMEOUT = 256       // cycles to wait for the other feed
) (
    input  logic                clk,
    input  logic                rst_n,

    // AXI4-Stream Slave Interface: Feed A
    input  logic [DATA_W-1:0]   s_axis_a_tdata,
    input  logic [DATA_W/8-1:0] s_axis_a_tkeep,
    input  logic                s_axis_a_tvalid,
    output logic                s_axis_a_tready,
    input  logic                s_axis_a_tlast,

    // AXI4-Stream Slave Interface: Feed B
    input  logic [DATA_W-1:0]   s_axis_b_tdata,
    input  logic [DATA_W/8-1:0] s_axis_b_tkeep,
    input  logic                s_axis_b_tvalid,
    output logic                s_axis_b_tready,
    input  logic                s_axis_b_tlast,

    // AXI4-Stream Master Interface: Arbitrated Output Stream (MoldUDP64 packets)
    output logic [DATA_W-1:0]   m_axis_tdata,
    output logic [DATA_W/8-1:0] m_axis_tkeep,
    output logic                m_axis_tvalid,
    input  logic                m_axis_tready,
    output logic                m_axis_tlast,

    // Status
    output logic [63:0] current_seq_num,   // seq of the packet being forwarded
    output logic [63:0] expected_seq_num,  // next seq we are waiting for
    output logic [31:0] gap_count,         // packets lost on BOTH feeds
    output logic [31:0] dup_drop_count     // duplicates discarded
);
    localparam int BYTES = DATA_W / 8;

    // ---------------- feed receivers ----------------
    logic [DATA_W-1:0] qa_data, qb_data;
    logic [BYTES-1:0]  qa_keep, qb_keep;
    logic        qa_last, qb_last, qa_valid, qb_valid, qa_pop, qb_pop;
    logic        da_valid, db_valid, da_ok, db_ok, da_pop, db_pop;
    logic [63:0] da_seq, db_seq;
    logic [15:0] da_cnt, db_cnt;

    mold_feed_rx #(.DATA_W(DATA_W), .DEPTH(FIFO_DEPTH)) u_rx_a (
        .clk, .rst_n,
        .s_tdata(s_axis_a_tdata), .s_tkeep(s_axis_a_tkeep), .s_tvalid(s_axis_a_tvalid),
        .s_tready(s_axis_a_tready), .s_tlast(s_axis_a_tlast),
        .q_data(qa_data), .q_keep(qa_keep), .q_last(qa_last), .q_valid(qa_valid), .q_pop(qa_pop),
        .d_valid(da_valid), .d_seq(da_seq), .d_cnt(da_cnt), .d_ok(da_ok), .d_pop(da_pop)
    );

    mold_feed_rx #(.DATA_W(DATA_W), .DEPTH(FIFO_DEPTH)) u_rx_b (
        .clk, .rst_n,
        .s_tdata(s_axis_b_tdata), .s_tkeep(s_axis_b_tkeep), .s_tvalid(s_axis_b_tvalid),
        .s_tready(s_axis_b_tready), .s_tlast(s_axis_b_tlast),
        .q_data(qb_data), .q_keep(qb_keep), .q_last(qb_last), .q_valid(qb_valid), .q_pop(qb_pop),
        .d_valid(db_valid), .d_seq(db_seq), .d_cnt(db_cnt), .d_ok(db_ok), .d_pop(db_pop)
    );

    // ---------------- arbitration ----------------
    typedef enum logic [1:0] { IDLE, FWD_A, FWD_B } state_t;
    state_t state;

    logic        drop_a, drop_b;         // discarding a packet on that feed
    logic [$clog2(GAP_TIMEOUT+1)-1:0] gap_timer;

    // A feed's head descriptor can be classified when that feed is not busy
    wire head_a = da_valid && !drop_a && (state != FWD_A);
    wire head_b = db_valid && !drop_b && (state != FWD_B);

    wire a_dup  = head_a && (!da_ok || da_cnt == 16'd0 || da_seq < expected_seq_num);
    wire b_dup  = head_b && (!db_ok || db_cnt == 16'd0 || db_seq < expected_seq_num);
    wire a_hit  = head_a && !a_dup && (da_seq == expected_seq_num);
    wire b_hit  = head_b && !b_dup && (db_seq == expected_seq_num);
    wire a_gap  = head_a && !a_dup && (da_seq >  expected_seq_num);
    wire b_gap  = head_b && !b_dup && (db_seq >  expected_seq_num);

    wire in_idle    = (state == IDLE);
    wire take_a     = in_idle && a_hit;
    wire take_b     = in_idle && !a_hit && b_hit;
    wire gap_expire = in_idle && !a_hit && !b_hit && (a_gap || b_gap) &&
                      ((a_gap && b_gap) || (gap_timer >= GAP_TIMEOUT));
    wire gap_take_a = gap_expire && a_gap && (!b_gap || da_seq <= db_seq);
    wire gap_take_b = gap_expire && !gap_take_a;

    // Output register enable (standard AXIS register slice)
    wire out_ce = !m_axis_tvalid || m_axis_tready;

    // Back-to-back chaining: while sending the last beat of a packet, if the
    // next in-sequence packet is already waiting (on either feed) switch to it
    // directly instead of spending an IDLE cycle.
    wire fwd_a_end = (state == FWD_A) && out_ce && qa_valid && qa_last;
    wire fwd_b_end = (state == FWD_B) && out_ce && qb_valid && qb_last;
    // next descriptor on the feed being forwarded (not classified by head_x)
    wire nxt_a_hit = da_valid && da_ok && da_cnt != 16'd0 && da_seq == expected_seq_num;
    wire nxt_b_hit = db_valid && db_ok && db_cnt != 16'd0 && db_seq == expected_seq_num;
    wire chain_aa  = fwd_a_end && nxt_a_hit;
    wire chain_ab  = fwd_a_end && !nxt_a_hit && b_hit;
    wire chain_bb  = fwd_b_end && nxt_b_hit;
    wire chain_ba  = fwd_b_end && !nxt_b_hit && a_hit;

    wire start_a   = take_a || gap_take_a;      // IDLE -> FWD_A
    wire start_b   = take_b || gap_take_b;      // IDLE -> FWD_B

    assign da_pop = a_dup || start_a || chain_aa || chain_ba;
    assign db_pop = b_dup || start_b || chain_bb || chain_ab;

    // Beat 0 is forwarded on the same edge the packet is selected (no extra
    // cycle); afterwards one beat per cycle while the output can accept.
    assign qa_pop = drop_a ? qa_valid :
                    (((state == FWD_A) || start_a) && out_ce && qa_valid);
    assign qb_pop = drop_b ? qb_valid :
                    (((state == FWD_B) || start_b) && out_ce && qb_valid);

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state            <= IDLE;
            drop_a           <= 1'b0;
            drop_b           <= 1'b0;
            gap_timer        <= '0;
            expected_seq_num <= 64'd1;
            current_seq_num  <= 64'd0;
            gap_count        <= '0;
            dup_drop_count   <= '0;
            m_axis_tvalid    <= 1'b0;
            m_axis_tdata     <= '0;
            m_axis_tkeep     <= '0;
            m_axis_tlast     <= 1'b0;
        end else begin
            // ---- duplicate discard (independent per feed) ----
            if (a_dup) drop_a <= 1'b1;
            else if (drop_a && qa_valid && qa_last) drop_a <= 1'b0;

            if (b_dup) drop_b <= 1'b1;
            else if (drop_b && qb_valid && qb_last) drop_b <= 1'b0;

            dup_drop_count <= dup_drop_count + 32'(a_dup) + 32'(b_dup);

            // ---- gap timer ----
            if (in_idle && !a_hit && !b_hit && (a_gap || b_gap) && !gap_expire)
                gap_timer <= gap_timer + 1'b1;
            else
                gap_timer <= '0;

            // ---- FSM ----
            case (state)
                IDLE: begin
                    if (out_ce) m_axis_tvalid <= 1'b0;

                    if (start_a) begin
                        current_seq_num  <= da_seq;
                        expected_seq_num <= da_seq + 64'(da_cnt);
                        if (out_ce && qa_valid) begin           // beat 0 now
                            m_axis_tvalid <= 1'b1;
                            m_axis_tdata  <= qa_data;
                            m_axis_tkeep  <= qa_keep;
                            m_axis_tlast  <= qa_last;
                            state         <= qa_last ? IDLE : FWD_A;
                        end else begin
                            state         <= FWD_A;
                        end
                    end else if (start_b) begin
                        current_seq_num  <= db_seq;
                        expected_seq_num <= db_seq + 64'(db_cnt);
                        if (out_ce && qb_valid) begin
                            m_axis_tvalid <= 1'b1;
                            m_axis_tdata  <= qb_data;
                            m_axis_tkeep  <= qb_keep;
                            m_axis_tlast  <= qb_last;
                            state         <= qb_last ? IDLE : FWD_B;
                        end else begin
                            state         <= FWD_B;
                        end
                    end
                    if (gap_expire) gap_count <= gap_count + 1'b1;
                end

                FWD_A: if (out_ce) begin
                    m_axis_tvalid <= qa_valid;
                    if (qa_valid) begin
                        m_axis_tdata <= qa_data;
                        m_axis_tkeep <= qa_keep;
                        m_axis_tlast <= qa_last;
                        if (qa_last) begin
                            if (chain_aa) begin
                                current_seq_num  <= da_seq;
                                expected_seq_num <= da_seq + 64'(da_cnt);
                            end else if (chain_ab) begin
                                state            <= FWD_B;
                                current_seq_num  <= db_seq;
                                expected_seq_num <= db_seq + 64'(db_cnt);
                            end else begin
                                state            <= IDLE;
                            end
                        end
                    end
                end

                FWD_B: if (out_ce) begin
                    m_axis_tvalid <= qb_valid;
                    if (qb_valid) begin
                        m_axis_tdata <= qb_data;
                        m_axis_tkeep <= qb_keep;
                        m_axis_tlast <= qb_last;
                        if (qb_last) begin
                            if (chain_bb) begin
                                current_seq_num  <= db_seq;
                                expected_seq_num <= db_seq + 64'(db_cnt);
                            end else if (chain_ba) begin
                                state            <= FWD_A;
                                current_seq_num  <= da_seq;
                                expected_seq_num <= da_seq + 64'(da_cnt);
                            end else begin
                                state            <= IDLE;
                            end
                        end
                    end
                end

                default: state <= IDLE;
            endcase
        end
    end

endmodule
