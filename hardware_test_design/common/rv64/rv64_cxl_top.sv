// rv64_cxl_top.sv - Direct AXI4 integration of Chipyard RocketChip with CXL
// Architecture: DigitalTop -> Width Converter -> AES-GCM Crypto -> CXL IP
//
// TEE Memory Encryption: Selective encryption based on address range.
// Transactions to the encrypted region go through AES-GCM-256.
// All other transactions bypass crypto and go directly to CXL IP.

module rv64_cxl_top #(
    // Encrypted memory region (device-local address space).
    // CXL.mem transactions in [BASE, END) go through AES-GCM.
    // Matches WithAFUMemPort 16GB. R-Tile CXL IP uses zero-based offsets.
    parameter logic [51:0] ENCRYPTED_BASE = 52'h0_0000_0000,
    parameter logic [51:0] ENCRYPTED_END  = 52'h4_0000_0000,  // 16GB
    parameter bit NATIVE_MMIO_ENABLE = 1'b0
) (
    // System clocks
    input  logic        sys_clk,
    input  logic        sys_rst_n,
    input  logic        cxl_clk,
    input  logic        cxl_rst_n,

    // AXI4 interface to CXL controller (512-bit, 52-bit addr)
    output logic        m_axi_awvalid,
    input  logic        m_axi_awready,
    output logic [11:0] m_axi_awid,
    output logic [51:0] m_axi_awaddr,
    output logic [7:0]  m_axi_awlen,
    output logic [2:0]  m_axi_awsize,
    output logic [1:0]  m_axi_awburst,
    output logic [1:0]  m_axi_awlock,
    output logic [3:0]  m_axi_awcache,
    output logic [2:0]  m_axi_awprot,
    output logic [3:0]  m_axi_awqos,
    output logic [3:0]  m_axi_awregion,
    output logic [31:0] m_axi_awuser,

    output logic        m_axi_wvalid,
    input  logic        m_axi_wready,
    output logic [511:0] m_axi_wdata,
    output logic [63:0] m_axi_wstrb,
    output logic        m_axi_wlast,

    input  logic        m_axi_bvalid,
    output logic        m_axi_bready,
    input  logic [11:0] m_axi_bid,
    input  logic [1:0]  m_axi_bresp,

    output logic        m_axi_arvalid,
    input  logic        m_axi_arready,
    output logic [11:0] m_axi_arid,
    output logic [51:0] m_axi_araddr,
    output logic [7:0]  m_axi_arlen,
    output logic [2:0]  m_axi_arsize,
    output logic [1:0]  m_axi_arburst,
    output logic [1:0]  m_axi_arlock,
    output logic [3:0]  m_axi_arcache,
    output logic [2:0]  m_axi_arprot,
    output logic [3:0]  m_axi_arqos,
    output logic [3:0]  m_axi_arregion,
    output logic [31:0] m_axi_aruser,

    input  logic        m_axi_rvalid,
    output logic        m_axi_rready,
    input  logic [11:0] m_axi_rid,
    input  logic [511:0] m_axi_rdata,
    input  logic [1:0]  m_axi_rresp,
    input  logic        m_axi_rlast,

    // TEE key status (key loaded via MMIO from firmware)
    output logic         tee_key_ready,

    // Protected Rocket-owned native CSR path (sys_clk). No host bus owner.
    output logic native_cfg_write, native_cfg_read,
    output logic [11:0] native_cfg_address,
    output logic [31:0] native_cfg_writedata,
    output logic [3:0] native_cfg_byteenable,
    input logic native_cfg_ready,
    input logic [31:0] native_cfg_readdata,

    // K1/K2 key outputs for P2P DMA re-encryption engine
    output logic [255:0] k1_aes_key,
    output logic [95:0]  k1_aes_iv_base,
    output logic [255:0] k2_aes_key,
    output logic [95:0]  k2_aes_iv_base,
    output logic         keys_valid_out,

    // Atomic secure-session control for the sys_clk -> ip2hdm_clk CDC.
    output logic [63:0]  secure_session_id,
    output logic [31:0]  secure_session_epoch,
    output logic         secure_session_direction,
    output logic [15:0]  secure_session_stream_id,
    output logic [63:0]  secure_session_initial_sequence,
    output logic         secure_session_commit,
    output logic         secure_session_revoke,
    output logic         secure_session_lease_refresh,
    output logic         trusted_policy_run,
    output logic         trusted_attestation_authorized,
    output logic [63:0]  trusted_authorized_session_id,
    output logic         trusted_root_evidence_live,
    // Observational only; cannot write the private boot/trust CSRs from PF1.
    output logic [63:0]  boot_diagnostic_status,
    // Transport readiness controls whether a new atomic CDC snapshot can be
    // accepted.  Crypto readiness is returned by the live HDM translator and
    // is the security-policy prerequisite for entering RUN.
    input  logic         secure_session_transport_ready,
    // A lease refresh snapshots control metadata, not a replacement data
    // context. Accepted data obligations must not block its CDC handshake.
    input  logic         secure_session_lease_transport_ready,
    input  logic         secure_session_crypto_ready,
    // Separate receipt from the destination domain: a key slot alone does not
    // prove that the committed CXL session was accepted.
    input  logic         secure_session_context_live,

    output logic         iopmp_mirror_cfg_write,
    output logic [1:0]   iopmp_mirror_cfg_index,
    output logic         iopmp_mirror_entry_enable,
    output logic         iopmp_mirror_allow_read,
    output logic         iopmp_mirror_allow_write,
    output logic [63:0]  iopmp_mirror_base,
    output logic [63:0]  iopmp_mirror_limit,
    output logic [15:0]  iopmp_mirror_source_mask,
    output logic         iopmp_mirror_lock,

    // JTAG debug interface
    input  logic        jtag_tck,
    input  logic        jtag_tms,
    input  logic        jtag_tdi,
    output logic        jtag_tdo,

    // UART
    output logic        uart_tx,
    input  logic        uart_rx,

    // Status outputs
    output logic        debug_dmactive,
    output logic        crypto_ready,       // Crypto engine initialized
    output logic        crypto_error,       // Authentication failure detected
    output logic [31:0] transaction_count,
    output logic [31:0] error_count,

    // SDM mailbox FIFO pass-through (documented commands only; not entropy or
    // configuration-authentication evidence).
    output logic [3:0]  sdm_avmm_address,
    output logic        sdm_avmm_write,
    output logic        sdm_avmm_read,
    output logic [31:0] sdm_avmm_writedata,
    input  logic [31:0] sdm_avmm_readdata,
    input  logic        sdm_avmm_readdatavalid,
    input  logic        sdm_avmm_waitrequest,

    // Attestation courier BAR view after the CAFU->sys_clk CDC bridge.
    input  logic [11:0] attest_host_address,
    input  logic        attest_host_write,
    input  logic        attest_host_read,
    input  logic [63:0] attest_host_writedata,
    input  logic [7:0]  attest_host_byteenable,
    output logic        attest_host_waitrequest,
    output logic [63:0] attest_host_readdata,
    output logic        attest_host_readdatavalid,

    // key_install_mailbox interface (host writes payload via CXL.io BAR;
    // Rocket reads payload via MMIO and acks consume.)
    input  logic                  kim_msg_ready,
    input  logic [18:0][63:0]     kim_msg_data,    // packed: 19 × 64-bit
    output logic                  kim_msg_consume,

    // Memory fence — gates host ip2hdm writes (sys_clk domain)
    //   fence_enable: 1 = block all host CXL.mem writes (default on reset)
    //   cfg_window:   1 = allow writes to config page only (0x100000-0x101000)
    output logic        mem_fence_enable,
    output logic        mem_cfg_window,

    // Hardware-owned secure-boot admission boundary. Later integration
    // connects these to the transactional IOPMP/data-path gate.
    output logic        bulk_data_enable,
    output logic        control_plane_enable,
    output logic        security_zeroize,

    input  logic        security_scrub_request,
    input  logic        security_scrub_epoch,
    output logic        security_clients_scrub_done,
    output logic        security_clients_scrub_ack_epoch,

    // Retained PF1 teardown controller phase interface.  These are requests
    // and epoch-qualified proofs; none is itself a platform reset.
    input  logic        teardown_epoch,
    input  logic        fw_quiesce_request,
    input  logic        rocket_stop_new_axi,
    input  logic        rocket_local_reset_request,
    input  logic        private_scrub_request,
    input  logic        restart_release_request,
    input  logic        pre_reset_fault,
    input  logic        post_reset_fault,
    input  logic        candidate_protocol_fault,
    input  logic        runtime_reload_enable,
    output logic        firmware_quiesced_ack,
    output logic        firmware_quiesced_ack_epoch,
    output logic        rocket_initial_drain_done,
    output logic        rocket_initial_drain_ack_epoch,
    output logic        rocket_local_reset_observed,
    output logic        rocket_local_reset_ack_epoch,
    output logic        sys_scrub_done,
    output logic        sys_scrub_ack_epoch,
    output logic        restart_locked_ready,
    output logic        restart_locked_ready_epoch,
    output logic        restart_drain_done,
    output logic        restart_drain_ack_epoch,
    output logic        runtime_reload_request,
    output logic        runtime_reload_unlocked_state,
    output logic        runtime_reload_lock_rearmed,
    output logic [31:0] security_island_boot_generation,
    output logic        fresh_root_generation_valid,
    output logic [31:0] fresh_root_generation,
    output logic        root_refresh_pending
);

    // =========================================================================
    // Generated Rocket memory port (512-bit cache lines, 35-bit address,
    // 12-bit ID).  The separate MMIO port below is already 64-bit.
    // =========================================================================
    logic        rocket_aw_valid, rocket_aw_ready;
    logic [11:0] rocket_aw_id;
    logic [34:0] rocket_aw_addr;
    logic [7:0]  rocket_aw_len;
    logic [2:0]  rocket_aw_size;
    logic [1:0]  rocket_aw_burst;
    logic        rocket_aw_lock;
    logic [3:0]  rocket_aw_cache;
    logic [2:0]  rocket_aw_prot;
    logic [3:0]  rocket_aw_qos;

    logic        rocket_w_valid, rocket_w_ready;
    logic [511:0] rocket_w_data;
    logic [63:0]  rocket_w_strb;
    logic        rocket_w_last;

    logic        rocket_b_valid, rocket_b_ready;
    logic [11:0] rocket_b_id;
    logic [1:0]  rocket_b_resp;

    logic        rocket_ar_valid, rocket_ar_ready;
    logic [11:0] rocket_ar_id;
    logic [34:0] rocket_ar_addr;
    logic [7:0]  rocket_ar_len;
    logic [2:0]  rocket_ar_size;
    logic [1:0]  rocket_ar_burst;
    logic        rocket_ar_lock;
    logic [3:0]  rocket_ar_cache;
    logic [2:0]  rocket_ar_prot;
    logic [3:0]  rocket_ar_qos;

    logic        rocket_r_valid, rocket_r_ready;
    logic [11:0] rocket_r_id;
    logic [511:0] rocket_r_data;
    logic [1:0]  rocket_r_resp;
    logic        rocket_r_last;

    // 64-bit private side of the cache-line adapter.  The existing private
    // memories intentionally remain narrow and burst eight 64-bit beats.
    logic        private_aw_valid, private_aw_ready;
    logic [3:0]  private_aw_id;
    logic [34:0] private_aw_addr;
    logic [7:0]  private_aw_len;
    logic [2:0]  private_aw_size;
    logic [1:0]  private_aw_burst;
    logic        private_aw_lock;
    logic [3:0]  private_aw_cache;
    logic [2:0]  private_aw_prot;
    logic [3:0]  private_aw_qos;
    logic        private_w_valid, private_w_ready;
    logic [63:0] private_w_data;
    logic [7:0]  private_w_strb;
    logic        private_w_last;
    logic        private_b_valid, private_b_ready;
    logic [11:0] private_b_id;
    logic [1:0]  private_b_resp;
    logic        private_ar_valid, private_ar_ready;
    logic [3:0]  private_ar_id;
    logic [34:0] private_ar_addr;
    logic [7:0]  private_ar_len;
    logic [2:0]  private_ar_size;
    logic [1:0]  private_ar_burst;
    logic        private_ar_lock;
    logic [3:0]  private_ar_cache;
    logic [2:0]  private_ar_prot;
    logic [3:0]  private_ar_qos;
    logic        private_r_valid, private_r_ready;
    logic [11:0] private_r_id;
    logic [511:0] private_r_data;
    logic [1:0]  private_r_resp;
    logic        private_r_last;
    logic        private_write_route;
    logic        private_read_route;
    logic        external_write_route;
    logic        private_aw_ready_target, private_w_ready_target;
    logic        private_b_valid_target;
    logic [3:0]  private_b_id_target;
    logic [1:0]  private_b_resp_target;
    logic        private_ar_ready_target;
    logic        private_r_valid_target;
    logic [3:0]  private_r_id_target;
     logic [63:0] private_r_data_target;
     logic [1:0]  private_r_resp_target;
     logic        private_r_last_target;
     wire         aw_is_private;
     wire         ar_is_private;

    axi4_512_to_64_cacheline_adapter u_private_cacheline_adapter (
        .clk(sys_clk), .rst_n(sys_rst_n),
        .s_axi_awvalid(rocket_aw_valid && aw_is_private &&
                       rocket_accept_enable),
        .s_axi_awready(private_aw_ready), .s_axi_awid(rocket_aw_id),
        .s_axi_awaddr(rocket_aw_addr), .s_axi_awlen(rocket_aw_len),
        .s_axi_awsize(rocket_aw_size), .s_axi_awburst(rocket_aw_burst),
        .s_axi_awlock(rocket_aw_lock), .s_axi_awcache(rocket_aw_cache),
        .s_axi_awprot(rocket_aw_prot), .s_axi_awqos(rocket_aw_qos),
        .s_axi_wvalid(rocket_w_valid &&
                      (private_write_route ||
                       (rocket_aw_valid && aw_is_private && private_aw_ready))),
        .s_axi_wready(private_w_ready), .s_axi_wdata(rocket_w_data),
        .s_axi_wstrb(rocket_w_strb), .s_axi_wlast(rocket_w_last),
        .s_axi_bvalid(private_b_valid), .s_axi_bready(rocket_b_ready),
        .s_axi_bid(private_b_id), .s_axi_bresp(private_b_resp),
        .s_axi_arvalid(rocket_ar_valid && ar_is_private &&
                       rocket_accept_enable),
        .s_axi_arready(private_ar_ready), .s_axi_arid(rocket_ar_id),
        .s_axi_araddr(rocket_ar_addr), .s_axi_arlen(rocket_ar_len),
        .s_axi_arsize(rocket_ar_size), .s_axi_arburst(rocket_ar_burst),
        .s_axi_arlock(rocket_ar_lock), .s_axi_arcache(rocket_ar_cache),
        .s_axi_arprot(rocket_ar_prot), .s_axi_arqos(rocket_ar_qos),
        .s_axi_rvalid(private_r_valid), .s_axi_rready(rocket_r_ready),
        .s_axi_rid(private_r_id), .s_axi_rdata(private_r_data),
        .s_axi_rresp(private_r_resp), .s_axi_rlast(private_r_last),
        .m_axi_awvalid(private_aw_valid), .m_axi_awready(private_aw_ready_target),
        .m_axi_awid(private_aw_id), .m_axi_awaddr(private_aw_addr),
        .m_axi_awlen(private_aw_len), .m_axi_awsize(private_aw_size),
        .m_axi_awburst(private_aw_burst), .m_axi_awlock(private_aw_lock),
        .m_axi_awcache(private_aw_cache), .m_axi_awprot(private_aw_prot),
        .m_axi_awqos(private_aw_qos),
        .m_axi_wvalid(private_w_valid), .m_axi_wready(private_w_ready_target),
        .m_axi_wdata(private_w_data), .m_axi_wstrb(private_w_strb),
        .m_axi_wlast(private_w_last),
        .m_axi_bvalid(private_b_valid_target), .m_axi_bready(private_b_ready),
        .m_axi_bid(private_b_id_target), .m_axi_bresp(private_b_resp_target),
        .m_axi_arvalid(private_ar_valid), .m_axi_arready(private_ar_ready_target),
        .m_axi_arid(private_ar_id), .m_axi_araddr(private_ar_addr),
        .m_axi_arlen(private_ar_len), .m_axi_arsize(private_ar_size),
        .m_axi_arburst(private_ar_burst), .m_axi_arlock(private_ar_lock),
        .m_axi_arcache(private_ar_cache), .m_axi_arprot(private_ar_prot),
        .m_axi_arqos(private_ar_qos),
        .m_axi_rvalid(private_r_valid_target), .m_axi_rready(private_r_ready),
        .m_axi_rid(private_r_id_target), .m_axi_rdata(private_r_data_target),
        .m_axi_rresp(private_r_resp_target), .m_axi_rlast(private_r_last_target)
    );

    // Dedicated uncached control-plane AXI port.  The cacheable mem_axi4_0
    // port is cache-line granular and therefore cannot address 32-bit trust
    // CSRs.  Keep all CXLTEE control traffic on this 8-byte MMIO port.
    logic        rocket_mmio_aw_valid, rocket_mmio_aw_ready;
    logic [3:0]  rocket_mmio_aw_id;
    logic [34:0] rocket_mmio_aw_addr;
    logic [7:0]  rocket_mmio_aw_len;
    logic [2:0]  rocket_mmio_aw_size;
    logic [1:0]  rocket_mmio_aw_burst;
    logic        rocket_mmio_aw_lock;
    logic [3:0]  rocket_mmio_aw_cache;
    logic [2:0]  rocket_mmio_aw_prot;
    logic [3:0]  rocket_mmio_aw_qos;

    logic        rocket_mmio_w_valid, rocket_mmio_w_ready;
    logic [63:0] rocket_mmio_w_data;
    logic [7:0]  rocket_mmio_w_strb;
    logic        rocket_mmio_w_last;

    logic        rocket_mmio_b_valid, rocket_mmio_b_ready;
    logic [3:0]  rocket_mmio_b_id;
    logic [1:0]  rocket_mmio_b_resp;

    logic        rocket_mmio_ar_valid, rocket_mmio_ar_ready;
    logic [3:0]  rocket_mmio_ar_id;
    logic [34:0] rocket_mmio_ar_addr;
    logic [7:0]  rocket_mmio_ar_len;
    logic [2:0]  rocket_mmio_ar_size;
    logic [1:0]  rocket_mmio_ar_burst;
    logic        rocket_mmio_ar_lock;
    logic [3:0]  rocket_mmio_ar_cache;
    logic [2:0]  rocket_mmio_ar_prot;
    logic [3:0]  rocket_mmio_ar_qos;

    logic        rocket_mmio_r_valid, rocket_mmio_r_ready;
    logic [3:0]  rocket_mmio_r_id;
    logic [63:0] rocket_mmio_r_data;
    logic [1:0]  rocket_mmio_r_resp;
    logic        rocket_mmio_r_last;

    // =========================================================================
    // TEE MMIO Registers. Legacy readable key/salt/HKDF CSRs have been
    // removed; all key staging is write-only through cxltee_stage1_mmio.
    //   0x24       : STATUS          (read: trust key/error status)
    //   0x30       : DEBUG_STATUS    (write: status code visible via JTAG)
    // =========================================================================
    // =========================================================================
    // Boot ROM - firmware loaded via $readmemh, Rocket jumps here from TLROM
    // =========================================================================
    localparam BOOT_ROM_WORDS = 512;  // 512 x 64-bit = 4096 bytes
    localparam logic [34:0] BOOT_BASE = 35'h0_8000_0000;
    localparam logic [34:0] BOOT_END  = 35'h0_8000_1000;  // 4KB
    localparam logic [34:0] STAGE1_BASE = 35'h0_8000_1000;
    localparam logic [34:0] STAGE1_END  = 35'h0_8002_1000; // 128KB
    localparam logic [34:0] RUNTIME_BASE = 35'h0_8004_0000;
    localparam logic [34:0] RUNTIME_END  = 35'h0_8008_0000; // 256KB
    localparam logic [34:0] WORKSPACE_BASE = 35'h0_8008_0000;
    localparam logic [34:0] WORKSPACE_END  = 35'h0_8009_0000; // 64KB

    logic [63:0] boot_rom [0:BOOT_ROM_WORDS-1];
    initial $readmemh("rv64/stage0.hex", boot_rom);

    // MMIO at the top of Rocket's address space, above usable CXL memory.
    // The generator exports this aperture on mmio_axi4_0, not mem_axi4_0.
    // Host CXL traffic never touches this — separate m_axi_* bus
    localparam logic [34:0] MMIO_BASE = 35'h4_7FFC_0000;
    localparam logic [34:0] MMIO_END  = 35'h4_8000_0000;

    logic [31:0]  debug_status_reg;
    logic [1:0]  mem_fence_reg;  // [0]=fence_enable [1]=cfg_window
    logic [1:0] mmio_region;  // 00=mbox, 01=dma, 10=trng, 11=tee_csr
    logic [31:0] secure_boot_rdata;
    logic [2:0]  secure_boot_state;
    logic [7:0]  secure_boot_error;
    assign boot_diagnostic_status = {
        debug_status_reg, 16'h5331, secure_boot_error,
        security_zeroize, runtime_exec_admitted, trusted_root_evidence_live,
        control_plane_enable, bulk_data_enable, secure_boot_state
    };
    logic        secure_runtime_exec_enable;
    logic        local_mmio_idle;
    logic        local_write_busy;
    logic        local_read_busy;
    logic [31:0] trust_rdata;
    logic        trust_wr_en, trust_rd_en;
    logic        attest_fw_write, attest_fw_read;
    logic        attest_fw_waitrequest, attest_fw_readdatavalid;
    logic [63:0] attest_fw_readdata;
    logic [255:0] trust_active_key;
    logic         trust_active_key_valid;
    logic [255:0] trust_tx_key, trust_rx_key;
    logic         trust_tx_valid, trust_rx_valid;
    logic [255:0] trust_producer_key;
    logic         trust_producer_valid, trust_gpu_keys_ready;
    logic         trust_keys_ready;
    logic         runtime_evidence_current;
    logic         runtime_evidence_epoch;
    logic [63:0]  trust_authorized_session_id;
    logic         trust_root_of_trust_ready;
    logic         trust_scrub_done, trust_scrub_ack_epoch;
    logic         fw_teardown_ack_valid, fw_teardown_ack_epoch;
    logic         boot_reset_locked, boot_reset_ack_epoch;
    (* keep *) logic rocket_local_rst_n;
    logic         rocket_accept_enable;
    logic         restart_quarantine_active;
    logic         root_refresh_current;
    wire          restart_restricted_active = restart_quarantine_active ||
        root_refresh_pending ||
        // Fault cancellation of the erase release must not drop this restriction.
        (security_scrub_close && (trust_bootstrap_release_q ||
         candidate_protocol_fault || pre_reset_fault || post_reset_fault));
    logic         runtime_reload_request_raw;
    logic         runtime_reload_unlocked, runtime_write_lock_active;
    logic         runtime_exec_admitted;
    logic         stage1_scrub_busy, stage1_scrub_done, stage1_scrub_epoch;
    logic         workspace_scrub_busy, workspace_scrub_done;
    logic         workspace_scrub_epoch;
    logic [7:0]   rocket_obligation_count;
    logic [1:0]   rocket_axi_accept_count, rocket_axi_retire_count;
    logic [1:0]   rocket_mmio_accept_count, rocket_mmio_retire_count;
    logic [1:0]   converter_accept_count, converter_retire_count;
    wire security_scrub_pending =
        security_scrub_epoch != security_clients_scrub_ack_epoch;
    wire security_scrub_close = security_scrub_request ||
                                security_scrub_pending ||
                                private_scrub_request;
    // Release only the trust-client erase command after the existing
    // restricted-restart proofs. Public close and native admission stay closed.
    logic trust_bootstrap_release_q, trust_bootstrap_release_epoch;
    wire trust_bootstrap_release_current = trust_bootstrap_release_q &&
        trust_bootstrap_release_epoch == security_scrub_epoch &&
        !candidate_protocol_fault && !pre_reset_fault && !post_reset_fault;
    wire trust_scrub_request_wire = private_scrub_request ||
        (security_scrub_request && !trust_bootstrap_release_current);
    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            trust_bootstrap_release_q <= 1'b0;
            trust_bootstrap_release_epoch <= 1'b0;
        end else if (!security_scrub_request || private_scrub_request ||
                     candidate_protocol_fault || pre_reset_fault ||
                     post_reset_fault ||
                     trust_bootstrap_release_epoch != security_scrub_epoch) begin
            trust_bootstrap_release_q <= 1'b0;
            trust_bootstrap_release_epoch <= security_scrub_epoch;
        end else if (restart_release_request && restart_quarantine_active &&
                     rocket_accept_enable && sys_scrub_done &&
                     sys_scrub_ack_epoch == security_scrub_epoch &&
                     trust_scrub_done &&
                     trust_scrub_ack_epoch == security_scrub_epoch &&
                     session_staging_zero) begin
            // Retain through quarantine exit/root refresh until public reopen.
            trust_bootstrap_release_q <= 1'b1;
            trust_bootstrap_release_epoch <= security_scrub_epoch;
        end
    end
    wire trust_scrub_epoch_wire = private_scrub_request ? teardown_epoch :
                                  security_scrub_epoch;
    wire session_staging_zero = secure_session_id == 0 &&
        secure_session_epoch == 0 && !secure_session_direction &&
        secure_session_stream_id == 0 &&
        secure_session_initial_sequence == 0 &&
        !secure_session_commit && !secure_session_revoke;
    assign runtime_exec_admitted = secure_runtime_exec_enable &&
                                   runtime_write_lock_active;

    // Signed runtime source: immutable data, never an execution window.
    localparam logic [34:0] IMAGE_BASE = 35'h0_800a_0000;
    localparam logic [34:0] IMAGE_END = 35'h0_800c_0000;

    // Address decode
    wire aw_is_mmio = (rocket_mmio_aw_addr >= MMIO_BASE) &&
                      (rocket_mmio_aw_addr < MMIO_END) &&
                      !native_claim_aw;
    wire ar_is_mmio = (rocket_mmio_ar_addr >= MMIO_BASE) &&
                      (rocket_mmio_ar_addr < MMIO_END) &&
                      !native_claim_ar;
    logic restart_mmio_aw_allowed;
    logic restart_mmio_ar_allowed;
    cxltee_restart_mmio_filter u_restart_mmio_filter (
        .awaddr(rocket_mmio_aw_addr), .araddr(rocket_mmio_ar_addr),
        .root_refresh_phase(root_refresh_pending &&
                            !restart_quarantine_active),
        .aw_allowed(restart_mmio_aw_allowed),
        .ar_allowed(restart_mmio_ar_allowed)
    );
    wire ar_is_boot = (rocket_ar_addr >= BOOT_BASE) && (rocket_ar_addr < BOOT_END);
    wire aw_is_image = (rocket_aw_addr >= IMAGE_BASE) && (rocket_aw_addr < IMAGE_END);
    wire aw_is_stage1 = (rocket_aw_addr >= STAGE1_BASE) &&
                        (rocket_aw_addr < STAGE1_END);
    wire ar_is_image = (rocket_ar_addr >= IMAGE_BASE) && (rocket_ar_addr < IMAGE_END);
    wire ar_is_stage1 = (rocket_ar_addr >= STAGE1_BASE) &&
                        (rocket_ar_addr < STAGE1_END);
    wire aw_is_runtime = (rocket_aw_addr >= RUNTIME_BASE) &&
                         (rocket_aw_addr < RUNTIME_END);
    wire ar_is_runtime = (rocket_ar_addr >= RUNTIME_BASE) &&
                         (rocket_ar_addr < RUNTIME_END);
    wire aw_is_workspace = (rocket_aw_addr >= WORKSPACE_BASE) &&
                           (rocket_aw_addr < WORKSPACE_END);
    wire ar_is_workspace = (rocket_ar_addr >= WORKSPACE_BASE) &&
                           (rocket_ar_addr < WORKSPACE_END);
    wire aw_is_boot = (rocket_aw_addr >= BOOT_BASE) &&
                      (rocket_aw_addr < BOOT_END);
     assign aw_is_private = aw_is_image || aw_is_boot || aw_is_stage1 || aw_is_runtime ||
                            aw_is_workspace;
     assign ar_is_private = ar_is_image || ar_is_boot || ar_is_stage1 || ar_is_runtime ||
                            ar_is_workspace;
    wire private_aw_is_boot = (private_aw_addr >= BOOT_BASE) &&
                              (private_aw_addr < BOOT_END);
    wire private_aw_is_image = (private_aw_addr >= IMAGE_BASE) && (private_aw_addr < IMAGE_END);
    wire private_aw_is_stage1 = (private_aw_addr >= STAGE1_BASE) &&
                                (private_aw_addr < STAGE1_END);
    wire private_aw_is_runtime = (private_aw_addr >= RUNTIME_BASE) &&
                                 (private_aw_addr < RUNTIME_END);
    wire private_aw_is_workspace = (private_aw_addr >= WORKSPACE_BASE) &&
                                   (private_aw_addr < WORKSPACE_END);
    wire private_ar_is_boot = (private_ar_addr >= BOOT_BASE) &&
                              (private_ar_addr < BOOT_END);
    wire private_ar_is_image = (private_ar_addr >= IMAGE_BASE) && (private_ar_addr < IMAGE_END);
    wire private_ar_is_stage1 = (private_ar_addr >= STAGE1_BASE) &&
                                (private_ar_addr < STAGE1_END);
    wire private_ar_is_runtime = (private_ar_addr >= RUNTIME_BASE) &&
                                 (private_ar_addr < RUNTIME_END);
    wire private_ar_is_workspace = (private_ar_addr >= WORKSPACE_BASE) &&
                                   (private_ar_addr < WORKSPACE_END);

    logic        stage1_awready;
    logic        stage1_wready;
    logic        stage1_bvalid;
    logic        stage1_bready;
    logic [3:0]  stage1_bid;
    logic [1:0]  stage1_bresp;
    logic        stage1_arready;
    logic        stage1_rvalid;
    logic        stage1_rready;
    logic [3:0]  stage1_rid;
    logic [63:0] stage1_rdata;
    logic [1:0]  stage1_rresp;
    logic        stage1_rlast;
    logic        stage1_write_selected;
    logic        stage1_read_selected;

    rv64_stage1_tcm u_stage1_tcm (
        .clk(sys_clk),
        .rst_n(sys_rst_n),
         .s_axi_awvalid(private_aw_valid && private_aw_is_stage1 &&
                        !local_write_busy),
        .s_axi_awready(stage1_awready),
         .s_axi_awid(private_aw_id),
         .s_axi_awaddr(private_aw_addr),
         .s_axi_awlen(private_aw_len),
         .s_axi_awsize(private_aw_size),
         .s_axi_awburst(private_aw_burst),
         .s_axi_wvalid(private_w_valid),
        .s_axi_wready(stage1_wready),
         .s_axi_wdata(private_w_data),
         .s_axi_wstrb(private_w_strb),
         .s_axi_wlast(private_w_last),
        .s_axi_bvalid(stage1_bvalid),
        .s_axi_bready(stage1_bready),
        .s_axi_bid(stage1_bid),
        .s_axi_bresp(stage1_bresp),
         .s_axi_arvalid(private_ar_valid && private_ar_is_stage1 &&
                        !local_read_busy),
        .s_axi_arready(stage1_arready),
         .s_axi_arid(private_ar_id),
         .s_axi_araddr(private_ar_addr),
         .s_axi_arlen(private_ar_len),
         .s_axi_arsize(private_ar_size),
         .s_axi_arburst(private_ar_burst),
        .s_axi_rvalid(stage1_rvalid),
        .s_axi_rready(stage1_rready),
        .s_axi_rid(stage1_rid),
        .s_axi_rdata(stage1_rdata),
        .s_axi_rresp(stage1_rresp),
        .s_axi_rlast(stage1_rlast),
        .write_selected(stage1_write_selected),
        .read_selected(stage1_read_selected),
        .scrub_request(private_scrub_request),
        .scrub_epoch(teardown_epoch),
        .firmware_quiesced(firmware_quiesced_ack &&
                            firmware_quiesced_ack_epoch == teardown_epoch),
        .local_reset_active(!rocket_local_rst_n),
        .scrub_busy(stage1_scrub_busy),
        .scrub_done(stage1_scrub_done),
        .scrub_done_epoch(stage1_scrub_epoch)
    );

    logic        runtime_awready;
    logic        runtime_wready;
    logic        runtime_bvalid;
    logic        runtime_bready;
    logic [3:0]  runtime_bid;
    logic [1:0]  runtime_bresp;
    logic        runtime_arready;
    logic        runtime_rvalid;
    logic        runtime_rready;
    logic [3:0]  runtime_rid;
    logic [63:0] runtime_rdata;
    logic [1:0]  runtime_rresp;
    logic        runtime_rlast;
    logic        runtime_write_selected;
    logic        runtime_read_selected;

    rv64_secure_local_ram #(
        .BASE_ADDR(RUNTIME_BASE),
        .END_ADDR(RUNTIME_END),
        .EXECUTABLE(1'b1),
        .LOCK_WRITES_ON_EXEC(1'b1)
    ) u_runtime_ram (
        .clk(sys_clk), .rst_n(sys_rst_n),
        .exec_enable(secure_runtime_exec_enable),
         .s_axi_awvalid(private_aw_valid && private_aw_is_runtime &&
                        !local_write_busy),
        .s_axi_awready(runtime_awready),
         .s_axi_awid(private_aw_id), .s_axi_awaddr(private_aw_addr),
         .s_axi_awlen(private_aw_len), .s_axi_awsize(private_aw_size),
         .s_axi_awburst(private_aw_burst),
         .s_axi_wvalid(private_w_valid), .s_axi_wready(runtime_wready),
         .s_axi_wdata(private_w_data), .s_axi_wstrb(private_w_strb),
         .s_axi_wlast(private_w_last),
        .s_axi_bvalid(runtime_bvalid), .s_axi_bready(runtime_bready),
        .s_axi_bid(runtime_bid), .s_axi_bresp(runtime_bresp),
         .s_axi_arvalid(private_ar_valid && private_ar_is_runtime &&
                        !local_read_busy),
        .s_axi_arready(runtime_arready),
         .s_axi_arid(private_ar_id), .s_axi_araddr(private_ar_addr),
         .s_axi_arlen(private_ar_len), .s_axi_arsize(private_ar_size),
         .s_axi_arburst(private_ar_burst), .s_axi_arprot(private_ar_prot),
        .s_axi_rvalid(runtime_rvalid), .s_axi_rready(runtime_rready),
        .s_axi_rid(runtime_rid), .s_axi_rdata(runtime_rdata),
        .s_axi_rresp(runtime_rresp), .s_axi_rlast(runtime_rlast),
        .write_selected(runtime_write_selected),
        .read_selected(runtime_read_selected),
        .scrub_request(1'b0), .scrub_epoch(teardown_epoch),
        .firmware_quiesced(firmware_quiesced_ack),
        .local_reset_active(!rocket_local_rst_n),
        .scrub_busy(), .scrub_done(), .scrub_done_epoch(),
        .reload_unlock_request(runtime_reload_enable &&
                               secure_boot_state != 3'd3),
        .reload_unlock_epoch(teardown_epoch),
        .current_reset_epoch(teardown_epoch),
        .reload_unlocked(runtime_reload_unlocked),
        .write_lock_active(runtime_write_lock_active)
    );

    logic        image_awready;
    logic        image_wready;
    logic        image_bvalid;
    logic        image_bready;
    logic [3:0]  image_bid;
    logic [1:0]  image_bresp;
    logic        image_arready;
    logic        image_rvalid;
    logic        image_rready;
    logic [3:0]  image_rid;
    logic [63:0] image_rdata;
    logic [1:0]  image_rresp;
    logic        image_rlast;
    logic        image_write_selected;
    logic        image_read_selected;

    rv64_secure_local_ram #(
        .BASE_ADDR(IMAGE_BASE),
        .END_ADDR(IMAGE_END),
        .EXECUTABLE(1'b0),
        .LOCK_WRITES_ON_EXEC(1'b0),
        .READ_ONLY(1'b1),
        .INIT_FILE("rv64/runtime.signed.hex")
    ) u_image_ram (
        .clk(sys_clk), .rst_n(sys_rst_n),
        .exec_enable(1'b0),
         .s_axi_awvalid(private_aw_valid && private_aw_is_image &&
                        !local_write_busy),
        .s_axi_awready(image_awready),
         .s_axi_awid(private_aw_id), .s_axi_awaddr(private_aw_addr),
         .s_axi_awlen(private_aw_len), .s_axi_awsize(private_aw_size),
         .s_axi_awburst(private_aw_burst),
         .s_axi_wvalid(private_w_valid), .s_axi_wready(image_wready),
         .s_axi_wdata(private_w_data), .s_axi_wstrb(private_w_strb),
         .s_axi_wlast(private_w_last),
        .s_axi_bvalid(image_bvalid), .s_axi_bready(image_bready),
        .s_axi_bid(image_bid), .s_axi_bresp(image_bresp),
         .s_axi_arvalid(private_ar_valid && private_ar_is_image &&
                        !local_read_busy),
        .s_axi_arready(image_arready),
         .s_axi_arid(private_ar_id), .s_axi_araddr(private_ar_addr),
         .s_axi_arlen(private_ar_len), .s_axi_arsize(private_ar_size),
         .s_axi_arburst(private_ar_burst), .s_axi_arprot(private_ar_prot),
        .s_axi_rvalid(image_rvalid), .s_axi_rready(image_rready),
        .s_axi_rid(image_rid), .s_axi_rdata(image_rdata),
        .s_axi_rresp(image_rresp), .s_axi_rlast(image_rlast),
        .write_selected(image_write_selected),
        .read_selected(image_read_selected),
        .scrub_request(1'b0), .scrub_epoch(teardown_epoch),
        .firmware_quiesced(firmware_quiesced_ack),
        .local_reset_active(!rocket_local_rst_n),
        .scrub_busy(), .scrub_done(), .scrub_done_epoch(),
        .reload_unlock_request(1'b0),
        .reload_unlock_epoch(teardown_epoch),
        .current_reset_epoch(teardown_epoch),
        .reload_unlocked(), .write_lock_active()
    );

    logic        workspace_awready;
    logic        workspace_wready;
    logic        workspace_bvalid;
    logic        workspace_bready;
    logic [3:0]  workspace_bid;
    logic [1:0]  workspace_bresp;
    logic        workspace_arready;
    logic        workspace_rvalid;
    logic        workspace_rready;
    logic [3:0]  workspace_rid;
    logic [63:0] workspace_rdata;
    logic [1:0]  workspace_rresp;
    logic        workspace_rlast;
    logic        workspace_write_selected;
    logic        workspace_read_selected;

    rv64_secure_local_ram #(
        .BASE_ADDR(WORKSPACE_BASE),
        .END_ADDR(WORKSPACE_END),
        .EXECUTABLE(1'b0),
        .LOCK_WRITES_ON_EXEC(1'b0)
    ) u_workspace_ram (
        .clk(sys_clk), .rst_n(sys_rst_n),
        .exec_enable(runtime_exec_admitted),
         .s_axi_awvalid(private_aw_valid && private_aw_is_workspace &&
                        !local_write_busy),
        .s_axi_awready(workspace_awready),
         .s_axi_awid(private_aw_id), .s_axi_awaddr(private_aw_addr),
         .s_axi_awlen(private_aw_len), .s_axi_awsize(private_aw_size),
         .s_axi_awburst(private_aw_burst),
         .s_axi_wvalid(private_w_valid), .s_axi_wready(workspace_wready),
         .s_axi_wdata(private_w_data), .s_axi_wstrb(private_w_strb),
         .s_axi_wlast(private_w_last),
        .s_axi_bvalid(workspace_bvalid), .s_axi_bready(workspace_bready),
        .s_axi_bid(workspace_bid), .s_axi_bresp(workspace_bresp),
         .s_axi_arvalid(private_ar_valid && private_ar_is_workspace &&
                        !local_read_busy),
        .s_axi_arready(workspace_arready),
         .s_axi_arid(private_ar_id), .s_axi_araddr(private_ar_addr),
         .s_axi_arlen(private_ar_len), .s_axi_arsize(private_ar_size),
         .s_axi_arburst(private_ar_burst), .s_axi_arprot(private_ar_prot),
        .s_axi_rvalid(workspace_rvalid), .s_axi_rready(workspace_rready),
        .s_axi_rid(workspace_rid), .s_axi_rdata(workspace_rdata),
        .s_axi_rresp(workspace_rresp), .s_axi_rlast(workspace_rlast),
        .write_selected(workspace_write_selected),
        .read_selected(workspace_read_selected),
        .scrub_request(private_scrub_request),
        .scrub_epoch(teardown_epoch),
        .firmware_quiesced(firmware_quiesced_ack &&
                            firmware_quiesced_ack_epoch == teardown_epoch),
        .local_reset_active(!rocket_local_rst_n),
        .scrub_busy(workspace_scrub_busy),
        .scrub_done(workspace_scrub_done),
        .scrub_done_epoch(workspace_scrub_epoch),
        .reload_unlock_request(1'b0), .reload_unlock_epoch(1'b0),
        .current_reset_epoch(teardown_epoch),
        .reload_unlocked(), .write_lock_active()
    );

    // Local bus FSM (handles MMIO registers + boot ROM reads)
    typedef enum logic [2:0] {
        MMIO_IDLE,
        MMIO_WRITE_DATA,
        MMIO_WRITE_RESP,
        MMIO_READ_RESP
    } mmio_state_t;
    mmio_state_t mmio_state;
    logic [3:0]  mmio_pending_id;
    logic [11:0] mmio_reg_addr;  // 12 bits: covers boot ROM (4KB) and MMIO regs
    logic [31:0] mmio_write_data32;
    logic session_command_commit, session_command_revoke, session_command_refresh;
    cxltee_session_command_decode u_session_command_decode (
        .command_word(mmio_write_data32), .keys_ready(trust_keys_ready),
        .commit_ready(secure_session_transport_ready),
        .lease_ready(secure_session_lease_transport_ready),
        .commit(session_command_commit), .revoke(session_command_revoke),
        .refresh(session_command_refresh)
    );
    // One accepted peripheral request owns one buffered AXI response. Policy
    // closure cannot discard this obligation; reset retains its existing scope.
    logic        mmio_read_issued, mmio_read_valid;
    logic [63:0] mmio_read_data;
    logic        mmio_read_source_valid;
    logic [63:0] mmio_read_source_data;
    wire mmio_read_accept = (mmio_state == MMIO_READ_RESP) &&
        !mmio_read_issued && !mmio_read_valid &&
        ((mmio_region == 2'b10) ? !sdm_avmm_waitrequest :
         (mmio_region == 2'b00) ? !attest_fw_waitrequest : 1'b1);
    logic        boot_read_active;
    logic [34:0] boot_read_addr;
    logic [2:0]  boot_read_beat;
    logic        boot_write_active;
    logic        boot_write_response;

    assign mmio_write_data32 = mmio_reg_addr[2] ?
                               rocket_mmio_w_data[63:32] :
                               rocket_mmio_w_data[31:0];

    function automatic logic [63:0] mmio_pack32(
        input logic [31:0] value,
        input logic        upper_lane
    );
        mmio_pack32 = upper_lane ? {value, 32'h0} : {32'h0, value};
    endfunction

    // Native access requires admitted runtime, live root generation and a
    // verified GPU session binding. Do not require native key-ready here:
    // firmware must first provision the driver-owned reservation/key.
    wire native_mmio_admitted = NATIVE_MMIO_ENABLE && runtime_exec_admitted &&
        runtime_evidence_current && trusted_root_evidence_live &&
        trusted_attestation_authorized && rocket_accept_enable &&
        !security_scrub_close && !restart_restricted_active;
    logic native_claim_aw,native_claim_ar,native_mmio_busy;
    logic native_awready,native_wready,native_bvalid,native_arready,native_rvalid,native_rlast;
    logic [3:0] native_bid,native_rid;
    logic [1:0] native_bresp,native_rresp;
    logic [63:0] native_rdata;
    cxltee_native_mmio_axi #(.ENABLE(NATIVE_MMIO_ENABLE)) u_native_mmio (
        .clk(sys_clk),.rst_n(sys_rst_n),.admission_enable(native_mmio_admitted),
        .accept_enable(rocket_accept_enable && local_mmio_idle &&
                       !stage1_write_selected && !runtime_write_selected &&
                       !workspace_write_selected && !image_write_selected && !stage1_read_selected &&
                       !runtime_read_selected && !workspace_read_selected && !image_read_selected),
        .awvalid(rocket_mmio_aw_valid),.awready(native_awready),
        .awaddr(rocket_mmio_aw_addr),.awid(rocket_mmio_aw_id),
        .awlen(rocket_mmio_aw_len),.awsize(rocket_mmio_aw_size),.awburst(rocket_mmio_aw_burst),
        .wvalid(rocket_mmio_w_valid),.wready(native_wready),
        .wdata(rocket_mmio_w_data),.wstrb(rocket_mmio_w_strb),.wlast(rocket_mmio_w_last),
        .bvalid(native_bvalid),.bready(rocket_mmio_b_ready),.bid(native_bid),.bresp(native_bresp),
        .arvalid(rocket_mmio_ar_valid),.arready(native_arready),
        .araddr(rocket_mmio_ar_addr),.arid(rocket_mmio_ar_id),
        .arlen(rocket_mmio_ar_len),.arsize(rocket_mmio_ar_size),.arburst(rocket_mmio_ar_burst),
        .rvalid(native_rvalid),.rready(rocket_mmio_r_ready),.rid(native_rid),
        .rdata(native_rdata),.rresp(native_rresp),.rlast(native_rlast),
        .claim_aw(native_claim_aw),.claim_ar(native_claim_ar),.busy(native_mmio_busy),
        .cfg_write(native_cfg_write),.cfg_read(native_cfg_read),.cfg_address(native_cfg_address),
        .cfg_writedata(native_cfg_writedata),.cfg_byteenable(native_cfg_byteenable),
        .cfg_ready(native_cfg_ready),.cfg_readdata(native_cfg_readdata)
    );
    assign local_mmio_idle = (mmio_state == MMIO_IDLE) && !native_mmio_busy;
    assign local_write_busy = !local_mmio_idle || stage1_write_selected ||
                              runtime_write_selected ||
                              workspace_write_selected || image_write_selected;
    assign local_read_busy = !local_mmio_idle || stage1_read_selected ||
                             runtime_read_selected || workspace_read_selected || image_read_selected;

    wire secure_boot_csr_hit = (mmio_region == 2'b11) &&
                               (mmio_reg_addr[11:4] == 8'h08);
    wire secure_boot_wr_en = (mmio_state == MMIO_WRITE_DATA) &&
                             rocket_mmio_w_valid && rocket_mmio_w_ready &&
                             secure_boot_csr_hit;
    assign trust_wr_en = (mmio_state == MMIO_WRITE_DATA) &&
                         rocket_mmio_w_valid && rocket_mmio_w_ready &&
                         (mmio_region == 2'b11) &&
                         (mmio_reg_addr >= 12'h100) &&
                         !(mmio_reg_addr >= 12'h800 && mmio_reg_addr < 12'ha00);
    assign trust_rd_en = (mmio_state == MMIO_READ_RESP) &&
                         !mmio_read_issued && !mmio_read_valid &&
                         (mmio_region == 2'b11) &&
                         (mmio_reg_addr == 12'h000 ||
                          mmio_reg_addr >= 12'h100) &&
                         !(mmio_reg_addr >= 12'h800 && mmio_reg_addr < 12'ha00);
    assign attest_fw_write = (mmio_state == MMIO_WRITE_DATA) &&
                             rocket_mmio_w_valid && (mmio_region == 2'b00);
    assign attest_fw_read = (mmio_state == MMIO_READ_RESP) &&
                            !mmio_read_issued && !mmio_read_valid &&
                            (mmio_region == 2'b00);

    // The full composed trust controller is in the production hierarchy.
    // The hard-security export stays invalid. The default profile requires
    // Stage1 to authenticate vendor evidence. A separately selected managed
    // image accepts only the distinct operator-controlled authority policy.
`ifdef CXLTEE_MANAGED_DEPLOYMENT
    localparam bit CXLTEE_ALLOW_MANAGED_DEPLOYMENT = `CXLTEE_MANAGED_DEPLOYMENT;
`else
    localparam bit CXLTEE_ALLOW_MANAGED_DEPLOYMENT = 1'b0;
`endif
    cxltee_trust_control #(
        .ALLOW_MANAGED_DEPLOYMENT(CXLTEE_ALLOW_MANAGED_DEPLOYMENT),
        .NATIVE_KEY_PROFILE(NATIVE_MMIO_ENABLE)
    ) u_cxltee_trust_control (
        .clk(sys_clk), .rst_n(sys_rst_n),
        .boot_wr_en(secure_boot_wr_en),
        .boot_addr(mmio_reg_addr[7:0]),
        .boot_wdata(mmio_write_data32),
        .boot_rdata(secure_boot_rdata),
        .trust_wr_en(trust_wr_en), .trust_rd_en(trust_rd_en),
        .trust_addr(mmio_reg_addr),
        .trust_wdata(mmio_write_data32), .trust_rdata(trust_rdata),
        .sdm_evidence_valid(1'b0),
        .configuration_authenticated(1'b0),
        .production_lifecycle(1'b0), .debug_locked(1'b0),
        .configuration_measurement('0),
        .root_refresh_authorized(restart_locked_ready &&
                                 !restart_quarantine_active),
        .current_boot_generation(security_island_boot_generation),
        .attest_host_address(attest_host_address),
        .attest_host_write(attest_host_write),
        .attest_host_read(attest_host_read),
        .attest_host_writedata(attest_host_writedata),
        .attest_host_byteenable(attest_host_byteenable),
        .attest_host_waitrequest(attest_host_waitrequest),
        .attest_host_readdata(attest_host_readdata),
        .attest_host_readdatavalid(attest_host_readdatavalid),
        .attest_fw_address(mmio_reg_addr),
        .attest_fw_write(attest_fw_write), .attest_fw_read(attest_fw_read),
        .attest_fw_writedata(rocket_mmio_w_data),
        .attest_fw_byteenable(rocket_mmio_w_strb),
        .attest_fw_waitrequest(attest_fw_waitrequest),
        .attest_fw_readdata(attest_fw_readdata),
        .attest_fw_readdatavalid(attest_fw_readdatavalid),
        .current_session_id(secure_session_id),
        .session_ready(secure_session_crypto_ready),
        .session_revoke(secure_session_revoke),
        .external_fatal_error(crypto_error),
        .crypto_direction(secure_session_direction),
        .active_key_to_crypto(trust_active_key),
        .active_key_valid(trust_active_key_valid),
        .active_tx_key(trust_tx_key), .active_rx_key(trust_rx_key),
        .active_tx_valid(trust_tx_valid), .active_rx_valid(trust_rx_valid),
        .active_producer_key(trust_producer_key),
        .active_producer_valid(trust_producer_valid),
        .gpu_keys_ready(trust_gpu_keys_ready),
        .req_valid(1'b0), .req_write(1'b0), .req_source('0),
        .req_address('0), .req_length_bytes('0),
        .request_grant(), .request_deny(),
        .policy_state(secure_boot_state), .policy_error(secure_boot_error),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(secure_runtime_exec_enable),
        .security_zeroize(security_zeroize),
        .iopmp_locked(), .keys_ready(trust_keys_ready),
        .runtime_measurement_digest(), .runtime_security_version(),
        .runtime_evidence_current(runtime_evidence_current),
        .runtime_evidence_epoch(runtime_evidence_epoch),
        .authorized_session_id(trust_authorized_session_id),
        .root_of_trust_ready(trust_root_of_trust_ready),
        .sdm_evidence_seen(), .sdm_root_lost(),
        .configuration_measurement_latched(),
        .fresh_root_generation_valid(fresh_root_generation_valid),
        .fresh_root_generation(fresh_root_generation),
        .root_refresh_current(root_refresh_current),
        .root_refresh_pending(root_refresh_pending),
        .iopmp_mirror_cfg_write(iopmp_mirror_cfg_write),
        .iopmp_mirror_cfg_index(iopmp_mirror_cfg_index),
        .iopmp_mirror_entry_enable(iopmp_mirror_entry_enable),
        .iopmp_mirror_allow_read(iopmp_mirror_allow_read),
        .iopmp_mirror_allow_write(iopmp_mirror_allow_write),
        .iopmp_mirror_base(iopmp_mirror_base),
        .iopmp_mirror_limit(iopmp_mirror_limit),
        .iopmp_mirror_source_mask(iopmp_mirror_source_mask),
        .iopmp_mirror_lock(iopmp_mirror_lock),
        .scrub_request(trust_scrub_request_wire),
        .scrub_epoch(trust_scrub_epoch_wire),
        .scrub_done(trust_scrub_done),
        .scrub_ack_epoch(trust_scrub_ack_epoch),
        .teardown_reset_request(private_scrub_request),
        .teardown_reset_epoch(teardown_epoch),
        .teardown_reset_locked(boot_reset_locked),
        .teardown_reset_ack_epoch(boot_reset_ack_epoch)
    );

    assign rocket_axi_accept_count =
        {1'b0, rocket_aw_valid && rocket_aw_ready} +
        {1'b0, rocket_ar_valid && rocket_ar_ready};
    assign rocket_axi_retire_count =
        {1'b0, rocket_b_valid && rocket_b_ready} +
        {1'b0, rocket_r_valid && rocket_r_ready && rocket_r_last};
    assign rocket_mmio_accept_count =
        {1'b0, rocket_mmio_aw_valid && rocket_mmio_aw_ready} +
        {1'b0, rocket_mmio_ar_valid && rocket_mmio_ar_ready};
    assign rocket_mmio_retire_count =
        {1'b0, rocket_mmio_b_valid && rocket_mmio_b_ready} +
        {1'b0, rocket_mmio_r_valid && rocket_mmio_r_ready &&
                rocket_mmio_r_last};
    assign converter_accept_count =
        {1'b0, private_aw_valid && private_aw_ready_target} +
        {1'b0, private_ar_valid && private_ar_ready_target};
    assign converter_retire_count =
        {1'b0, private_b_valid_target && private_b_ready} +
        {1'b0, private_r_valid_target && private_r_ready &&
                private_r_last_target};

    cxltee_rocket_security_island u_rocket_security_island (
        .clk(sys_clk), .sys_rst_n(sys_rst_n),
        .teardown_epoch(teardown_epoch),
        .fw_quiesce_request(fw_quiesce_request),
        .rocket_stop_new_axi(rocket_stop_new_axi),
        .rocket_local_reset_request(rocket_local_reset_request),
        .private_scrub_request(private_scrub_request),
        .restart_release_request(restart_release_request),
        .pre_reset_fault(pre_reset_fault),
        .post_reset_fault(post_reset_fault),
        .fw_ack_valid(fw_teardown_ack_valid),
        .fw_ack_epoch(fw_teardown_ack_epoch),
        .axi_accept(rocket_axi_accept_count),
        .axi_retire(rocket_axi_retire_count),
        .mmio_accept(rocket_mmio_accept_count),
        .mmio_retire(rocket_mmio_retire_count),
        .converter_accept(converter_accept_count),
        .converter_retire(converter_retire_count),
        .stage1_done(stage1_scrub_done),
        .stage1_epoch(stage1_scrub_epoch),
        .workspace_done(workspace_scrub_done),
        .workspace_epoch(workspace_scrub_epoch),
        .fabric_done(trust_scrub_done && session_staging_zero),
        .fabric_epoch(trust_scrub_ack_epoch),
        .boot_reset_locked(boot_reset_locked &&
                           boot_reset_ack_epoch == teardown_epoch),
        .zeroized_proof(security_zeroize && !trust_keys_ready),
        .runtime_reload_lock_rearmed(runtime_write_lock_active),
        .measured_locked_ready(secure_boot_state == 3'd3 &&
                               runtime_write_lock_active &&
                               runtime_evidence_current),
        .measured_epoch(runtime_evidence_epoch),
        .ip2hdm_reset_n(cxl_rst_n), .cxl_rst_n_sync(cxl_rst_n),
        .secure_writer_rst_n_sync(cxl_rst_n),
        .ip2cafu_avmm_rstn(cxl_rst_n), .mc_ipresetn(cxl_rst_n),
        .emif_reset_n(cxl_rst_n), .emif_cal_reset_n(cxl_rst_n),
        .firmware_quiesced_ack(firmware_quiesced_ack),
        .firmware_quiesced_ack_epoch(firmware_quiesced_ack_epoch),
        .rocket_initial_drain_done(rocket_initial_drain_done),
        .rocket_initial_drain_ack_epoch(rocket_initial_drain_ack_epoch),
        .rocket_local_reset_observed(rocket_local_reset_observed),
        .rocket_local_reset_ack_epoch(rocket_local_reset_ack_epoch),
        .sys_scrub_done(sys_scrub_done),
        .sys_scrub_ack_epoch(sys_scrub_ack_epoch),
        .restart_locked_ready(restart_locked_ready),
        .restart_locked_ready_epoch(restart_locked_ready_epoch),
        .restart_drain_done(restart_drain_done),
        .restart_drain_ack_epoch(restart_drain_ack_epoch),
        .rocket_local_rst_n(rocket_local_rst_n),
        .rocket_uncore_rst_n(), .rocket_debug_rst_n(),
        .rocket_debug_jtag_rst_n(),
        .rocket_accept_enable(rocket_accept_enable),
        .restart_quarantine_active(restart_quarantine_active),
        .runtime_reload_authorized(runtime_reload_request_raw),
        .boot_generation(security_island_boot_generation),
        .boot_generation_exhausted(),
        .obligation_count(rocket_obligation_count)
    );

    // MMIO register writes + state transitions
    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            mmio_state <= MMIO_IDLE;
            mmio_pending_id <= '0;
            mmio_read_issued <= 1'b0;
            mmio_read_valid <= 1'b0;
            mmio_read_data <= '0;
            mmio_reg_addr <= '0;
            debug_status_reg <= '0;
            secure_session_id <= '0;
            secure_session_epoch <= '0;
            secure_session_direction <= 1'b0;
            secure_session_stream_id <= '0;
            secure_session_initial_sequence <= '0;
            secure_session_commit <= 1'b0;
            secure_session_revoke <= 1'b0;
            secure_session_lease_refresh <= 1'b0;
            mem_fence_reg <= 2'b01;  // fence_enable=1, cfg_window=0 → block all host writes
            kim_msg_consume <= 1'b0;
            fw_teardown_ack_valid <= 1'b0;
            fw_teardown_ack_epoch <= 1'b0;
            mmio_region <= 2'b11;
        end else begin
            kim_msg_consume <= 1'b0;
            fw_teardown_ack_valid <= 1'b0;
            secure_session_commit <= 1'b0;
            secure_session_revoke <= 1'b0;
            secure_session_lease_refresh <= 1'b0;

            case (mmio_state)
                MMIO_IDLE: begin
                    if (aw_is_mmio && rocket_mmio_aw_valid &&
                        rocket_accept_enable &&
                        (!restart_restricted_active ||
                         restart_mmio_aw_allowed) && !local_write_busy) begin
                        mmio_pending_id <= rocket_mmio_aw_id;
                        mmio_region <= rocket_mmio_aw_addr[17:16];
                        mmio_reg_addr <= rocket_mmio_aw_addr[11:0];
                        mmio_state <= MMIO_WRITE_DATA;
                    end else if (ar_is_mmio && rocket_mmio_ar_valid &&
                                 !rocket_mmio_aw_valid &&
                                 rocket_accept_enable &&
                                 (!restart_restricted_active ||
                                  restart_mmio_ar_allowed) &&
                                 !local_read_busy) begin
                        mmio_pending_id <= rocket_mmio_ar_id;
                        mmio_region <= rocket_mmio_ar_addr[17:16];
                        mmio_reg_addr <= rocket_mmio_ar_addr[11:0];
                        mmio_read_issued <= 1'b0;
                        mmio_read_valid <= 1'b0;
                        mmio_read_data <= '0;
                        mmio_state <= MMIO_READ_RESP;
                    end
                end

                MMIO_WRITE_DATA: begin
                    kim_msg_consume <= 1'b0;
                    if (rocket_mmio_w_valid && rocket_mmio_w_ready) begin
                        if ((mmio_region == 2'b11) &&
                            (mmio_reg_addr == 12'h094) &&
                            (mmio_write_data32[31:2] == 0) &&
                            mmio_write_data32[0] &&
                            (mmio_write_data32[1] == teardown_epoch) &&
                            fw_quiesce_request) begin
                            fw_teardown_ack_valid <= 1'b1;
                            fw_teardown_ack_epoch <= teardown_epoch;
                        end
                        case (mmio_region)
                            2'b11: begin  // TEE CSR (0x4_7FFF_xxxx)
                                if (!secure_boot_csr_hit &&
                                    mmio_reg_addr < 12'h100) begin
                                  case (mmio_reg_addr[6:2])
                                    5'd12: begin
                                        debug_status_reg <= mmio_write_data32;
                                    end
                                    5'd18: mem_fence_reg <= mmio_write_data32[1:0]; // MEM_FENCE CSR
                                    5'd20: kim_msg_consume <= mmio_write_data32[0]; // 0x50: KIM_CONSUME
                                    5'd21: secure_session_id[31:0] <= mmio_write_data32;
                                    5'd22: secure_session_id[63:32] <= mmio_write_data32;
                                    5'd23: secure_session_epoch <= mmio_write_data32;
                                    5'd24: begin
                                        secure_session_direction <= mmio_write_data32[0];
                                        secure_session_stream_id <= mmio_write_data32[16:1];
                                    end
                                    5'd25: secure_session_initial_sequence[31:0] <= mmio_write_data32;
                                    5'd26: secure_session_initial_sequence[63:32] <= mmio_write_data32;
                                    5'd27: begin
                                        // bit1 revoke has priority and is always
                                        // permitted; bit0 commit also requires keys.
                                        if (session_command_revoke)
                                            secure_session_revoke <= 1'b1;
                                        else if (session_command_commit)
                                            secure_session_commit <= 1'b1;
                                        else if (session_command_refresh)
                                            secure_session_lease_refresh <= 1'b1;
                                    end
                                    default: ;
                                  endcase
                                end
                            end
                            2'b10: begin  // SDM mailbox FIFO (0x4_7FFE_xxxx)
                                // Driven combinationally until the SDM accepts it.
                            end
                            2'b01: begin  // (former DMA, now KIM_MSG payload — read-only by Rocket)
                                // Writes ignored
                            end
                            2'b00: begin  // (former mailbox tx — no longer used)
                                // Writes ignored
                            end
                        endcase
                        mmio_state <= MMIO_WRITE_RESP;
                    end
                end

                MMIO_WRITE_RESP: begin
                    if (rocket_mmio_b_ready)
                        mmio_state <= MMIO_IDLE;
                end

                MMIO_READ_RESP: begin
                    if (mmio_read_accept)
                        mmio_read_issued <= 1'b1;
                    // Include the launch edge for zero-latency Avalon slaves.
                    // Ignore unsolicited validity before acceptance and extra
                    // late validity once the first response is in custody.
                    if (!mmio_read_valid && mmio_read_source_valid &&
                        (mmio_read_issued || mmio_read_accept)) begin
                        mmio_read_data <= mmio_read_source_data;
                        mmio_read_valid <= 1'b1;
                    end
                    if (rocket_mmio_r_ready && rocket_mmio_r_valid) begin
                        mmio_state <= MMIO_IDLE;
                        mmio_read_issued <= 1'b0;
                        mmio_read_valid <= 1'b0;
                        mmio_read_data <= '0;
                    end
                end

            endcase

            // Teardown cannot discard an in-flight MMIO response, but it
            // does override every session-dependent side effect on the same
            // edge and leaves the host-memory fence closed.
            if (security_scrub_close) begin
                secure_session_id <= '0;
                secure_session_epoch <= '0;
                secure_session_direction <= 1'b0;
                secure_session_stream_id <= '0;
                secure_session_initial_sequence <= '0;
                secure_session_commit <= 1'b0;
                secure_session_revoke <= 1'b0;
                secure_session_lease_refresh <= 1'b0;
                kim_msg_consume <= 1'b0;
                mem_fence_reg <= 2'b01;
            end
        end
    end

    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            private_write_route <= 1'b0;
            external_write_route <= 1'b0;
            private_read_route <= 1'b0;
        end else begin
            if (rocket_aw_valid && rocket_aw_ready) begin
                private_write_route <= aw_is_private;
                external_write_route <= !aw_is_private;
            end
            if (rocket_b_valid && rocket_b_ready) begin
                private_write_route <= 1'b0;
                external_write_route <= 1'b0;
            end
            if (rocket_ar_valid && rocket_ar_ready)
                private_read_route <= ar_is_private;
            if (rocket_r_valid && rocket_r_ready && rocket_r_last)
                private_read_route <= 1'b0;
        end
    end

    // Boot ROM is a read-only private target.  Writes are consumed locally and
    // returned as DECERR so they cannot fall through to the CXL path.
    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            boot_read_active <= 1'b0;
            boot_read_addr <= '0;
            boot_read_beat <= '0;
            boot_write_active <= 1'b0;
            boot_write_response <= 1'b0;
        end else begin
            if (private_ar_valid && private_ar_ready_target &&
                private_ar_is_boot) begin
                boot_read_active <= 1'b1;
                boot_read_addr <= private_ar_addr;
                boot_read_beat <= '0;
            end else if (boot_read_active && private_r_valid_target &&
                         private_r_ready) begin
                if (boot_read_beat == 3'd7)
                    boot_read_active <= 1'b0;
                else
                    boot_read_beat <= boot_read_beat + 1'b1;
            end

            if (private_aw_valid && private_aw_ready_target && private_aw_is_boot)
                boot_write_active <= 1'b1;
            if (boot_write_active && private_w_valid && private_w_ready_target) begin
                boot_write_active <= 1'b0;
                boot_write_response <= 1'b1;
            end
            if (boot_write_response && private_b_valid_target && private_b_ready)
                boot_write_response <= 1'b0;
        end
    end

    // Width converter output (pre-crypto) - 512-bit.
    logic        wc_awvalid, wc_awready;
    logic [11:0] wc_awid;
    logic [51:0] wc_awaddr;
    logic [7:0]  wc_awlen;
    logic [2:0]  wc_awsize;
    logic [1:0]  wc_awburst;
    logic [1:0]  wc_awlock;
    logic [3:0]  wc_awcache;
    logic [2:0]  wc_awprot;
    logic [3:0]  wc_awqos;
    logic [3:0]  wc_awregion;
    logic        wc_wvalid, wc_wready;
    logic [511:0] wc_wdata;
    logic [63:0] wc_wstrb;
    logic        wc_wlast;
    logic        wc_bvalid, wc_bready;
    logic [11:0] wc_bid;
    logic [1:0]  wc_bresp;
    logic        wc_arvalid, wc_arready;
    logic [11:0] wc_arid;
    logic [51:0] wc_araddr;
    logic [7:0]  wc_arlen;
    logic [2:0]  wc_arsize;
    logic [1:0]  wc_arburst;
    logic [1:0]  wc_arlock;
    logic [3:0]  wc_arcache;
    logic [2:0]  wc_arprot;
    logic [3:0]  wc_arqos;
    logic [3:0]  wc_arregion;
    logic        wc_rvalid, wc_rready;
    logic [11:0] wc_rid;
    logic [511:0] wc_rdata;
    logic [1:0]  wc_rresp;
    logic        wc_rlast;

    // Address routing.  Private code/data RAM remains on mem_axi4_0; control
    // registers are served exclusively by the dedicated mmio_axi4_0 port.
    always_comb begin
        // Dedicated control-port defaults.
        rocket_mmio_aw_ready = rocket_accept_enable &&
            (mmio_state == MMIO_IDLE) && !local_write_busy && aw_is_mmio &&
            (!restart_restricted_active || restart_mmio_aw_allowed);
        rocket_mmio_w_ready = 1'b0;
        rocket_mmio_b_valid = (mmio_state == MMIO_WRITE_RESP);
        rocket_mmio_b_id = mmio_pending_id;
        rocket_mmio_b_resp = 2'b00;
        rocket_mmio_ar_ready = rocket_accept_enable &&
            (mmio_state == MMIO_IDLE) && !local_read_busy &&
            !rocket_mmio_aw_valid && ar_is_mmio &&
            (!restart_restricted_active || restart_mmio_ar_allowed);
        rocket_mmio_r_valid = 1'b0;
        rocket_mmio_r_id = mmio_pending_id;
        rocket_mmio_r_data = 64'h0;
        rocket_mmio_r_resp = 2'b00;
        rocket_mmio_r_last = 1'b1;

        mmio_read_source_valid = 1'b0;
        mmio_read_source_data = '0;

        // SDM commands remain asserted only until Avalon acceptance.
        sdm_avmm_write = (mmio_state == MMIO_WRITE_DATA) &&
                         rocket_mmio_w_valid && (mmio_region == 2'b10);
        sdm_avmm_writedata = mmio_write_data32;
        sdm_avmm_read = 1'b0;
        sdm_avmm_address = sdm_avmm_write ? mmio_reg_addr[5:2] : 4'd0;

        // The adapter's narrow target is selected only for private addresses.
        // Every other memory transaction stays wide and goes directly to the
        // CXL-side crypto bridge.
        private_aw_ready_target = 1'b0;
        private_w_ready_target = 1'b0;
        private_b_valid_target = 1'b0;
        private_b_id_target = '0;
        private_b_resp_target = 2'b10;
        private_ar_ready_target = 1'b0;
        private_r_valid_target = 1'b0;
        private_r_id_target = '0;
        private_r_data_target = '0;
        private_r_resp_target = 2'b10;
        private_r_last_target = 1'b1;

        stage1_bready = 1'b0;
        stage1_rready = 1'b0;
        runtime_bready = 1'b0;
        runtime_rready = 1'b0;
        image_bready = 1'b0;
        image_rready = 1'b0;
        workspace_bready = 1'b0;
        workspace_rready = 1'b0;

        if (private_aw_is_boot)
            private_aw_ready_target = !boot_write_active &&
                                      !boot_write_response;
        if (private_aw_is_stage1) begin
            private_aw_ready_target = !local_write_busy ? stage1_awready : 1'b0;
        end
        if (private_aw_is_runtime) begin
            private_aw_ready_target = !local_write_busy ? runtime_awready : 1'b0;
        end
        if (private_aw_is_image) begin
            private_aw_ready_target = !local_write_busy ? image_awready : 1'b0;
        end
        if (private_aw_is_workspace) begin
            private_aw_ready_target = !local_write_busy ? workspace_awready : 1'b0;
        end

        if (private_aw_is_boot)
            private_w_ready_target = boot_write_active;
        if (stage1_write_selected) begin
            private_w_ready_target = stage1_wready;
            private_b_valid_target = stage1_bvalid;
            private_b_id_target = stage1_bid;
            private_b_resp_target = stage1_bresp;
            stage1_bready = private_b_ready;
        end
        if (runtime_write_selected) begin
            private_w_ready_target = runtime_wready;
            private_b_valid_target = runtime_bvalid;
            private_b_id_target = runtime_bid;
            private_b_resp_target = runtime_bresp;
            runtime_bready = private_b_ready;
        end
        if (image_write_selected) begin
            private_w_ready_target = image_wready;
            private_b_valid_target = image_bvalid;
            private_b_id_target = image_bid;
            private_b_resp_target = image_bresp;
            image_bready = private_b_ready;
        end
        if (workspace_write_selected) begin
            private_w_ready_target = workspace_wready;
            private_b_valid_target = workspace_bvalid;
            private_b_id_target = workspace_bid;
            private_b_resp_target = workspace_bresp;
            workspace_bready = private_b_ready;
        end
        if (boot_write_response) begin
            private_b_valid_target = 1'b1;
            private_b_id_target = private_aw_id;
            private_b_resp_target = 2'b10;
        end
        if (mmio_state == MMIO_WRITE_DATA) begin
            case (mmio_region)
                2'b00: rocket_mmio_w_ready = !attest_fw_waitrequest;
                2'b10: rocket_mmio_w_ready = !sdm_avmm_waitrequest;
                default: rocket_mmio_w_ready = 1'b1;
            endcase
        end
        if (private_ar_is_boot)
            private_ar_ready_target = !local_read_busy && !boot_read_active;
        if (private_ar_is_stage1) begin
            private_ar_ready_target = !local_read_busy ? stage1_arready : 1'b0;
        end
        if (private_ar_is_runtime) begin
            private_ar_ready_target = !local_read_busy ? runtime_arready : 1'b0;
        end
        if (private_ar_is_image) begin
            private_ar_ready_target = !local_read_busy ? image_arready : 1'b0;
        end
        if (private_ar_is_workspace) begin
            private_ar_ready_target = !local_read_busy ? workspace_arready : 1'b0;
        end
        if (boot_read_active) begin
            private_r_valid_target = 1'b1;
            private_r_id_target = private_ar_id;
            private_r_data_target = boot_rom[int'(boot_read_addr[11:3]) +
                                             int'(boot_read_beat)];
            private_r_resp_target = 2'b00;
            private_r_last_target = (boot_read_beat == 3'd7);
        end
        if (stage1_read_selected) begin
            private_r_valid_target = stage1_rvalid;
            private_r_id_target = stage1_rid;
            private_r_data_target = stage1_rdata;
            private_r_resp_target = stage1_rresp;
            private_r_last_target = stage1_rlast;
            stage1_rready = private_r_ready;
        end
        if (runtime_read_selected) begin
            private_r_valid_target = runtime_rvalid;
            private_r_id_target = runtime_rid;
            private_r_data_target = runtime_rdata;
            private_r_resp_target = runtime_rresp;
            private_r_last_target = runtime_rlast;
            runtime_rready = private_r_ready;
        end
        if (image_read_selected) begin
            private_r_valid_target = image_rvalid;
            private_r_id_target = image_rid;
            private_r_data_target = image_rdata;
            private_r_resp_target = image_rresp;
            private_r_last_target = image_rlast;
            image_rready = private_r_ready;
        end
        if (workspace_read_selected) begin
            private_r_valid_target = workspace_rvalid;
            private_r_id_target = workspace_rid;
            private_r_data_target = workspace_rdata;
            private_r_resp_target = workspace_rresp;
            private_r_last_target = workspace_rlast;
            workspace_rready = private_r_ready;
        end

        wc_awvalid = rocket_aw_valid && !aw_is_private &&
                     rocket_accept_enable && !restart_restricted_active;
        wc_awid = rocket_aw_id;
        wc_awaddr = {{17{1'b0}}, rocket_aw_addr};
        wc_awlen = rocket_aw_len;
        wc_awsize = rocket_aw_size;
        wc_awburst = rocket_aw_burst;
        wc_awlock = {1'b0, rocket_aw_lock};
        wc_awcache = rocket_aw_cache;
        wc_awprot = rocket_aw_prot;
        wc_awqos = rocket_aw_qos;
        wc_awregion = 4'b0;
        rocket_aw_ready = rocket_accept_enable &&
            (aw_is_private ? private_aw_ready :
             (!restart_restricted_active && wc_awready));

        wc_wvalid = rocket_w_valid &&
                    (external_write_route ||
                     (rocket_aw_valid && !aw_is_private && wc_awready));
        wc_wdata = rocket_w_data;
        wc_wstrb = rocket_w_strb;
        wc_wlast = rocket_w_last;
        rocket_w_ready = external_write_route ? wc_wready :
                         ((private_write_route ||
                           (rocket_aw_valid && aw_is_private && private_aw_ready)) ?
                          private_w_ready : 1'b0);

        rocket_b_valid = private_write_route ? private_b_valid : wc_bvalid;
        rocket_b_id = private_write_route ? private_b_id : wc_bid;
        rocket_b_resp = private_write_route ? private_b_resp : wc_bresp;
        wc_bready = rocket_b_ready && !private_write_route;

        wc_arvalid = rocket_ar_valid && !ar_is_private &&
                     rocket_accept_enable && !restart_restricted_active;
        wc_arid = rocket_ar_id;
        wc_araddr = {{17{1'b0}}, rocket_ar_addr};
        wc_arlen = rocket_ar_len;
        wc_arsize = rocket_ar_size;
        wc_arburst = rocket_ar_burst;
        wc_arlock = {1'b0, rocket_ar_lock};
        wc_arcache = rocket_ar_cache;
        wc_arprot = rocket_ar_prot;
        wc_arqos = rocket_ar_qos;
        wc_arregion = 4'b0;
        rocket_ar_ready = rocket_accept_enable &&
            (ar_is_private ? private_ar_ready :
             (!restart_restricted_active && wc_arready));

        rocket_r_valid = private_read_route ? private_r_valid : wc_rvalid;
        rocket_r_id = private_read_route ? private_r_id : wc_rid;
        rocket_r_data = private_read_route ? private_r_data : wc_rdata;
        rocket_r_resp = private_read_route ? private_r_resp : wc_rresp;
        rocket_r_last = private_read_route ? private_r_last : wc_rlast;
        wc_rready = rocket_r_ready && !private_read_route;
        if (mmio_state == MMIO_READ_RESP) begin
            case (mmio_region)
                2'b11: begin  // TEE CSR
                    mmio_read_source_valid = 1'b1;
                    if (mmio_reg_addr == 12'h000) begin
                        mmio_read_source_data = mmio_pack32(
                            trust_rdata, mmio_reg_addr[2]);
                    end else if (mmio_reg_addr == 12'h090) begin
                        mmio_read_source_data = mmio_pack32(
                            {27'h0, root_refresh_pending,
                             restart_locked_ready,
                             pre_reset_fault || post_reset_fault,
                             teardown_epoch, fw_quiesce_request},
                            mmio_reg_addr[2]);
                    end else if (mmio_reg_addr == 12'h094) begin
                        mmio_read_source_data = 64'h0;
                    end else if (mmio_reg_addr == 12'h098) begin
                        mmio_read_source_data = mmio_pack32(
                            security_island_boot_generation,
                            mmio_reg_addr[2]);
                    end else if (secure_boot_csr_hit) begin
                        mmio_read_source_data = mmio_pack32(
                            secure_boot_rdata, mmio_reg_addr[2]);
                    end else if (mmio_reg_addr >= 12'h100) begin
                        mmio_read_source_data = mmio_pack32(
                            trust_rdata, mmio_reg_addr[2]);
                    end else begin
                      case (mmio_reg_addr[6:2])
                        5'd9:  mmio_read_source_data = mmio_pack32(
                            {30'h0, crypto_error, trust_keys_ready},
                            mmio_reg_addr[2]);
                        5'd12: mmio_read_source_data = mmio_pack32(debug_status_reg, mmio_reg_addr[2]);
                        5'd18: mmio_read_source_data = mmio_pack32(
                            {30'h0, mem_fence_reg}, mmio_reg_addr[2]);
                        5'd19: mmio_read_source_data = mmio_pack32(
                            {31'h0, kim_msg_ready}, mmio_reg_addr[2]);
                        5'd21: mmio_read_source_data = mmio_pack32(
                            secure_session_id[31:0], mmio_reg_addr[2]);
                        5'd22: mmio_read_source_data = mmio_pack32(
                            secure_session_id[63:32], mmio_reg_addr[2]);
                        5'd23: mmio_read_source_data = mmio_pack32(
                            secure_session_epoch, mmio_reg_addr[2]);
                        5'd24: mmio_read_source_data = mmio_pack32(
                            {15'h0, secure_session_stream_id,
                             secure_session_direction}, mmio_reg_addr[2]);
                        5'd25: mmio_read_source_data = mmio_pack32(
                            secure_session_initial_sequence[31:0], mmio_reg_addr[2]);
                        5'd26: mmio_read_source_data = mmio_pack32(
                            secure_session_initial_sequence[63:32], mmio_reg_addr[2]);
                        5'd27: mmio_read_source_data = 64'h0;
                        5'd28: mmio_read_source_data = mmio_pack32(
                            {24'h0, secure_session_lease_transport_ready,
                             secure_session_context_live,
                             NATIVE_MMIO_ENABLE, trust_producer_valid,
                             trust_gpu_keys_ready, secure_session_crypto_ready,
                             trust_keys_ready, secure_session_transport_ready},
                            mmio_reg_addr[2]);
                        default: mmio_read_source_data = 64'h0;
                      endcase
                    end
                end
                2'b10: begin  // SDM mailbox FIFO — wait for AVMM read response
                    sdm_avmm_address = mmio_reg_addr[5:2];
                    sdm_avmm_read = !mmio_read_issued && !mmio_read_valid;
                    mmio_read_source_valid = sdm_avmm_readdatavalid;
                    mmio_read_source_data = mmio_pack32(
                        sdm_avmm_readdata, mmio_reg_addr[2]);
                end
                2'b01: begin  // KIM_MSG payload (was DMA region) — read-only
                    mmio_read_source_valid = 1'b1;
                    // 19 × 8B words = 152 bytes; mmio_reg_addr[7:3] indexes 8B words
                    if (mmio_reg_addr[7:3] < 5'd19)
                        mmio_read_source_data = kim_msg_data[mmio_reg_addr[7:3]];
                    else
                        mmio_read_source_data = 64'h0;
                end
                2'b00: begin  // (former AVMM mailbox tx — no longer used)
                    mmio_read_source_valid = attest_fw_readdatavalid;
                    mmio_read_source_data = attest_fw_readdata;
                end
            endcase
            rocket_mmio_r_valid = mmio_read_valid;
            rocket_mmio_r_data = mmio_read_data;
        end
        // Sole response mux for the uncached master. Policy closure never
        // masks native responses accepted before closure.
        if (native_claim_aw && mmio_state == MMIO_IDLE)
            rocket_mmio_aw_ready = native_awready;
        if (native_claim_ar && mmio_state == MMIO_IDLE)
            rocket_mmio_ar_ready = native_arready;
        if (native_mmio_busy) begin
            rocket_mmio_w_ready = native_wready;
            rocket_mmio_b_valid = native_bvalid;
            rocket_mmio_b_id = native_bid;
            rocket_mmio_b_resp = native_bresp;
            rocket_mmio_r_valid = native_rvalid;
            rocket_mmio_r_id = native_rid;
            rocket_mmio_r_data = native_rdata;
            rocket_mmio_r_resp = native_rresp;
            rocket_mmio_r_last = native_rlast;
        end

    end

    // // Write path crypto (encrypt plaintext -> ciphertext)
    // logic         enc_start, enc_ready, enc_done;
    // logic [511:0] enc_data_in, enc_data_out;
    // logic         enc_data_valid, enc_out_valid;
    // logic         enc_data_last;
    // logic [127:0] enc_tag;

    // // Read path crypto (decrypt ciphertext -> plaintext)
    // logic         dec_start, dec_ready, dec_done;
    // logic [511:0] dec_data_in, dec_data_out;
    // logic         dec_data_valid, dec_out_valid;
    // logic         dec_data_last;
    // logic [127:0] dec_tag_expected;
    // logic         dec_auth_fail;

    // // IV counters (unique per transaction)
    // logic [31:0]  write_iv_counter;
    // logic [31:0]  read_iv_counter;

    // =========================================================================
    // Chipyard DigitalTop Instantiation
    // =========================================================================
    // Preserve security state at its registers; instance-wide preservation prevents M20K inference.
    DigitalTop u_digital_top (
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_clock(sys_clk),
        .auto_chipyard_prcictrl_domain_reset_setter_clock_in_member_allClocks_uncore_reset(!rocket_local_rst_n),
         .auto_mbus_fixedClockNode_anon_out_clock(),
         .auto_cbus_fixedClockNode_anon_out_clock(),
         .auto_cbus_fixedClockNode_anon_out_reset(),
         .auto_sbus_fixedClockNode_anon_out_clock(),
        .resetctrl_hartIsInReset_0(1'b0),
        .debug_clock(sys_clk),
        .debug_reset(!rocket_local_rst_n),
        .debug_systemjtag_jtag_TCK(jtag_tck),
        .debug_systemjtag_jtag_TMS(jtag_tms),
        .debug_systemjtag_jtag_TDI(jtag_tdi),
        .debug_systemjtag_jtag_TDO_data(jtag_tdo),
        .debug_systemjtag_reset(!rocket_local_rst_n),
        .debug_dmactive(debug_dmactive),
        .debug_dmactiveAck(debug_dmactive),
        .mem_axi4_0_aw_ready(rocket_aw_ready),
        .mem_axi4_0_aw_valid(rocket_aw_valid),
        .mem_axi4_0_aw_bits_id(rocket_aw_id),
        .mem_axi4_0_aw_bits_addr(rocket_aw_addr),
        .mem_axi4_0_aw_bits_len(rocket_aw_len),
        .mem_axi4_0_aw_bits_size(rocket_aw_size),
        .mem_axi4_0_aw_bits_burst(rocket_aw_burst),
        .mem_axi4_0_aw_bits_lock(rocket_aw_lock),
        .mem_axi4_0_aw_bits_cache(rocket_aw_cache),
        .mem_axi4_0_aw_bits_prot(rocket_aw_prot),
        .mem_axi4_0_aw_bits_qos(rocket_aw_qos),
        .mem_axi4_0_w_ready(rocket_w_ready),
        .mem_axi4_0_w_valid(rocket_w_valid),
        .mem_axi4_0_w_bits_data(rocket_w_data),
        .mem_axi4_0_w_bits_strb(rocket_w_strb),
        .mem_axi4_0_w_bits_last(rocket_w_last),
        .mem_axi4_0_b_valid(rocket_b_valid),
        .mem_axi4_0_b_ready(rocket_b_ready),
        .mem_axi4_0_b_bits_id(rocket_b_id),
        .mem_axi4_0_b_bits_resp(rocket_b_resp),
        .mem_axi4_0_ar_ready(rocket_ar_ready),
        .mem_axi4_0_ar_valid(rocket_ar_valid),
        .mem_axi4_0_ar_bits_id(rocket_ar_id),
        .mem_axi4_0_ar_bits_addr(rocket_ar_addr),
        .mem_axi4_0_ar_bits_len(rocket_ar_len),
        .mem_axi4_0_ar_bits_size(rocket_ar_size),
        .mem_axi4_0_ar_bits_burst(rocket_ar_burst),
        .mem_axi4_0_ar_bits_lock(rocket_ar_lock),
        .mem_axi4_0_ar_bits_cache(rocket_ar_cache),
        .mem_axi4_0_ar_bits_prot(rocket_ar_prot),
        .mem_axi4_0_ar_bits_qos(rocket_ar_qos),
        .mem_axi4_0_r_valid(rocket_r_valid),
        .mem_axi4_0_r_ready(rocket_r_ready),
        .mem_axi4_0_r_bits_id(rocket_r_id),
        .mem_axi4_0_r_bits_data(rocket_r_data),
        .mem_axi4_0_r_bits_resp(rocket_r_resp),
        .mem_axi4_0_r_bits_last(rocket_r_last),
        .mmio_axi4_0_aw_ready(rocket_mmio_aw_ready),
        .mmio_axi4_0_aw_valid(rocket_mmio_aw_valid),
        .mmio_axi4_0_aw_bits_id(rocket_mmio_aw_id),
        .mmio_axi4_0_aw_bits_addr(rocket_mmio_aw_addr),
        .mmio_axi4_0_aw_bits_len(rocket_mmio_aw_len),
        .mmio_axi4_0_aw_bits_size(rocket_mmio_aw_size),
        .mmio_axi4_0_aw_bits_burst(rocket_mmio_aw_burst),
        .mmio_axi4_0_aw_bits_lock(rocket_mmio_aw_lock),
        .mmio_axi4_0_aw_bits_cache(rocket_mmio_aw_cache),
        .mmio_axi4_0_aw_bits_prot(rocket_mmio_aw_prot),
        .mmio_axi4_0_aw_bits_qos(rocket_mmio_aw_qos),
        .mmio_axi4_0_w_ready(rocket_mmio_w_ready),
        .mmio_axi4_0_w_valid(rocket_mmio_w_valid),
        .mmio_axi4_0_w_bits_data(rocket_mmio_w_data),
        .mmio_axi4_0_w_bits_strb(rocket_mmio_w_strb),
        .mmio_axi4_0_w_bits_last(rocket_mmio_w_last),
        .mmio_axi4_0_b_valid(rocket_mmio_b_valid),
        .mmio_axi4_0_b_ready(rocket_mmio_b_ready),
        .mmio_axi4_0_b_bits_id(rocket_mmio_b_id),
        .mmio_axi4_0_b_bits_resp(rocket_mmio_b_resp),
        .mmio_axi4_0_ar_ready(rocket_mmio_ar_ready),
        .mmio_axi4_0_ar_valid(rocket_mmio_ar_valid),
        .mmio_axi4_0_ar_bits_id(rocket_mmio_ar_id),
        .mmio_axi4_0_ar_bits_addr(rocket_mmio_ar_addr),
        .mmio_axi4_0_ar_bits_len(rocket_mmio_ar_len),
        .mmio_axi4_0_ar_bits_size(rocket_mmio_ar_size),
        .mmio_axi4_0_ar_bits_burst(rocket_mmio_ar_burst),
        .mmio_axi4_0_ar_bits_lock(rocket_mmio_ar_lock),
        .mmio_axi4_0_ar_bits_cache(rocket_mmio_ar_cache),
        .mmio_axi4_0_ar_bits_prot(rocket_mmio_ar_prot),
        .mmio_axi4_0_ar_bits_qos(rocket_mmio_ar_qos),
        .mmio_axi4_0_r_valid(rocket_mmio_r_valid),
        .mmio_axi4_0_r_ready(rocket_mmio_r_ready),
        .mmio_axi4_0_r_bits_id(rocket_mmio_r_id),
        .mmio_axi4_0_r_bits_data(rocket_mmio_r_data),
         .mmio_axi4_0_r_bits_resp(rocket_mmio_r_resp),
         .mmio_axi4_0_r_bits_last(rocket_mmio_r_last),
         .custom_boot(1'b1),
         .serial_tl_0_in_ready(),
         .serial_tl_0_in_valid(1'b0),
         .serial_tl_0_in_bits_phit('0),
         .serial_tl_0_out_ready(1'b1),
         .serial_tl_0_out_valid(),
         .serial_tl_0_out_bits_phit(),
         .serial_tl_0_clock_in(sys_clk),
         .uart_0_txd(uart_tx),
        .uart_0_rxd(uart_rx),
        .clock_tap()
    );

    // The legacy readable key/salt bank and standalone HKDF path are gone.
    // Keep a registered, non-secret indication that the authenticated control
    // plane may accept write-only Stage-1 key commands.
    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n)
            tee_key_ready <= 1'b0;
        else
            tee_key_ready <= control_plane_enable && !security_zeroize &&
                             !security_scrub_close;
    end

    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            security_clients_scrub_done <= 1'b1;
            security_clients_scrub_ack_epoch <= 1'b0;
        end else if (security_scrub_pending) begin
            security_clients_scrub_done <= 1'b0;
            if (trust_scrub_done &&
                trust_scrub_ack_epoch == security_scrub_epoch &&
                session_staging_zero) begin
                security_clients_scrub_ack_epoch <= security_scrub_epoch;
                security_clients_scrub_done <= 1'b1;
            end
        end
    end

    assign crypto_ready = trust_keys_ready;
    assign trusted_policy_run = secure_boot_state == 3'd4;
    assign trusted_attestation_authorized =
        trust_authorized_session_id != 64'b0 &&
        trust_authorized_session_id == secure_session_id;
    assign trusted_authorized_session_id = trust_authorized_session_id;
    assign trusted_root_evidence_live = trust_root_of_trust_ready &&
        root_refresh_current && fresh_root_generation_valid &&
        fresh_root_generation == security_island_boot_generation;
    assign runtime_reload_request = runtime_reload_request_raw;
    assign runtime_reload_unlocked_state = runtime_reload_unlocked;
    assign runtime_reload_lock_rearmed = runtime_write_lock_active;

    // Memory fence outputs (firmware-controlled, gates host ip2hdm writes)
    assign mem_fence_enable = mem_fence_reg[0];
    assign mem_cfg_window   = mem_fence_reg[1];

    // DDR stores application ciphertext as-is. Re-encryption is owned by the
    // authenticated HDM record path, not by a second key owner here.

    // =========================================================================
    // Crypto Bridge FSM - bypass only (encrypt/decrypt commented out)
    // =========================================================================
    typedef enum logic [3:0] {
        CRYPTO_IDLE,
        // WRITE_ENCRYPT_START,
        // WRITE_ENCRYPT_DATA,
        // WRITE_ENCRYPT_WAIT,
        WRITE_FORWARD,
        WRITE_BYPASS,
        READ_FORWARD_ADDR,
        READ_WAIT_DATA,
        // READ_DECRYPT_START,
        // READ_DECRYPT_DATA,
        // READ_DECRYPT_WAIT,
        READ_RETURN
    } crypto_state_t;

    crypto_state_t crypto_state;

    // Buffered transaction data
    logic [511:0] crypto_wdata_buf;
    logic [63:0]  crypto_wstrb_buf;
    logic [511:0] crypto_rdata_buf;
    // logic [127:0] stored_tag;

    // Pending transaction info
    logic [11:0]  pending_awid, pending_arid;
    logic [51:0]  pending_awaddr, pending_araddr;
    logic [7:0]   pending_awlen, pending_arlen;

    assign crypto_error = 1'b0;

    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            crypto_state <= CRYPTO_IDLE;
            // AXI defaults
            m_axi_awvalid <= 1'b0;
            m_axi_wvalid <= 1'b0;
            m_axi_arvalid <= 1'b0;
            wc_awready <= 1'b0;
            wc_wready <= 1'b0;
            wc_arready <= 1'b0;
            wc_rvalid <= 1'b0;
            m_axi_rready <= 1'b0;
        end else begin
            case (crypto_state)
                CRYPTO_IDLE: begin
                    wc_awready <= 1'b1;
                    wc_arready <= 1'b1;

                    if (wc_awvalid) begin
                        pending_awid <= wc_awid;
                        pending_awaddr <= wc_awaddr;
                        pending_awlen <= wc_awlen;
                        wc_awready <= 1'b0;
                        crypto_state <= WRITE_BYPASS;
                    end else if (wc_arvalid) begin
                        pending_arid <= wc_arid;
                        pending_araddr <= wc_araddr;
                        pending_arlen <= wc_arlen;
                        wc_arready <= 1'b0;
                        crypto_state <= READ_FORWARD_ADDR;
                    end
                end

                // ========== WRITE BYPASS (no encryption) ==========
                WRITE_BYPASS: begin
                    wc_wready <= 1'b1;
                    if (wc_wvalid) begin
                        crypto_wdata_buf <= wc_wdata;
                        crypto_wstrb_buf <= wc_wstrb;
                        wc_wready <= 1'b0;
                        crypto_state <= WRITE_FORWARD;
                    end
                end

                WRITE_FORWARD: begin
                    // Forward data to CXL
                    m_axi_awvalid <= 1'b1;
                    m_axi_awid <= pending_awid;
                    m_axi_awaddr <= pending_awaddr;
                    m_axi_awlen <= pending_awlen;
                    m_axi_awsize <= 3'b110;  // 64 bytes
                    m_axi_awburst <= 2'b01;
                    m_axi_awlock <= 2'b00;
                    m_axi_awcache <= 4'b0011;
                    m_axi_awprot <= 3'b000;
                    m_axi_awqos <= 4'b0000;
                    m_axi_awregion <= 4'b0000;

                    m_axi_wvalid <= 1'b1;
                    m_axi_wdata <= crypto_wdata_buf;
                    m_axi_wstrb <= crypto_wstrb_buf;
                    m_axi_wlast <= 1'b1;

                    if (m_axi_awready && m_axi_wready) begin
                        m_axi_awvalid <= 1'b0;
                        m_axi_wvalid <= 1'b0;
                        crypto_state <= CRYPTO_IDLE;
                    end else if (m_axi_awready) begin
                        m_axi_awvalid <= 1'b0;
                    end else if (m_axi_wready) begin
                        m_axi_wvalid <= 1'b0;
                    end
                end

                // // ========== WRITE ENCRYPT PATH (commented out) ==========
                // WRITE_ENCRYPT_START: begin
                //     wc_wready <= 1'b1;
                //     if (wc_wvalid) begin
                //         crypto_wdata_buf <= wc_wdata;
                //         crypto_wstrb_buf <= wc_wstrb;
                //         wc_wready <= 1'b0;
                //         enc_start <= 1'b1;
                //         crypto_state <= WRITE_ENCRYPT_DATA;
                //     end
                // end
                //
                // WRITE_ENCRYPT_DATA: begin
                //     if (enc_ready) begin
                //         enc_data_in <= crypto_wdata_buf;
                //         enc_data_valid <= 1'b1;
                //         enc_data_last <= 1'b1;
                //         crypto_state <= WRITE_ENCRYPT_WAIT;
                //     end
                // end
                //
                // WRITE_ENCRYPT_WAIT: begin
                //     if (enc_out_valid) begin
                //         crypto_wdata_buf <= enc_data_out;
                //         stored_tag <= enc_tag;
                //         write_iv_counter <= write_iv_counter + 1;
                //         crypto_state <= WRITE_FORWARD;
                //     end
                // end

                // ========== READ PATH ==========
                READ_FORWARD_ADDR: begin
                    // Forward read address to CXL
                    m_axi_arvalid <= 1'b1;
                    m_axi_arid <= pending_arid;
                    m_axi_araddr <= pending_araddr;
                    m_axi_arlen <= pending_arlen;
                    m_axi_arsize <= 3'b110;
                    m_axi_arburst <= 2'b01;
                    m_axi_arlock <= 2'b00;
                    m_axi_arcache <= 4'b0011;
                    m_axi_arprot <= 3'b000;
                    m_axi_arqos <= 4'b0000;
                    m_axi_arregion <= 4'b0000;

                    if (m_axi_arready) begin
                        m_axi_arvalid <= 1'b0;
                        m_axi_rready <= 1'b1;
                        crypto_state <= READ_WAIT_DATA;
                    end
                end

                READ_WAIT_DATA: begin
                    if (m_axi_rvalid) begin
                        crypto_rdata_buf <= m_axi_rdata;
                        m_axi_rready <= 1'b0;
                        // Bypass: return data directly without decrypt
                        crypto_state <= READ_RETURN;
                    end
                end

                // // ========== READ DECRYPT PATH (commented out) ==========
                // READ_DECRYPT_START: begin
                //     if (dec_ready) begin
                //         dec_data_in <= crypto_rdata_buf;
                //         dec_data_valid <= 1'b1;
                //         dec_data_last <= 1'b1;
                //         crypto_state <= READ_DECRYPT_WAIT;
                //     end
                // end
                //
                // READ_DECRYPT_WAIT: begin
                //     if (dec_out_valid) begin
                //         crypto_rdata_buf <= dec_data_out;
                //         read_iv_counter <= read_iv_counter + 1;
                //         if (dec_auth_fail) begin
                //             crypto_error <= 1'b1;
                //         end
                //         crypto_state <= READ_RETURN;
                //     end
                // end

                READ_RETURN: begin
                    // Return data to Rocket
                    wc_rvalid <= 1'b1;
                    wc_rid <= pending_arid;
                    wc_rdata <= crypto_rdata_buf;
                    wc_rresp <= 2'b00;
                    wc_rlast <= 1'b1;

                    if (wc_rready) begin
                        wc_rvalid <= 1'b0;
                        crypto_state <= CRYPTO_IDLE;
                    end
                end

                default: crypto_state <= CRYPTO_IDLE;
            endcase
        end
    end

    // =========================================================================
    // Pass-through for write responses
    // =========================================================================
    assign wc_bvalid = m_axi_bvalid;
    assign wc_bid = m_axi_bid;
    assign wc_bresp = m_axi_bresp;
    assign m_axi_bready = wc_bready;

    // =========================================================================
    // CXL User Signals
    // =========================================================================
    assign m_axi_awuser = 32'h0;
    assign m_axi_aruser = 32'h0;

    // =========================================================================
    // Performance Counters
    // =========================================================================
    always_ff @(posedge sys_clk or negedge sys_rst_n) begin
        if (!sys_rst_n) begin
            transaction_count <= 32'h0;
            error_count <= 32'h0;
        end else begin
            if (m_axi_bvalid && m_axi_bready) begin
                transaction_count <= transaction_count + 1;
                if (m_axi_bresp != 2'b00) error_count <= error_count + 1;
            end
            if (m_axi_rvalid && m_axi_rready && m_axi_rlast) begin
                transaction_count <= transaction_count + 1;
                if (m_axi_rresp != 2'b00) error_count <= error_count + 1;
            end
        end
    end

    // =========================================================================
    // K1/K2 Key Outputs for P2P DMA Engine
    // =========================================================================
    // K1 is the producer/TD ingress domain. K2 is the NVIDIA H2D domain.
    // NVIDIA D2H remains separately retained for the reverse data path; it is
    // never substituted for the producer key.
    assign k1_aes_key     = trust_producer_key;
    assign k1_aes_iv_base = 96'h0;
    assign k2_aes_key     = trust_tx_key;
    assign k2_aes_iv_base = 96'h0;
    assign keys_valid_out = trust_keys_ready;

endmodule

// Shared command decoder, exercised independently of modeled boot evidence.
// COMMIT retains data-idle gating; REFRESH snapshots only the live control
// context. The destination validates session/epoch/authority for either path.
module cxltee_session_command_decode (
    input logic [31:0] command_word,
    input logic keys_ready, commit_ready, lease_ready,
    output logic commit, revoke, refresh
);
    assign revoke = command_word[1];
    assign commit = !revoke && keys_ready && commit_ready && command_word[0];
    assign refresh = !revoke && !commit && keys_ready && lease_ready && command_word[2];
endmodule
