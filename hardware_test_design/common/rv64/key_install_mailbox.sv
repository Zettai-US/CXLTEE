// key_install_mailbox.sv — 4 KB Avalon-MM (AVMM) BRAM mailbox for the host to
// deliver an HMAC-authenticated key-install message to the FPGA's Rocket SoC
// over CXL.io (the PCIe BAR), without ever staging in DDR4.
//
// AVMM is the native interface of the R-Tile CXL Type-2 IP for host BAR
// access (`ip2cafu_avmm_*` ports). The IP drives writes/reads here as the
// host PCIe MWr/MRd land in the FPGA's BAR; we are the AVMM slave.
//
// BAR-relative offsets (4 KB window, 8-byte words, byte-addressable):
//   0x000 .. 0x097  152-byte payload  = HMAC(32) | seq(8) | K1(32) | K2(32) |
//                                       salt(32) | bb_base(8) | bb_size_log2(4) | flags(4)
//   0x098 .. 0xFEF  reserved (writes ignored, reads return 0)
//   0xFF0           status: bit[0] = msg_ready (read-only)
//
// Payload words are write-only from AVMM.  They remain visible only on the
// dedicated Rocket-side msg_data interface while a message is pending.
//
// Rocket-side interface (synchronous to clk):
//   * msg_ready pulses high when the host has finished writing all 19
//     8-byte words AND the AVMM write strobe has gone idle for >= 2 cycles.
//   * msg_data[0..18] holds the 152 bytes (each word is little-endian).
//   * msg_consume cleared by Rocket via dedicated CSR write — when high
//     for 1+ cycles, the payload is zeroized, msg_ready returns to 0, and the
//     mailbox is reusable.
//
// Concurrent-write rule: while msg_ready=1, AVMM waitrequest stays high so
// the host stalls until Rocket consumes.

`timescale 1ns/1ps

module key_install_mailbox #(
    parameter int N_WORDS = 19    // 152 / 8
) (
    input  logic clk,
    input  logic rst_n,

    // AVMM slave (driven by ip2cafu_avmm_*)
    input  logic [21:0]  avmm_address,        // byte addr (only [11:3] used here for words)
    input  logic         avmm_write,
    input  logic         avmm_read,
    input  logic [63:0]  avmm_writedata,
    input  logic [7:0]   avmm_byteenable,
    output logic         avmm_waitrequest,
    output logic [63:0]  avmm_readdata,
    output logic         avmm_readdatavalid,

    // Rocket-side
    output logic                       msg_ready,
    output logic [N_WORDS-1:0][63:0]   msg_data,    // packed: 19 × 64-bit
    input  logic                       msg_consume,

    input  logic                       scrub_request,
    input  logic                       scrub_epoch,
    output logic                       scrub_done,
    output logic                       scrub_ack_epoch
);

    // ---------------------------------------------------------------------
    // Storage (true dual-port BRAM inferred by Quartus)
    // ---------------------------------------------------------------------
    logic [63:0] payload [0:N_WORDS-1];

    // Write-completion tracking
    logic [N_WORDS-1:0] word_written;
    wire all_written = &word_written;
    logic [3:0] idle_cnt;     // cycles since last write strobe
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;

    // Internal address decode (word index)
    wire [4:0] word_idx = avmm_address[7:3];   // bits [7:3] = 8B word index 0..31; mailbox uses 0..18
    wire       in_payload = (avmm_address[11:8] == 4'b0000) && (int'(word_idx) < N_WORDS);
    wire       is_status  = (avmm_address[11:0] == 12'hFF0);

    // ---------------------------------------------------------------------
    // Backpressure: stall WRITES while msg_ready=1 so the host doesn't
    // overwrite payload while Rocket is consuming. Reads (e.g., status at
    // 0xFF0) must remain unblocked so the host can poll msg_consumed.
    // ---------------------------------------------------------------------
    assign avmm_waitrequest = (msg_ready || scrub_pending) && avmm_write;

    // ---------------------------------------------------------------------
    // Write path
    // ---------------------------------------------------------------------
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            for (int i = 0; i < N_WORDS; i++) payload[i] <= 64'h0;
            word_written <= '0;
            idle_cnt     <= 4'd0;
            msg_ready    <= 1'b0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            if (scrub_pending) begin
                // Epoch mismatch closes the mailbox immediately.  Payload
                // erasure and acknowledgement wait for the held local request.
                msg_ready <= 1'b0;
                scrub_done <= 1'b0;
                if (scrub_request) begin
                    for (int i = 0; i < N_WORDS; i++) payload[i] <= 64'h0;
                    word_written <= '0;
                    idle_cnt <= 4'd0;
                    scrub_ack_epoch <= scrub_epoch;
                    scrub_done <= 1'b1;
                end
            end else if (scrub_request) begin
                // Keep the acknowledged epoch observably clean until the
                // held domain request is released.
                for (int i = 0; i < N_WORDS; i++) payload[i] <= 64'h0;
                word_written <= '0;
                idle_cnt <= 4'd0;
                msg_ready <= 1'b0;
            end else begin
            // Track host quiet
            if (avmm_write && !avmm_waitrequest) begin
                idle_cnt <= 4'd0;
            end else if (idle_cnt != 4'd15) begin
                idle_cnt <= idle_cnt + 4'd1;
            end

            // Accept payload writes
            if (avmm_write && !avmm_waitrequest && in_payload) begin
                // Apply byteenables
                for (int b = 0; b < 8; b++) begin
                    if (avmm_byteenable[b]) payload[word_idx][b*8 +: 8] <= avmm_writedata[b*8 +: 8];
                end
                word_written[word_idx] <= 1'b1;
            end

            // Detect message-complete-and-quiet
            if (!msg_ready && all_written && idle_cnt >= 4'd2) begin
                msg_ready <= 1'b1;
            end

            // Rocket consume → clear, rearm
            if (msg_consume) begin
                for (int i = 0; i < N_WORDS; i++) payload[i] <= 64'h0;
                msg_ready    <= 1'b0;
                word_written <= '0;
                idle_cnt     <= 4'd0;
            end
            end
        end
    end

    // ---------------------------------------------------------------------
    // Read path (1-cycle latency, no waitstates beyond backpressure)
    // ---------------------------------------------------------------------
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            avmm_readdata      <= 64'h0;
            avmm_readdatavalid <= 1'b0;
        end else begin
            avmm_readdatavalid <= 1'b0;
            if (avmm_read && !avmm_waitrequest) begin
                if (is_status && !scrub_pending)
                    avmm_readdata <= {63'h0, msg_ready};
                else
                    avmm_readdata <= 64'h0;
                avmm_readdatavalid <= 1'b1;
            end
        end
    end

    // Expose payload to Rocket (combinational view)
    always_comb begin
        for (int i = 0; i < N_WORDS; i++)
            msg_data[i] = scrub_pending ? 64'h0 : payload[i];
    end

`ifndef SYNTHESIS
    // Simulation history is valid only after one active edge in this reset
    // epoch, including resets that assert between sampled clock edges.
    logic scrub_checker_active;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) scrub_checker_active <= 1'b0;
        else scrub_checker_active <= 1'b1;
    end
    assert property (@(posedge clk) disable iff (!rst_n)
        scrub_checker_active &&
        $past(scrub_request && scrub_epoch != scrub_ack_epoch) |->
        scrub_done && scrub_ack_epoch == scrub_epoch &&
        !msg_ready && word_written == 0 && idle_cnt == 0 && msg_data == 0);
`endif

endmodule
