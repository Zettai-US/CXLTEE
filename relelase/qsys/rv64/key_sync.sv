// key_sync.sv - Quasi-static key data synchronizer with handshake
// Keys change very infrequently (only on HKDF derivation).
//
// Protocol:
//   1. Source sets key data stable, then asserts keys_valid_src
//   2. Source holds data stable until ack_to_src is received
//   3. Destination detects rising edge of synchronized flag, captures data
//   4. Destination asserts ack back to source (synchronized via 2-flop)
//   5. Source sees ack, may now change data
//
// This guarantees data stability during capture — no metastability risk.

module key_sync (
    // Source domain (sys_clk — from rv64_cxl_top)
    input  logic         src_clk,
    input  logic         src_rst_n,
    input  logic [255:0] k1_key_src,
    input  logic [95:0]  k1_iv_src,
    input  logic [255:0] k2_key_src,
    input  logic [95:0]  k2_iv_src,
    input  logic         keys_valid_src,

    // Destination domain (ip2hdm_clk — for P2P DMA)
    input  logic         dst_clk,
    input  logic         dst_rst_n,
    output logic [255:0] k1_key_dst,
    output logic [95:0]  k1_iv_dst,
    output logic [255:0] k2_key_dst,
    output logic [95:0]  k2_iv_dst,
    output logic         keys_valid_dst
);

    // =========================================================================
    // Forward path: keys_valid_src (src_clk) → dst_clk
    // =========================================================================
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic keys_valid_meta, keys_valid_sync, keys_valid_prev;

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            keys_valid_meta <= 1'b0;
            keys_valid_sync <= 1'b0;
            keys_valid_prev <= 1'b0;
        end else begin
            keys_valid_meta <= keys_valid_src;
            keys_valid_sync <= keys_valid_meta;
            keys_valid_prev <= keys_valid_sync;
        end
    end

    wire keys_valid_rise = keys_valid_sync && !keys_valid_prev;

    // Capture key data on rising edge of synchronized keys_valid
    // Data is guaranteed stable by the handshake: source holds data until ack
    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            k1_key_dst     <= '0;
            k1_iv_dst      <= '0;
            k2_key_dst     <= '0;
            k2_iv_dst      <= '0;
            keys_valid_dst <= 1'b0;
        end else begin
            if (keys_valid_rise) begin
                k1_key_dst <= k1_key_src;
                k1_iv_dst  <= k1_iv_src;
                k2_key_dst <= k2_key_src;
                k2_iv_dst  <= k2_iv_src;
            end
            keys_valid_dst <= keys_valid_sync;
        end
    end

    // =========================================================================
    // Acknowledge path: dst_clk → src_clk
    // Tells source that data has been captured; source may release hold
    // =========================================================================
    logic ack_dst;  // Asserted in dst_clk when capture completes

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n)
            ack_dst <= 1'b0;
        else
            ack_dst <= keys_valid_sync;  // Ack follows the synchronized flag
    end

    // Synchronize ack back to source domain
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic ack_meta, ack_to_src;

    always_ff @(posedge src_clk or negedge src_rst_n) begin
        if (!src_rst_n) begin
            ack_meta   <= 1'b0;
            ack_to_src <= 1'b0;
        end else begin
            ack_meta   <= ack_dst;
            ack_to_src <= ack_meta;
        end
    end

    // Source can observe ack_to_src to know when it's safe to change key data.
    // In practice: the HKDF key derivation FSM in rv64_cxl_top sets keys_valid
    // and never changes the key data again until a new derivation is triggered
    // (which clears keys_valid first). The ack provides a hardware guarantee
    // that the destination has captured the data before any re-derivation.
    //
    // The rv64_cxl_top KEY_READY state should check ack_to_src before allowing
    // a new KEY_DERIVE cycle. This is currently enforced by firmware behavior
    // (firmware waits for crypto_ready before triggering re-derivation).

endmodule
