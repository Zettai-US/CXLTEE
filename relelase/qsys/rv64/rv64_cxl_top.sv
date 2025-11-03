// Top-level integration of RocketChip TileLink with CXL Type2 bridge
// This module connects the RocketChip core to the host via CXL.cache protocol

module rv64_cxl_top (
    // System clocks
    input  logic        sys_clk,
    input  logic        sys_rst_n,
    input  logic        cxl_clk,
    input  logic        cxl_rst_n,

    // AXI4 interface to CXL controller (with CXL.cache extensions)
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
    output logic [31:0] m_axi_awuser,  // CXL opcode extension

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
    output logic [31:0] m_axi_aruser,  // CXL opcode extension

    input  logic        m_axi_rvalid,
    output logic        m_axi_rready,
    input  logic [11:0] m_axi_rid,
    input  logic [511:0] m_axi_rdata,
    input  logic [1:0]  m_axi_rresp,
    input  logic        m_axi_rlast,

    // CSR configuration interface
    input  logic        csr_req_valid,
    output logic        csr_req_ready,
    input  logic        csr_req_write,
    input  logic [11:0] csr_req_addr,
    input  logic [31:0] csr_req_wdata,

    output logic        csr_rsp_valid,
    input  logic        csr_rsp_ready,
    output logic [31:0] csr_rsp_rdata,
    output logic        csr_rsp_error,

    // Debug interface
    input  logic        debug_req,
    output logic        debug_ready,

    // Interrupts
    input  logic [7:0]  interrupts,

    // Status outputs
    output logic [31:0] transaction_count,
    output logic [31:0] error_count
);

    // TileLink interface signals
    logic        tl_a_valid;
    logic        tl_a_ready;
    logic [2:0]  tl_a_opcode;
    logic [2:0]  tl_a_param;
    logic [2:0]  tl_a_size;  // Fixed: should be 3 bits not 4
    logic [7:0]  tl_a_source;
    logic [51:0] tl_a_address;
    logic [63:0] tl_a_mask;   // Fixed: should be 64 bits for 512-bit data
    logic [511:0] tl_a_data;  // Fixed: should be 512 bits to match bridge
    logic        tl_a_corrupt;

    logic        tl_d_valid;
    logic        tl_d_ready;
    logic [2:0]  tl_d_opcode;
    logic [2:0]  tl_d_param;  // Fixed: should be 3 bits
    logic [2:0]  tl_d_size;   // Fixed: should be 3 bits not 4
    logic [7:0]  tl_d_source;
    logic [11:0] tl_d_sink;   // Fixed: should be 12 bits (ID_WIDTH)
    logic [511:0] tl_d_data;  // Fixed: should be 512 bits
    logic        tl_d_corrupt;

    logic        tl_b_valid;
    logic        tl_b_ready;
    logic [2:0]  tl_b_opcode;
    logic [2:0]  tl_b_param;  // Fixed: should be 3 bits
    logic [2:0]  tl_b_size;   // Fixed: should be 3 bits not 4
    logic [7:0]  tl_b_source;
    logic [51:0] tl_b_address;

    logic        tl_c_valid;
    logic        tl_c_ready;
    logic [2:0]  tl_c_opcode;
    logic [2:0]  tl_c_param;
    logic [2:0]  tl_c_size;   // Fixed: should be 3 bits not 4
    logic [7:0]  tl_c_source;
    logic [51:0] tl_c_address;
    logic [511:0] tl_c_data;  // Fixed: should be 512 bits

    logic        tl_e_valid;
    logic        tl_e_ready;
    logic [11:0] tl_e_sink;   // Fixed: should be 12 bits (ID_WIDTH)

    // Clock domain crossing signals (if needed)
    logic        tl_a_valid_cdc;
    logic        tl_a_ready_cdc;
    logic [2:0]  tl_a_opcode_cdc;
    logic [2:0]  tl_a_param_cdc;
    logic [2:0]  tl_a_size_cdc;      // Fixed: 3 bits
    logic [7:0]  tl_a_source_cdc;
    logic [51:0] tl_a_address_cdc;
    logic [63:0] tl_a_mask_cdc;      // Fixed: 64 bits
    logic [511:0] tl_a_data_cdc;     // Fixed: 512 bits
    logic        tl_a_corrupt_cdc;

    logic        tl_d_valid_cdc;
    logic        tl_d_ready_cdc;
    logic [2:0]  tl_d_opcode_cdc;
    logic [2:0]  tl_d_param_cdc;     // Fixed: 3 bits
    logic [2:0]  tl_d_size_cdc;      // Fixed: 3 bits
    logic [7:0]  tl_d_source_cdc;
    logic [11:0] tl_d_sink_cdc;      // Fixed: 12 bits
    logic [511:0] tl_d_data_cdc;     // Fixed: 512 bits
    logic        tl_d_corrupt_cdc;

    // Instantiate RocketChip with TileLink interface
    RocketTileLink u_rocket_tilelink (
        .clk            (sys_clk),
        .rst_n          (sys_rst_n),

        // TileLink interface
        .tl_a_valid     (tl_a_valid),
        .tl_a_ready     (tl_a_ready_cdc),
        .tl_a_opcode    (tl_a_opcode),
        .tl_a_param     (tl_a_param),
        .tl_a_size      (tl_a_size),
        .tl_a_source    (tl_a_source),
        .tl_a_address   (tl_a_address),
        .tl_a_mask      (tl_a_mask),
        .tl_a_data      (tl_a_data),
        .tl_a_corrupt   (tl_a_corrupt),

        .tl_d_valid     (tl_d_valid_cdc),
        .tl_d_ready     (tl_d_ready),
        .tl_d_opcode    (tl_d_opcode_cdc),
        .tl_d_param     (tl_d_param_cdc),
        .tl_d_size      (tl_d_size_cdc),
        .tl_d_source    (tl_d_source_cdc),
        .tl_d_sink      (tl_d_sink_cdc),
        .tl_d_data      (tl_d_data_cdc),
        .tl_d_corrupt   (tl_d_corrupt_cdc),

        .tl_b_valid     (tl_b_valid),
        .tl_b_ready     (tl_b_ready),
        .tl_b_opcode    (tl_b_opcode),
        .tl_b_param     (tl_b_param),
        .tl_b_size      (tl_b_size),
        .tl_b_source    (tl_b_source),
        .tl_b_address   (tl_b_address),

        .tl_c_valid     (tl_c_valid),
        .tl_c_ready     (tl_c_ready),
        .tl_c_opcode    (tl_c_opcode),
        .tl_c_param     (tl_c_param),
        .tl_c_size      (tl_c_size),
        .tl_c_source    (tl_c_source),
        .tl_c_address   (tl_c_address),
        .tl_c_data      (tl_c_data),

        .tl_e_valid     (tl_e_valid),
        .tl_e_ready     (tl_e_ready),
        .tl_e_sink      (tl_e_sink),

        // Debug and interrupts
        .debug_req      (debug_req),
        .debug_ready    (debug_ready),
        .interrupts     (interrupts)
    );

    // Clock domain crossing for TileLink to CXL domain
    // For simplicity, assuming synchronous for now (can add async FIFOs if needed)
    generate
        if (1) begin : gen_sync_cdc  // Change to 0 for async CDC
            // Direct connection (synchronous)
            assign tl_a_valid_cdc = tl_a_valid;
            assign tl_a_ready_cdc = tl_a_ready;
            assign tl_a_opcode_cdc = tl_a_opcode;
            assign tl_a_param_cdc = tl_a_param;
            assign tl_a_size_cdc = tl_a_size;
            assign tl_a_source_cdc = tl_a_source;
            assign tl_a_address_cdc = tl_a_address;
            assign tl_a_mask_cdc = tl_a_mask;
            assign tl_a_data_cdc = tl_a_data;
            assign tl_a_corrupt_cdc = tl_a_corrupt;

            assign tl_d_valid_cdc = tl_d_valid;
            assign tl_d_ready_cdc = tl_d_ready;
            assign tl_d_opcode_cdc = tl_d_opcode;
            assign tl_d_param_cdc = tl_d_param;
            assign tl_d_size_cdc = tl_d_size;
            assign tl_d_source_cdc = tl_d_source;
            assign tl_d_sink_cdc = tl_d_sink;
            assign tl_d_data_cdc = tl_d_data;
            assign tl_d_corrupt_cdc = tl_d_corrupt;
        end
    endgenerate

    // Instantiate TileLink-to-CXL bridge
    tilelink_cxl_bridge u_tilelink_cxl_bridge (
        .clk            (cxl_clk),
        .rstn           (cxl_rst_n),

        // TileLink interface
        .tl_a_valid     (tl_a_valid_cdc),
        .tl_a_ready     (tl_a_ready),
        .tl_a_opcode    (tl_a_opcode_cdc),
        .tl_a_param     (tl_a_param_cdc),
        .tl_a_size      (tl_a_size_cdc),
        .tl_a_source    (tl_a_source_cdc),
        .tl_a_address   (tl_a_address_cdc),
        .tl_a_mask      (tl_a_mask_cdc),
        .tl_a_data      (tl_a_data_cdc),
        .tl_a_corrupt   (tl_a_corrupt_cdc),

        .tl_d_valid     (tl_d_valid),
        .tl_d_ready     (tl_d_ready_cdc),
        .tl_d_opcode    (tl_d_opcode),
        .tl_d_param     (tl_d_param),
        .tl_d_size      (tl_d_size),
        .tl_d_source    (tl_d_source),
        .tl_d_sink      (tl_d_sink),
        .tl_d_data      (tl_d_data),
        .tl_d_corrupt   (tl_d_corrupt),
        .tl_d_denied    (),  // Output not used

        .tl_b_valid     (tl_b_valid),
        .tl_b_ready     (tl_b_ready),
        .tl_b_opcode    (tl_b_opcode),
        .tl_b_param     (tl_b_param),
        .tl_b_size      (tl_b_size),
        .tl_b_source    (tl_b_source),
        .tl_b_address   (tl_b_address),
        .tl_b_mask      (),  // Output not used
        .tl_b_data      (),  // Output not used

        .tl_c_valid     (tl_c_valid),
        .tl_c_ready     (tl_c_ready),
        .tl_c_opcode    (tl_c_opcode),
        .tl_c_param     (tl_c_param),
        .tl_c_size      (tl_c_size),
        .tl_c_source    (tl_c_source),
        .tl_c_address   (tl_c_address),
        .tl_c_data      (tl_c_data),
        .tl_c_corrupt   (1'b0),

        .tl_e_valid     (tl_e_valid),
        .tl_e_ready     (tl_e_ready),
        .tl_e_sink      (tl_e_sink),

        // AXI4 interface to CXL (note: tilelink_cxl_bridge uses axi_ prefix internally)
        .axi_awvalid    (m_axi_awvalid),
        .axi_awready    (m_axi_awready),
        .axi_awid       (m_axi_awid),
        .axi_awaddr     (m_axi_awaddr),
        .axi_awlen      (m_axi_awlen),
        .axi_awsize     (m_axi_awsize),
        .axi_awburst    (m_axi_awburst),
        .axi_awuser     (m_axi_awuser),

        .axi_wvalid     (m_axi_wvalid),
        .axi_wready     (m_axi_wready),
        .axi_wdata      (m_axi_wdata),
        .axi_wstrb      (m_axi_wstrb),
        .axi_wlast      (m_axi_wlast),

        .axi_bvalid     (m_axi_bvalid),
        .axi_bready     (m_axi_bready),
        .axi_bid        (m_axi_bid),
        .axi_bresp      (m_axi_bresp),

        .axi_arvalid    (m_axi_arvalid),
        .axi_arready    (m_axi_arready),
        .axi_arid       (m_axi_arid),
        .axi_araddr     (m_axi_araddr),
        .axi_arlen      (m_axi_arlen),
        .axi_arsize     (m_axi_arsize),
        .axi_arburst    (m_axi_arburst),
        .axi_aruser     (m_axi_aruser),

        .axi_rvalid     (m_axi_rvalid),
        .axi_rready     (m_axi_rready),
        .axi_rid        (m_axi_rid),
        .axi_rdata      (m_axi_rdata),
        .axi_rresp      (m_axi_rresp),
        .axi_rlast      (m_axi_rlast)
    );

    // CSR interface handling (simple stub for now)
    assign csr_req_ready = 1'b1;
    assign csr_rsp_valid = csr_req_valid;
    assign csr_rsp_rdata = 32'h0;
    assign csr_rsp_error = 1'b0;

    // Performance counters
    always_ff @(posedge sys_clk) begin
        if (!sys_rst_n) begin
            transaction_count <= 32'h0;
            error_count <= 32'h0;
        end else begin
            // Count completed transactions
            if (tl_d_valid && tl_d_ready) begin
                transaction_count <= transaction_count + 1;
            end

            // Count errors
            if (tl_d_valid && tl_d_ready && tl_d_corrupt) begin
                error_count <= error_count + 1;
            end
        end
    end

endmodule