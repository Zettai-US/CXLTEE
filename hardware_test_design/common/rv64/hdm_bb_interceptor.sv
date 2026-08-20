// hdm_bb_interceptor.sv — CXL HDM Bounce Buffer Interceptor
//
// Sits on HDM Channel 0 between CXL IP and Memory Controller.
// Intercepts CXL.mem writes/reads to a configurable HPA range (the
// "bounce buffer"), transparently re-encrypting data so that:
//
//   WRITE path:  host writes K1-encrypted data →
//                interceptor decrypts K1 → encrypts K2 →
//                stores K2-encrypted data + GCM tag in device DRAM
//                → returns BRESP to host (optimistic early completion)
//
//   READ  path:  host reads from bounce buffer →
//                interceptor reads K2-encrypted data from DRAM →
//                decrypts K2 → encrypts K1 →
//                returns K1-encrypted data to host (round-trip transparent)
//
//   PASSTHROUGH: addresses outside the bounce buffer range are wired
//                straight through to the MC with zero added latency.
//
// Security invariant: plaintext exists only on internal wires between
// the decrypt and encrypt AES-GCM instances — never in DRAM or on any
// external bus.
//
// Write intercept FIFO decouples CXL.mem write acceptance from AES-GCM
// pipeline latency.  Backpressure is asserted (awready/wready deasserted)
// when the FIFO approaches capacity, which causes the CXL IP to hold
// CXL.mem credits — safe stall, no data loss.
//
// TOCTOU note: reads to the bounce-buffer range stall while the write
// FIFO contains a matching address (RAW hazard guard).

module hdm_bb_interceptor #(
    // Bounce buffer HPA range (must be naturally aligned to BB_SIZE)
    parameter logic [51:0] BB_BASE_ADDR  = 52'h0_2000_0000,  // 8 GB offset default
    parameter int          BB_SIZE_LOG2  = 22,                // 4 MB default (2^22)

    // Write intercept FIFO depth (entries, each = 1 AXI beat = 512-bit data + meta)
    parameter int          WR_FIFO_DEPTH = 16,

    // AXI widths (must match hdm_axi_if_pkg)
    parameter int          AXI_ID_W      = 8,
    parameter int          AXI_ADDR_W    = 52,
    parameter int          AXI_DATA_W    = 512,
    parameter int          AXI_STRB_W    = 64,
    parameter int          AXI_LEN_W     = 10
)(
    input  logic        clk,
    input  logic        rst_n,

    // =====================================================================
    // Configuration (from firmware / CSR)
    // =====================================================================
    input  logic        bb_enable,          // 1 = interception active
    input  logic [51:0] bb_base_addr_cfg,   // Runtime-configurable base (overrides param)
    input  logic [5:0]  bb_size_log2_cfg,   // Runtime-configurable size log2

    // =====================================================================
    // Crypto keys (from key_sync, ip2hdm_clk domain)
    // =====================================================================
    input  logic [255:0] k1_key,            // K_app  (TD session key)
    input  logic [255:0] k2_key,            // K_gpu  (GPU session key)
    input  logic [95:0]  k1_iv_base,
    input  logic [95:0]  k2_iv_base,
    input  logic         keys_valid,

    // =====================================================================
    // AXI4 Slave — from CXL IP (ip2hdm_aximm0)
    // =====================================================================
    // Write address
    input  logic                    s_awvalid,
    output logic                    s_awready,
    input  logic [AXI_ID_W-1:0]    s_awid,
    input  logic [AXI_ADDR_W-1:0]  s_awaddr,
    input  logic [AXI_LEN_W-1:0]   s_awlen,
    input  logic [2:0]             s_awsize,
    input  logic [1:0]             s_awburst,
    input  logic [3:0]             s_awcache,
    input  logic [2:0]             s_awprot,
    input  logic [3:0]             s_awqos,
    input  logic [3:0]             s_awregion,
    input  logic                    s_awuser,
    input  logic [1:0]             s_awlock,
    // Write data
    input  logic                    s_wvalid,
    output logic                    s_wready,
    input  logic [AXI_DATA_W-1:0]  s_wdata,
    input  logic [AXI_STRB_W-1:0]  s_wstrb,
    input  logic                    s_wlast,
    input  logic                    s_wuser,
    // Write response
    output logic                    s_bvalid,
    input  logic                    s_bready,
    output logic [AXI_ID_W-1:0]    s_bid,
    output logic [1:0]             s_bresp,
    output logic                    s_buser,
    // Read address
    input  logic                    s_arvalid,
    output logic                    s_arready,
    input  logic [AXI_ID_W-1:0]    s_arid,
    input  logic [AXI_ADDR_W-1:0]  s_araddr,
    input  logic [AXI_LEN_W-1:0]   s_arlen,
    input  logic [2:0]             s_arsize,
    input  logic [1:0]             s_arburst,
    input  logic [3:0]             s_arcache,
    input  logic [2:0]             s_arprot,
    input  logic [3:0]             s_arqos,
    input  logic [3:0]             s_arregion,
    input  logic                    s_aruser,
    input  logic [1:0]             s_arlock,
    // Read data
    output logic                    s_rvalid,
    input  logic                    s_rready,
    output logic [AXI_ID_W-1:0]    s_rid,
    output logic [AXI_DATA_W-1:0]  s_rdata,
    output logic [1:0]             s_rresp,
    output logic                    s_rlast,
    output logic                    s_ruser,

    // =====================================================================
    // AXI4 Master — to Memory Controller (mc_top channel 0)
    // =====================================================================
    // Write address
    output logic                    m_awvalid,
    input  logic                    m_awready,
    output logic [AXI_ID_W-1:0]    m_awid,
    output logic [AXI_ADDR_W-1:0]  m_awaddr,
    output logic [AXI_LEN_W-1:0]   m_awlen,
    output logic [2:0]             m_awsize,
    output logic [1:0]             m_awburst,
    output logic [3:0]             m_awcache,
    output logic [2:0]             m_awprot,
    output logic [3:0]             m_awqos,
    output logic [3:0]             m_awregion,
    output logic                    m_awuser,
    output logic [1:0]             m_awlock,
    // Write data
    output logic                    m_wvalid,
    input  logic                    m_wready,
    output logic [AXI_DATA_W-1:0]  m_wdata,
    output logic [AXI_STRB_W-1:0]  m_wstrb,
    output logic                    m_wlast,
    output logic                    m_wuser,
    // Write response
    input  logic                    m_bvalid,
    output logic                    m_bready,
    input  logic [AXI_ID_W-1:0]    m_bid,
    input  logic [1:0]             m_bresp,
    input  logic                    m_buser,
    // Read address
    output logic                    m_arvalid,
    input  logic                    m_arready,
    output logic [AXI_ID_W-1:0]    m_arid,
    output logic [AXI_ADDR_W-1:0]  m_araddr,
    output logic [AXI_LEN_W-1:0]   m_arlen,
    output logic [2:0]             m_arsize,
    output logic [1:0]             m_arburst,
    output logic [3:0]             m_arcache,
    output logic [2:0]             m_arprot,
    output logic [3:0]             m_arqos,
    output logic [3:0]             m_arregion,
    output logic                    m_aruser,
    output logic [1:0]             m_arlock,
    // Read data
    input  logic                    m_rvalid,
    output logic                    m_rready,
    input  logic [AXI_ID_W-1:0]    m_rid,
    input  logic [AXI_DATA_W-1:0]  m_rdata,
    input  logic [1:0]             m_rresp,
    input  logic                    m_rlast,
    input  logic                    m_ruser,

    // =====================================================================
    // Tag shadow array interface (directly to bb_tag_store)
    // =====================================================================
    output logic                    tag_wr_en,
    output logic [BB_SIZE_LOG2-7:0] tag_wr_idx,    // cacheline index within BB
    output logic [127:0]            tag_wr_data,
    output logic                    tag_rd_en,
    output logic [BB_SIZE_LOG2-7:0] tag_rd_idx,
    input  logic [127:0]            tag_rd_data,
    input  logic                    tag_rd_valid,

    // =====================================================================
    // Status / debug
    // =====================================================================
    output logic        wr_fifo_full,
    output logic        wr_fifo_empty,
    output logic [4:0]  wr_fifo_count,
    output logic        rd_busy,
    output logic        auth_error          // K2 tag verification failed on read
);

    // =====================================================================
    // Address range check
    // =====================================================================
    logic [51:0] bb_base;
    logic [51:0] bb_mask;    // e.g. for 4MB: mask = ~((1<<22)-1) = 0xFFC00000...

    always_comb begin
        bb_base = bb_base_addr_cfg;
        bb_mask = ~((52'h1 << bb_size_log2_cfg) - 52'h1);
    end

    function automatic logic addr_in_bb(input logic [AXI_ADDR_W-1:0] addr);
        return bb_enable && keys_valid &&
               ((addr & bb_mask) == (bb_base & bb_mask));
    endfunction

    // Cacheline index within bounce buffer (addr[BB_SIZE_LOG2-1:6])
    function automatic logic [BB_SIZE_LOG2-7:0] addr_to_cl_idx(
        input logic [AXI_ADDR_W-1:0] addr
    );
        return addr[BB_SIZE_LOG2-1:6];
    endfunction

    // Block counter for AES-GCM IV derivation
    function automatic logic [31:0] addr_to_blk_ctr(
        input logic [AXI_ADDR_W-1:0] addr
    );
        return {16'h0, addr[BB_SIZE_LOG2-1:6]};
    endfunction

    // =====================================================================
    // Write intercept FIFO — stores {id, addr, data, strb, last} tuples
    // =====================================================================
    localparam int WR_FIFO_ENTRY_W = AXI_ID_W + AXI_ADDR_W + AXI_DATA_W +
                                     AXI_STRB_W + 1; // +1 for wlast

    logic [WR_FIFO_ENTRY_W-1:0] wr_fifo_din, wr_fifo_dout;
    logic wr_fifo_push, wr_fifo_pop;
    logic wr_fifo_full_i, wr_fifo_empty_i;
    logic [$clog2(WR_FIFO_DEPTH):0] wr_fifo_cnt;

    assign wr_fifo_full  = wr_fifo_full_i;
    assign wr_fifo_empty = wr_fifo_empty_i;
    assign wr_fifo_count = wr_fifo_cnt[$clog2(WR_FIFO_DEPTH):0];

    // Simple synchronous FIFO (single-clock domain, ip2hdm_clk)
    logic [WR_FIFO_ENTRY_W-1:0] wr_fifo_mem [0:WR_FIFO_DEPTH-1];
    logic [$clog2(WR_FIFO_DEPTH)-1:0] wr_fifo_wptr, wr_fifo_rptr;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_fifo_wptr <= '0;
            wr_fifo_rptr <= '0;
            wr_fifo_cnt  <= '0;
        end else begin
            case ({wr_fifo_push && !wr_fifo_full_i,
                   wr_fifo_pop  && !wr_fifo_empty_i})
                2'b10: begin
                    wr_fifo_mem[wr_fifo_wptr] <= wr_fifo_din;
                    wr_fifo_wptr <= wr_fifo_wptr + 1'b1;
                    wr_fifo_cnt  <= wr_fifo_cnt + 1'b1;
                end
                2'b01: begin
                    wr_fifo_rptr <= wr_fifo_rptr + 1'b1;
                    wr_fifo_cnt  <= wr_fifo_cnt - 1'b1;
                end
                2'b11: begin
                    wr_fifo_mem[wr_fifo_wptr] <= wr_fifo_din;
                    wr_fifo_wptr <= wr_fifo_wptr + 1'b1;
                    wr_fifo_rptr <= wr_fifo_rptr + 1'b1;
                    // cnt stays the same
                end
                default: ;
            endcase
        end
    end

    assign wr_fifo_dout    = wr_fifo_mem[wr_fifo_rptr];
    assign wr_fifo_full_i  = (wr_fifo_cnt == WR_FIFO_DEPTH[$clog2(WR_FIFO_DEPTH):0]);
    assign wr_fifo_empty_i = (wr_fifo_cnt == '0);

    // Unpack FIFO output
    logic [AXI_ID_W-1:0]   fifo_out_id;
    logic [AXI_ADDR_W-1:0] fifo_out_addr;
    logic [AXI_DATA_W-1:0] fifo_out_data;
    logic [AXI_STRB_W-1:0] fifo_out_strb;
    logic                   fifo_out_last;

    assign {fifo_out_id, fifo_out_addr, fifo_out_data, fifo_out_strb, fifo_out_last}
        = wr_fifo_dout;

    // =====================================================================
    // Write-side address capture (for RAW hazard detection)
    // =====================================================================
    // Track which cacheline indices are in the FIFO (simplified: check
    // if the FIFO is non-empty — conservative but correct)
    logic wr_fifo_has_pending;
    assign wr_fifo_has_pending = !wr_fifo_empty_i;

    // =====================================================================
    // PASSTHROUGH vs INTERCEPT mux — WRITE path
    // =====================================================================

    // Write address phase: captured in a holding register
    logic        aw_captured;
    logic [AXI_ID_W-1:0]   aw_id_r;
    logic [AXI_ADDR_W-1:0] aw_addr_r;
    logic [AXI_LEN_W-1:0]  aw_len_r;
    logic [2:0]            aw_size_r;
    logic [1:0]            aw_burst_r;
    logic [3:0]            aw_cache_r;
    logic [2:0]            aw_prot_r;
    logic [3:0]            aw_qos_r;
    logic [3:0]            aw_region_r;
    logic                   aw_user_r;
    logic [1:0]            aw_lock_r;
    logic                   aw_in_bb;     // latched: is this write in BB range?

    // Passthrough write state (for non-BB writes that go directly to MC)
    typedef enum logic [1:0] {
        PT_WR_IDLE,
        PT_WR_DATA,
        PT_WR_RESP
    } pt_wr_state_t;
    pt_wr_state_t pt_wr_state;

    // Write drain FSM state (background: FIFO → AES → MC)
    typedef enum logic [2:0] {
        WD_IDLE,
        WD_REENC_START,
        WD_REENC_WAIT,
        WD_MC_AW,
        WD_MC_W,
        WD_MC_BRESP,
        WD_TAG_STORE
    } wr_drain_state_t;
    wr_drain_state_t wd_state;

    // =====================================================================
    // AES-GCM instances for write path (K1 decrypt → K2 encrypt)
    // =====================================================================
    // Write re-encryption pipeline: reuse p2p_reencrypt_pipe pattern
    // but instantiate directly for tighter control.

    // Write decrypt (K1): ciphertext from host → plaintext (internal)
    logic         wr_dec_start, wr_dec_ready, wr_dec_done;
    logic [511:0] wr_dec_data_out;
    logic         wr_dec_out_valid;
    logic         wr_dec_auth_fail;
    logic [127:0] wr_dec_tag_out;

    // Write encrypt (K2): plaintext → ciphertext for device DRAM
    logic         wr_enc_start, wr_enc_ready, wr_enc_done;
    logic [511:0] wr_enc_data_out;
    logic         wr_enc_out_valid;
    logic [127:0] wr_enc_tag_out;

    // Intermediate plaintext buffer (internal only — never on external bus)
    logic [511:0] wr_plaintext;

    // IV/AAD for write path
    logic [95:0]  wr_dec_iv, wr_enc_iv;
    logic [127:0] wr_aad;
    logic [31:0]  wr_blk_ctr;

    // Data staging registers for AES-GCM instances
    logic         wr_dec_data_valid, wr_dec_data_last;
    logic [511:0] wr_dec_data_in;
    logic         wr_enc_data_valid, wr_enc_data_last;
    logic [511:0] wr_enc_data_in;

    // Write re-encryption FSM
    typedef enum logic [2:0] {
        WR_RE_IDLE,
        WR_RE_DEC_FEED,
        WR_RE_DEC_WAIT,
        WR_RE_ENC_FEED,
        WR_RE_ENC_WAIT,
        WR_RE_DONE
    } wr_reenc_state_t;
    wr_reenc_state_t wr_reenc_state;

    logic [AXI_ID_W-1:0]   wd_id_r;
    logic [AXI_ADDR_W-1:0] wd_addr_r;
    logic [AXI_STRB_W-1:0] wd_strb_r;
    logic                   wd_last_r;
    logic [511:0]           wd_enc_data_r;
    logic [127:0]           wd_enc_tag_r;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_reenc_state   <= WR_RE_IDLE;
            wr_dec_data_valid <= 1'b0;
            wr_dec_data_last  <= 1'b0;
            wr_dec_data_in    <= '0;
            wr_enc_data_valid <= 1'b0;
            wr_enc_data_last  <= 1'b0;
            wr_enc_data_in    <= '0;
            wr_dec_start      <= 1'b0;
            wr_enc_start      <= 1'b0;
            wr_plaintext      <= '0;
            wd_enc_data_r     <= '0;
            wd_enc_tag_r      <= '0;
        end else begin
            wr_dec_start      <= 1'b0;
            wr_enc_start      <= 1'b0;
            wr_dec_data_valid <= 1'b0;
            wr_dec_data_last  <= 1'b0;
            wr_enc_data_valid <= 1'b0;
            wr_enc_data_last  <= 1'b0;

            case (wr_reenc_state)
                WR_RE_IDLE: begin
                    // Triggered by wd_state == WD_REENC_START
                end

                WR_RE_DEC_FEED: begin
                    if (wr_dec_ready) begin
                        wr_dec_start      <= 1'b1;
                        wr_dec_data_in    <= fifo_out_data;
                        wr_dec_data_valid <= 1'b1;
                        wr_dec_data_last  <= 1'b1;
                        wr_reenc_state    <= WR_RE_DEC_WAIT;
                    end
                end

                WR_RE_DEC_WAIT: begin
                    if (wr_dec_out_valid) begin
                        wr_plaintext   <= wr_dec_data_out;
                        // Skip K1 tag verification on writes — host is the
                        // originator, no stored tag to compare against.
                        wr_enc_start   <= 1'b1;
                        wr_reenc_state <= WR_RE_ENC_FEED;
                    end
                end

                WR_RE_ENC_FEED: begin
                    if (wr_enc_ready) begin
                        wr_enc_data_in    <= wr_plaintext;
                        wr_enc_data_valid <= 1'b1;
                        wr_enc_data_last  <= 1'b1;
                        wr_reenc_state    <= WR_RE_ENC_WAIT;
                    end
                end

                WR_RE_ENC_WAIT: begin
                    if (wr_enc_out_valid) begin
                        wd_enc_data_r  <= wr_enc_data_out;
                        wd_enc_tag_r   <= wr_enc_tag_out;
                        wr_reenc_state <= WR_RE_DONE;
                    end
                end

                WR_RE_DONE: begin
                    // wd_state picks this up and advances
                    wr_reenc_state <= WR_RE_IDLE;
                end

                default: wr_reenc_state <= WR_RE_IDLE;
            endcase
        end
    end

    // =====================================================================
    // Write drain FSM: FIFO → re-encrypt → MC write → tag store
    // =====================================================================
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wd_state    <= WD_IDLE;
            wd_id_r     <= '0;
            wd_addr_r   <= '0;
            wd_strb_r   <= '0;
            wd_last_r   <= 1'b0;
            wr_blk_ctr  <= '0;
        end else begin
            case (wd_state)
                WD_IDLE: begin
                    if (!wr_fifo_empty_i) begin
                        // Latch FIFO head metadata
                        wd_id_r    <= fifo_out_id;
                        wd_addr_r  <= fifo_out_addr;
                        wd_strb_r  <= fifo_out_strb;
                        wd_last_r  <= fifo_out_last;
                        wr_blk_ctr <= addr_to_blk_ctr(fifo_out_addr);
                        wd_state   <= WD_REENC_START;
                    end
                end

                WD_REENC_START: begin
                    // Kick the re-encryption sub-FSM
                    if (wr_reenc_state == WR_RE_IDLE) begin
                        wr_reenc_state <= WR_RE_DEC_FEED; // cross-FSM trigger
                        wd_state       <= WD_REENC_WAIT;
                    end
                end

                WD_REENC_WAIT: begin
                    if (wr_reenc_state == WR_RE_DONE) begin
                        wd_state <= WD_MC_AW;
                    end
                end

                WD_MC_AW: begin
                    if (m_awready) begin
                        wd_state <= WD_MC_W;
                    end
                end

                WD_MC_W: begin
                    if (m_wready) begin
                        wd_state <= WD_MC_BRESP;
                    end
                end

                WD_MC_BRESP: begin
                    if (m_bvalid) begin
                        wd_state <= WD_TAG_STORE;
                    end
                end

                WD_TAG_STORE: begin
                    // Tag write completes in 1 cycle (BRAM)
                    // Pop the FIFO entry
                    wd_state <= WD_IDLE;
                end

                default: wd_state <= WD_IDLE;
            endcase
        end
    end

    assign wr_fifo_pop = (wd_state == WD_TAG_STORE);

    // Write drain → MC AXI master signals (active during WD_MC_AW / WD_MC_W)
    logic wd_mc_awvalid, wd_mc_wvalid;
    assign wd_mc_awvalid = (wd_state == WD_MC_AW);
    assign wd_mc_wvalid  = (wd_state == WD_MC_W);

    // IVs for write re-encryption
    assign wr_dec_iv = {k1_iv_base[95:32], wr_blk_ctr};
    assign wr_enc_iv = {k2_iv_base[95:32], wr_blk_ctr};
    assign wr_aad    = {96'h0, wr_blk_ctr};

    // Tag store
    assign tag_wr_en   = (wd_state == WD_TAG_STORE);
    assign tag_wr_idx  = addr_to_cl_idx(wd_addr_r);
    assign tag_wr_data = wd_enc_tag_r;

    // =====================================================================
    // WRITE ingress: accept AW+W from CXL IP, route to FIFO or passthrough
    // =====================================================================
    // Simplified: handle one write transaction at a time.
    // AW is captured first, then W beats are processed.

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            aw_captured  <= 1'b0;
            aw_in_bb     <= 1'b0;
            pt_wr_state  <= PT_WR_IDLE;
            aw_id_r      <= '0;
            aw_addr_r    <= '0;
            aw_len_r     <= '0;
            aw_size_r    <= '0;
            aw_burst_r   <= '0;
            aw_cache_r   <= '0;
            aw_prot_r    <= '0;
            aw_qos_r     <= '0;
            aw_region_r  <= '0;
            aw_user_r    <= 1'b0;
            aw_lock_r    <= '0;
        end else begin
            case (pt_wr_state)
                PT_WR_IDLE: begin
                    if (s_awvalid && s_awready) begin
                        aw_captured <= 1'b1;
                        aw_id_r     <= s_awid;
                        aw_addr_r   <= s_awaddr;
                        aw_len_r    <= s_awlen;
                        aw_size_r   <= s_awsize;
                        aw_burst_r  <= s_awburst;
                        aw_cache_r  <= s_awcache;
                        aw_prot_r   <= s_awprot;
                        aw_qos_r    <= s_awqos;
                        aw_region_r <= s_awregion;
                        aw_user_r   <= s_awuser;
                        aw_lock_r   <= s_awlock;
                        aw_in_bb    <= addr_in_bb(s_awaddr);

                        if (addr_in_bb(s_awaddr))
                            pt_wr_state <= PT_WR_DATA;   // intercept path
                        else
                            pt_wr_state <= PT_WR_DATA;   // passthrough path
                    end
                end

                PT_WR_DATA: begin
                    if (s_wvalid && s_wready) begin
                        if (s_wlast) begin
                            if (aw_in_bb)
                                pt_wr_state <= PT_WR_RESP; // return early BRESP
                            else
                                pt_wr_state <= PT_WR_RESP; // wait for MC BRESP
                        end
                    end
                end

                PT_WR_RESP: begin
                    if (s_bvalid && s_bready) begin
                        aw_captured <= 1'b0;
                        aw_in_bb    <= 1'b0;
                        pt_wr_state <= PT_WR_IDLE;
                    end
                end

                default: pt_wr_state <= PT_WR_IDLE;
            endcase
        end
    end

    // FIFO push: when write data beat arrives and address is in BB range
    assign wr_fifo_push = (pt_wr_state == PT_WR_DATA) && aw_in_bb &&
                          s_wvalid && !wr_fifo_full_i;
    assign wr_fifo_din  = {aw_id_r, aw_addr_r, s_wdata, s_wstrb, s_wlast};

    // AW handshake: accept when idle and (BB: FIFO not full, PT: MC ready)
    assign s_awready = (pt_wr_state == PT_WR_IDLE) &&
                       (addr_in_bb(s_awaddr) ? !wr_fifo_full_i : m_awready);

    // W handshake: accept when data phase and (BB: FIFO not full, PT: MC ready)
    assign s_wready = (pt_wr_state == PT_WR_DATA) &&
                      (aw_in_bb ? !wr_fifo_full_i : m_wready);

    // B response: BB intercepted writes get immediate OKAY; passthrough waits for MC
    logic bb_bresp_valid;
    assign bb_bresp_valid = (pt_wr_state == PT_WR_RESP) && aw_in_bb;

    assign s_bvalid = aw_in_bb ? bb_bresp_valid : m_bvalid;
    assign s_bid    = aw_in_bb ? aw_id_r        : m_bid;
    assign s_bresp  = aw_in_bb ? 2'b00          : m_bresp;  // OKAY for intercepted
    assign s_buser  = aw_in_bb ? 1'b0           : m_buser;

    // =====================================================================
    // PASSTHROUGH write → MC master (non-BB addresses)
    // =====================================================================
    // During passthrough writes, the MC AXI master is driven by the
    // slave inputs directly.  During FIFO drain, the MC master is driven
    // by the drain FSM.  We mux between the two sources.

    logic pt_wr_active;
    assign pt_wr_active = (pt_wr_state != PT_WR_IDLE) && !aw_in_bb;

    // MC write address channel mux
    always_comb begin
        if (wd_mc_awvalid) begin
            // Drain FSM driving MC
            m_awvalid  = 1'b1;
            m_awid     = wd_id_r;
            m_awaddr   = wd_addr_r;
            m_awlen    = '0;            // Single beat (1 cacheline)
            m_awsize   = 3'b110;        // 64 bytes
            m_awburst  = 2'b01;         // INCR
            m_awcache  = 4'b0011;       // Normal non-cacheable bufferable
            m_awprot   = 3'b000;
            m_awqos    = 4'b0000;
            m_awregion = 4'b0000;
            m_awuser   = 1'b1;          // target_hdm = 1 (device memory)
            m_awlock   = 2'b00;
        end else if (pt_wr_active && (pt_wr_state == PT_WR_IDLE ||
                     (s_awvalid && !addr_in_bb(s_awaddr)))) begin
            // Passthrough: forward slave AW to MC
            m_awvalid  = s_awvalid && !addr_in_bb(s_awaddr);
            m_awid     = s_awid;
            m_awaddr   = s_awaddr;
            m_awlen    = s_awlen;
            m_awsize   = s_awsize;
            m_awburst  = s_awburst;
            m_awcache  = s_awcache;
            m_awprot   = s_awprot;
            m_awqos    = s_awqos;
            m_awregion = s_awregion;
            m_awuser   = s_awuser;
            m_awlock   = s_awlock;
        end else begin
            m_awvalid  = 1'b0;
            m_awid     = '0;
            m_awaddr   = '0;
            m_awlen    = '0;
            m_awsize   = '0;
            m_awburst  = '0;
            m_awcache  = '0;
            m_awprot   = '0;
            m_awqos    = '0;
            m_awregion = '0;
            m_awuser   = 1'b0;
            m_awlock   = '0;
        end
    end

    // MC write data channel mux
    always_comb begin
        if (wd_mc_wvalid) begin
            m_wvalid = 1'b1;
            m_wdata  = wd_enc_data_r;
            m_wstrb  = wd_strb_r;
            m_wlast  = 1'b1;
            m_wuser  = 1'b0;
        end else if (pt_wr_active && pt_wr_state == PT_WR_DATA) begin
            m_wvalid = s_wvalid;
            m_wdata  = s_wdata;
            m_wstrb  = s_wstrb;
            m_wlast  = s_wlast;
            m_wuser  = s_wuser;
        end else begin
            m_wvalid = 1'b0;
            m_wdata  = '0;
            m_wstrb  = '0;
            m_wlast  = 1'b0;
            m_wuser  = 1'b0;
        end
    end

    // MC write response: consumed by drain FSM (BB) or forwarded to slave (PT)
    assign m_bready = aw_in_bb ? (wd_state == WD_MC_BRESP) :
                      pt_wr_active ? s_bready : 1'b1;

    // =====================================================================
    // READ path
    // =====================================================================
    // For BB reads: issue MC read → K2 data returns → decrypt K2 →
    // encrypt K1 → return to host.
    //
    // For passthrough reads: wire straight through.
    //
    // RAW hazard: if wr_fifo_has_pending, stall AR acceptance for BB
    // addresses until the FIFO drains.

    typedef enum logic [2:0] {
        RD_IDLE,
        RD_RAW_STALL,
        RD_MC_AR,
        RD_MC_RDATA,
        RD_TAG_FETCH,
        RD_REENC,
        RD_RESPOND
    } rd_state_t;
    rd_state_t rd_state;

    logic [AXI_ID_W-1:0]   rd_id_r;
    logic [AXI_ADDR_W-1:0] rd_addr_r;
    logic [AXI_LEN_W-1:0]  rd_len_r;
    logic [2:0]            rd_size_r;
    logic [1:0]            rd_burst_r;
    logic [3:0]            rd_cache_r;
    logic [2:0]            rd_prot_r;
    logic [3:0]            rd_qos_r;
    logic [3:0]            rd_region_r;
    logic                   rd_user_r;
    logic [1:0]            rd_lock_r;
    logic                   rd_in_bb;
    logic [511:0]           rd_mc_data_r;      // K2 encrypted data from DRAM
    logic                   rd_mc_last_r;

    // Read re-encryption: K2 decrypt → K1 encrypt
    logic         rd_dec_start, rd_dec_ready, rd_dec_done;
    logic [511:0] rd_dec_data_out;
    logic         rd_dec_out_valid;
    logic         rd_dec_auth_fail;
    logic [127:0] rd_dec_tag_out;

    logic         rd_enc_start, rd_enc_ready, rd_enc_done;
    logic [511:0] rd_enc_data_out;
    logic         rd_enc_out_valid;
    logic [127:0] rd_enc_tag_out;

    logic [511:0] rd_plaintext;
    logic [511:0] rd_k1_data_r;     // Final K1-encrypted data for host
    logic [31:0]  rd_blk_ctr;
    logic [95:0]  rd_dec_iv, rd_enc_iv;
    logic [127:0] rd_aad;

    // Read re-encryption sub-FSM
    typedef enum logic [2:0] {
        RD_RE_IDLE,
        RD_RE_DEC_FEED,
        RD_RE_DEC_WAIT,
        RD_RE_ENC_FEED,
        RD_RE_ENC_WAIT,
        RD_RE_DONE
    } rd_reenc_state_t;
    rd_reenc_state_t rd_reenc_state;

    logic         rd_dec_data_valid, rd_dec_data_last;
    logic [511:0] rd_dec_data_in;
    logic         rd_enc_data_valid, rd_enc_data_last;
    logic [511:0] rd_enc_data_in;

    assign rd_dec_iv = {k2_iv_base[95:32], rd_blk_ctr};  // Decrypt with K2
    assign rd_enc_iv = {k1_iv_base[95:32], rd_blk_ctr};  // Encrypt with K1
    assign rd_aad    = {96'h0, rd_blk_ctr};

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rd_reenc_state   <= RD_RE_IDLE;
            rd_dec_start     <= 1'b0;
            rd_enc_start     <= 1'b0;
            rd_dec_data_valid <= 1'b0;
            rd_dec_data_last  <= 1'b0;
            rd_dec_data_in    <= '0;
            rd_enc_data_valid <= 1'b0;
            rd_enc_data_last  <= 1'b0;
            rd_enc_data_in    <= '0;
            rd_plaintext      <= '0;
            rd_k1_data_r      <= '0;
            auth_error        <= 1'b0;
        end else begin
            rd_dec_start      <= 1'b0;
            rd_enc_start      <= 1'b0;
            rd_dec_data_valid <= 1'b0;
            rd_dec_data_last  <= 1'b0;
            rd_enc_data_valid <= 1'b0;
            rd_enc_data_last  <= 1'b0;

            case (rd_reenc_state)
                RD_RE_IDLE: ;

                RD_RE_DEC_FEED: begin
                    if (rd_dec_ready) begin
                        rd_dec_start      <= 1'b1;
                        rd_dec_data_in    <= rd_mc_data_r;
                        rd_dec_data_valid <= 1'b1;
                        rd_dec_data_last  <= 1'b1;
                        rd_reenc_state    <= RD_RE_DEC_WAIT;
                    end
                end

                RD_RE_DEC_WAIT: begin
                    if (rd_dec_out_valid) begin
                        rd_plaintext <= rd_dec_data_out;
                        // Verify K2 authentication tag
                        if (rd_dec_auth_fail && tag_rd_valid) begin
                            auth_error     <= 1'b1;
                            rd_reenc_state <= RD_RE_DONE; // error path
                        end else begin
                            rd_enc_start   <= 1'b1;
                            rd_reenc_state <= RD_RE_ENC_FEED;
                        end
                    end
                end

                RD_RE_ENC_FEED: begin
                    if (rd_enc_ready) begin
                        rd_enc_data_in    <= rd_plaintext;
                        rd_enc_data_valid <= 1'b1;
                        rd_enc_data_last  <= 1'b1;
                        rd_reenc_state    <= RD_RE_ENC_WAIT;
                    end
                end

                RD_RE_ENC_WAIT: begin
                    if (rd_enc_out_valid) begin
                        rd_k1_data_r   <= rd_enc_data_out;
                        rd_reenc_state <= RD_RE_DONE;
                    end
                end

                RD_RE_DONE: begin
                    rd_reenc_state <= RD_RE_IDLE;
                end

                default: rd_reenc_state <= RD_RE_IDLE;
            endcase
        end
    end

    // Read main FSM
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rd_state      <= RD_IDLE;
            rd_id_r       <= '0;
            rd_addr_r     <= '0;
            rd_len_r      <= '0;
            rd_size_r     <= '0;
            rd_burst_r    <= '0;
            rd_cache_r    <= '0;
            rd_prot_r     <= '0;
            rd_qos_r      <= '0;
            rd_region_r   <= '0;
            rd_user_r     <= 1'b0;
            rd_lock_r     <= '0;
            rd_in_bb      <= 1'b0;
            rd_mc_data_r  <= '0;
            rd_mc_last_r  <= 1'b0;
            rd_blk_ctr    <= '0;
            rd_busy       <= 1'b0;
        end else begin
            case (rd_state)
                RD_IDLE: begin
                    rd_busy <= 1'b0;
                    if (s_arvalid) begin
                        rd_in_bb <= addr_in_bb(s_araddr);
                        if (addr_in_bb(s_araddr)) begin
                            // Capture AR and check for RAW hazard
                            rd_id_r     <= s_arid;
                            rd_addr_r   <= s_araddr;
                            rd_len_r    <= s_arlen;
                            rd_size_r   <= s_arsize;
                            rd_burst_r  <= s_arburst;
                            rd_cache_r  <= s_arcache;
                            rd_prot_r   <= s_arprot;
                            rd_qos_r    <= s_arqos;
                            rd_region_r <= s_arregion;
                            rd_user_r   <= s_aruser;
                            rd_lock_r   <= s_arlock;
                            rd_blk_ctr  <= addr_to_blk_ctr(s_araddr);
                            rd_busy     <= 1'b1;

                            if (wr_fifo_has_pending)
                                rd_state <= RD_RAW_STALL;
                            else
                                rd_state <= RD_MC_AR;
                        end
                        // Non-BB reads are handled by passthrough (no state change)
                    end
                end

                RD_RAW_STALL: begin
                    // Wait until write FIFO drains
                    if (!wr_fifo_has_pending)
                        rd_state <= RD_MC_AR;
                end

                RD_MC_AR: begin
                    if (m_arready) begin
                        rd_state <= RD_MC_RDATA;
                    end
                end

                RD_MC_RDATA: begin
                    if (m_rvalid) begin
                        rd_mc_data_r <= m_rdata;
                        rd_mc_last_r <= m_rlast;
                        rd_state     <= RD_TAG_FETCH;
                    end
                end

                RD_TAG_FETCH: begin
                    // Tag read takes 1 cycle (BRAM)
                    if (tag_rd_valid) begin
                        rd_state <= RD_REENC;
                        // Kick the read re-encryption sub-FSM
                        rd_reenc_state <= RD_RE_DEC_FEED; // cross-FSM trigger
                    end
                end

                RD_REENC: begin
                    if (rd_reenc_state == RD_RE_DONE) begin
                        rd_state <= RD_RESPOND;
                    end
                end

                RD_RESPOND: begin
                    if (s_rready) begin
                        rd_state <= RD_IDLE;
                    end
                end

                default: rd_state <= RD_IDLE;
            endcase
        end
    end

    // Tag read interface
    assign tag_rd_en  = (rd_state == RD_TAG_FETCH) || (rd_state == RD_MC_RDATA && m_rvalid);
    assign tag_rd_idx = addr_to_cl_idx(rd_addr_r);

    // Read AR handshake
    // BB reads: accepted when idle (latch internally)
    // Passthrough reads: forward directly to MC
    logic rd_pt_active;
    assign rd_pt_active = s_arvalid && !addr_in_bb(s_araddr) && (rd_state == RD_IDLE);

    assign s_arready = (rd_state == RD_IDLE) &&
                       (addr_in_bb(s_araddr) ? !wr_fifo_has_pending : m_arready);

    // MC read address channel mux
    always_comb begin
        if (rd_state == RD_MC_AR) begin
            // BB intercepted read
            m_arvalid  = 1'b1;
            m_arid     = rd_id_r;
            m_araddr   = rd_addr_r;
            m_arlen    = '0;            // Single beat
            m_arsize   = 3'b110;        // 64 bytes
            m_arburst  = 2'b01;         // INCR
            m_arcache  = 4'b0011;
            m_arprot   = 3'b000;
            m_arqos    = 4'b0000;
            m_arregion = 4'b0000;
            m_aruser   = 1'b1;          // target_hdm = 1
            m_arlock   = 2'b00;
        end else if (rd_pt_active) begin
            // Passthrough read
            m_arvalid  = s_arvalid;
            m_arid     = s_arid;
            m_araddr   = s_araddr;
            m_arlen    = s_arlen;
            m_arsize   = s_arsize;
            m_arburst  = s_arburst;
            m_arcache  = s_arcache;
            m_arprot   = s_arprot;
            m_arqos    = s_arqos;
            m_arregion = s_arregion;
            m_aruser   = s_aruser;
            m_arlock   = s_arlock;
        end else begin
            m_arvalid  = 1'b0;
            m_arid     = '0;
            m_araddr   = '0;
            m_arlen    = '0;
            m_arsize   = '0;
            m_arburst  = '0;
            m_arcache  = '0;
            m_arprot   = '0;
            m_arqos    = '0;
            m_arregion = '0;
            m_aruser   = 1'b0;
            m_arlock   = '0;
        end
    end

    // MC read data: consumed by BB FSM or forwarded to slave
    assign m_rready = rd_in_bb ? (rd_state == RD_MC_RDATA) :
                      s_rready;

    // Read data response to slave
    always_comb begin
        if (rd_state == RD_RESPOND) begin
            // BB intercepted: return K1-encrypted data
            s_rvalid = 1'b1;
            s_rid    = rd_id_r;
            s_rdata  = auth_error ? '0 : rd_k1_data_r;
            s_rresp  = auth_error ? 2'b10 : 2'b00; // SLVERR on auth failure
            s_rlast  = 1'b1;
            s_ruser  = 1'b0;
        end else if (!rd_in_bb && rd_state == RD_IDLE) begin
            // Passthrough: forward MC response directly
            s_rvalid = m_rvalid;
            s_rid    = m_rid;
            s_rdata  = m_rdata;
            s_rresp  = m_rresp;
            s_rlast  = m_rlast;
            s_ruser  = m_ruser;
        end else begin
            s_rvalid = 1'b0;
            s_rid    = '0;
            s_rdata  = '0;
            s_rresp  = '0;
            s_rlast  = 1'b0;
            s_ruser  = 1'b0;
        end
    end

    // =====================================================================
    // AES-GCM-256 instances
    // =====================================================================
    // 4 instances total: 2 for write path (K1 decrypt, K2 encrypt),
    //                    2 for read  path (K2 decrypt, K1 encrypt).
    // Write and read paths are independent and can operate concurrently.

    aes_gcm_256 u_wr_decrypt_k1 (
        .clk            (clk),
        .rst_n          (rst_n),
        .zeroize        (!keys_valid),
        .start          (wr_dec_start),
        .encrypt        (1'b0),             // Decrypt
        .ready          (wr_dec_ready),
        .done           (wr_dec_done),
        .auth_fail      (wr_dec_auth_fail),
        .auth_valid     (),
        .key            (k1_key),
        .key_valid      (keys_valid),
        .iv             (wr_dec_iv),
        .data_in        (wr_dec_data_in),
        .data_valid     (wr_dec_data_valid),
        .data_ready     (),
        .data_last      (wr_dec_data_last),
        .data_blocks    (3'd4),
        .data_out       (wr_dec_data_out),
        .data_out_valid (wr_dec_out_valid),
        .aad            (wr_aad),
        .aad_valid      (wr_dec_start),
        .aad_ready      (),
        .aad_last       (1'b1),
        .tag_out        (wr_dec_tag_out),
        .tag_in         (128'h0),           // No tag to verify on writes
        .tag_valid      ()
    );

    aes_gcm_256 u_wr_encrypt_k2 (
        .clk            (clk),
        .rst_n          (rst_n),
        .zeroize        (!keys_valid),
        .start          (wr_enc_start),
        .encrypt        (1'b1),             // Encrypt
        .ready          (wr_enc_ready),
        .done           (wr_enc_done),
        .auth_fail      (),
        .auth_valid     (),
        .key            (k2_key),
        .key_valid      (keys_valid),
        .iv             (wr_enc_iv),
        .data_in        (wr_enc_data_in),
        .data_valid     (wr_enc_data_valid),
        .data_ready     (),
        .data_last      (wr_enc_data_last),
        .data_blocks    (3'd4),
        .data_out       (wr_enc_data_out),
        .data_out_valid (wr_enc_out_valid),
        .aad            (wr_aad),
        .aad_valid      (wr_enc_start),
        .aad_ready      (),
        .aad_last       (1'b1),
        .tag_out        (wr_enc_tag_out),
        .tag_in         (128'h0),
        .tag_valid      ()
    );

    aes_gcm_256 u_rd_decrypt_k2 (
        .clk            (clk),
        .rst_n          (rst_n),
        .zeroize        (!keys_valid),
        .start          (rd_dec_start),
        .encrypt        (1'b0),             // Decrypt K2
        .ready          (rd_dec_ready),
        .done           (rd_dec_done),
        .auth_fail      (rd_dec_auth_fail),
        .auth_valid     (),
        .key            (k2_key),
        .key_valid      (keys_valid),
        .iv             (rd_dec_iv),
        .data_in        (rd_dec_data_in),
        .data_valid     (rd_dec_data_valid),
        .data_ready     (),
        .data_last      (rd_dec_data_last),
        .data_blocks    (3'd4),
        .data_out       (rd_dec_data_out),
        .data_out_valid (rd_dec_out_valid),
        .aad            (rd_aad),
        .aad_valid      (rd_dec_start),
        .aad_ready      (),
        .aad_last       (1'b1),
        .tag_out        (rd_dec_tag_out),
        .tag_in         (tag_rd_data),      // Verify stored K2 tag
        .tag_valid      ()
    );

    aes_gcm_256 u_rd_encrypt_k1 (
        .clk            (clk),
        .rst_n          (rst_n),
        .zeroize        (!keys_valid),
        .start          (rd_enc_start),
        .encrypt        (1'b1),             // Encrypt K1
        .ready          (rd_enc_ready),
        .done           (rd_enc_done),
        .auth_fail      (),
        .auth_valid     (),
        .key            (k1_key),
        .key_valid      (keys_valid),
        .iv             (rd_enc_iv),
        .data_in        (rd_enc_data_in),
        .data_valid     (rd_enc_data_valid),
        .data_ready     (),
        .data_last      (rd_enc_data_last),
        .data_blocks    (3'd4),
        .data_out       (rd_enc_data_out),
        .data_out_valid (rd_enc_out_valid),
        .aad            (rd_aad),
        .aad_valid      (rd_enc_start),
        .aad_ready      (),
        .aad_last       (1'b1),
        .tag_out        (rd_enc_tag_out),
        .tag_in         (128'h0),
        .tag_valid      ()
    );

endmodule
