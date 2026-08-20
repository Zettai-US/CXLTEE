// p2p_dma_engine.sv - CXL.cache Push DMA with Re-Encryption
//
// Two data paths (hardware mux, software-controlled):
//   FAST PATH:     Host CXL.mem → str_* input → re-encrypt → GPU BAR
//                  (bypasses DDR4, enabled by firmware via MMIO stream_enable)
//   BUFFERED PATH: DDR4 → aximm1 read → re-encrypt → GPU BAR
//                  (firmware-triggered bulk transfer)
//
// The hardware mux steers ip2hdm_aximm0 writes at wire speed.
// Firmware sets stream_enable=1 to activate fast path, 0 for DDR4 buffering.
//
// MMIO registers at 0x4_7FFD_0000 (accessible by RocketChip firmware):
//   0x00: DMA_SRC_ADDR[63:0]      DDR4 source (K1 ciphertext)
//   0x08: DMA_DST_ADDR[63:0]      GPU BAR destination (buffered DMA)
//   0x10: DMA_LENGTH[31:0]        Transfer length in bytes
//   0x14: DMA_CTRL[31:0]          [0]=start, [1]=abort, [2]=stream_enable
//   0x18: DMA_STATUS[31:0]        [0]=busy, [1]=done, [2]=error, [3]=str_ready
//   0x1C: DMA_IV_BASE[31:0]       Starting IV counter
//   0x20: DMA_STREAM_DST[63:0]    GPU BAR destination (fast path)

module p2p_dma_engine (
    input  logic        clk,
    input  logic        rst_n,

    // =========================================================================
    // MMIO Slave interface
    // =========================================================================
    input  logic        mmio_wr_en,
    input  logic [5:0]  mmio_addr,
    input  logic [63:0] mmio_wr_data,
    input  logic        mmio_rd_en,
    output logic [63:0] mmio_rd_data,
    output logic        mmio_rd_valid,

    // =========================================================================
    // AXI4 Master - Read channel (DDR4 via aximm1, target_hdm=1)
    // =========================================================================
    output logic        axi_arvalid,
    input  logic        axi_arready,
    output logic [11:0] axi_arid,
    output logic [63:0] axi_araddr,
    output logic [9:0]  axi_arlen,
    output logic [2:0]  axi_arsize,
    output logic [1:0]  axi_arburst,
    output logic [5:0]  axi_aruser,
    output logic [3:0]  axi_arcache,
    output logic [1:0]  axi_arlock,
    output logic [3:0]  axi_arregion,
    output logic [2:0]  axi_arprot,
    output logic [3:0]  axi_arqos,

    input  logic        axi_rvalid,
    output logic        axi_rready,
    input  logic [11:0] axi_rid,
    input  logic [511:0] axi_rdata,
    input  logic [1:0]  axi_rresp,
    input  logic        axi_rlast,

    // =========================================================================
    // AXI4 Master - Write channel (GPU BAR via aximm1, target_hdm=0)
    // =========================================================================
    output logic        axi_awvalid,
    input  logic        axi_awready,
    output logic [11:0] axi_awid,
    output logic [63:0] axi_awaddr,
    output logic [9:0]  axi_awlen,
    output logic [2:0]  axi_awsize,
    output logic [1:0]  axi_awburst,
    output logic [6:0]  axi_awuser,
    output logic [3:0]  axi_awcache,
    output logic [1:0]  axi_awlock,
    output logic [3:0]  axi_awregion,
    output logic [5:0]  axi_awatop,
    output logic [2:0]  axi_awprot,
    output logic [3:0]  axi_awqos,

    output logic        axi_wvalid,
    input  logic        axi_wready,
    output logic [511:0] axi_wdata,
    output logic [63:0] axi_wstrb,
    output logic        axi_wlast,
    output logic        axi_wuser,

    input  logic        axi_bvalid,
    output logic        axi_bready,
    input  logic [11:0] axi_bid,
    input  logic [1:0]  axi_bresp,

    // =========================================================================
    // Streaming input (fast path: hardware mux, software-enabled)
    // =========================================================================
    input  logic [511:0] str_data,
    input  logic         str_valid,
    output logic         str_ready,

    // =========================================================================
    // Crypto keys from rv64_cxl_top HKDF
    // =========================================================================
    input  logic [255:0] k1_key,
    input  logic [255:0] k2_key,
    input  logic [95:0]  k1_iv_base,
    input  logic [95:0]  k2_iv_base,
    input  logic         keys_valid
);

    // =========================================================================
    // MMIO Registers
    // =========================================================================
    logic [63:0] reg_src_addr;
    logic [63:0] reg_dst_addr;
    logic [31:0] reg_length;
    logic [31:0] reg_ctrl;
    logic [31:0] reg_status;
    logic [31:0] reg_iv_base;
    logic [63:0] reg_stream_dst;
    logic [63:0] reg_tag_base;       // K_app tag table base in DDR4

    // Status bits
    logic        dma_busy;
    logic        dma_done;
    logic        dma_error;
    logic [15:0] blocks_completed;

    // Software-controlled stream enable
    wire stream_enable = reg_ctrl[2];

    // Stream ready: enabled by firmware, keys valid, pipe idle, write idle
    logic str_ready_int;
    assign reg_status = {blocks_completed, 12'h0, str_ready_int, dma_error, dma_done, dma_busy};

    // MMIO write
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            reg_src_addr   <= '0;
            reg_dst_addr   <= '0;
            reg_length     <= '0;
            reg_ctrl       <= '0;
            reg_iv_base    <= '0;
            reg_stream_dst <= '0;
            reg_tag_base   <= '0;
        end else begin
            if (reg_ctrl[0] && dma_busy)
                reg_ctrl[0] <= 1'b0;

            if (mmio_wr_en) begin
                case (mmio_addr[5:3])
                    3'd0: reg_src_addr   <= mmio_wr_data;
                    3'd1: reg_dst_addr   <= mmio_wr_data;
                    3'd2: reg_length     <= mmio_wr_data[31:0];
                    3'd3: if (!mmio_addr[2]) reg_ctrl <= mmio_wr_data[31:0];
                    3'd4: if (mmio_addr[2])  reg_iv_base <= mmio_wr_data[31:0];
                    3'd5: reg_stream_dst <= mmio_wr_data;       // 0x28
                    3'd6: reg_tag_base   <= mmio_wr_data;       // 0x30
                    default: ;
                endcase
            end
        end
    end

    // MMIO read
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            mmio_rd_data  <= '0;
            mmio_rd_valid <= 1'b0;
        end else begin
            mmio_rd_valid <= mmio_rd_en;
            if (mmio_rd_en) begin
                case (mmio_addr[5:3])
                    3'd0: mmio_rd_data <= reg_src_addr;
                    3'd1: mmio_rd_data <= reg_dst_addr;
                    3'd2: mmio_rd_data <= {32'h0, reg_length};
                    3'd3: mmio_rd_data <= mmio_addr[2] ? {32'h0, reg_status} : {32'h0, reg_ctrl};
                    3'd4: mmio_rd_data <= mmio_addr[2] ? {32'h0, reg_iv_base} : 64'h0;
                    3'd5: mmio_rd_data <= reg_stream_dst;
                    3'd6: mmio_rd_data <= reg_tag_base;
                    default: mmio_rd_data <= 64'h0;
                endcase
            end
        end
    end

    // =========================================================================
    // Read-side FIFO (4-deep, 512-bit)
    // =========================================================================
    localparam FIFO_DEPTH = 4;
    logic [511:0] fifo_mem [0:FIFO_DEPTH-1];
    logic [1:0]   fifo_wr_ptr, fifo_rd_ptr;
    logic [2:0]   fifo_count;

    wire fifo_full  = (fifo_count == FIFO_DEPTH[2:0]);
    wire fifo_empty = (fifo_count == 0);

    logic fifo_push, fifo_pop;
    logic [511:0] fifo_din, fifo_dout;

    assign fifo_dout = fifo_mem[fifo_rd_ptr];

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            fifo_wr_ptr <= '0;
            fifo_rd_ptr <= '0;
            fifo_count  <= '0;
        end else begin
            if (fifo_push && !fifo_full) begin
                fifo_mem[fifo_wr_ptr] <= fifo_din;
                fifo_wr_ptr <= fifo_wr_ptr + 1;
            end
            if (fifo_pop && !fifo_empty)
                fifo_rd_ptr <= fifo_rd_ptr + 1;
            case ({fifo_push && !fifo_full, fifo_pop && !fifo_empty})
                2'b10:   fifo_count <= fifo_count + 1;
                2'b01:   fifo_count <= fifo_count - 1;
                default: ;
            endcase
        end
    end

    // =========================================================================
    // Tag FIFO (4-deep, 128-bit) — K_app GCM tags for verification
    // =========================================================================
    localparam TAG_FIFO_DEPTH = 4;
    logic [127:0] tag_fifo_mem [0:TAG_FIFO_DEPTH-1];
    logic [1:0]   tag_fifo_wr_ptr, tag_fifo_rd_ptr;
    logic [2:0]   tag_fifo_count;

    wire tag_fifo_full  = (tag_fifo_count == TAG_FIFO_DEPTH[2:0]);
    wire tag_fifo_empty = (tag_fifo_count == 0);

    logic tag_fifo_push, tag_fifo_pop;
    logic [127:0] tag_fifo_din, tag_fifo_dout;

    assign tag_fifo_dout = tag_fifo_mem[tag_fifo_rd_ptr];

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            tag_fifo_wr_ptr <= '0;
            tag_fifo_rd_ptr <= '0;
            tag_fifo_count  <= '0;
        end else begin
            if (tag_fifo_push && !tag_fifo_full) begin
                tag_fifo_mem[tag_fifo_wr_ptr] <= tag_fifo_din;
                tag_fifo_wr_ptr <= tag_fifo_wr_ptr + 1;
            end
            if (tag_fifo_pop && !tag_fifo_empty)
                tag_fifo_rd_ptr <= tag_fifo_rd_ptr + 1;
            case ({tag_fifo_push && !tag_fifo_full, tag_fifo_pop && !tag_fifo_empty})
                2'b10:   tag_fifo_count <= tag_fifo_count + 1;
                2'b01:   tag_fifo_count <= tag_fifo_count - 1;
                default: ;
            endcase
        end
    end

    // =========================================================================
    // Write-side FIFO (4-deep, 512-bit)
    // =========================================================================
    localparam WR_FIFO_DEPTH = 4;
    logic [511:0] wr_fifo_mem [0:WR_FIFO_DEPTH-1];
    logic [1:0]   wr_fifo_wr_ptr, wr_fifo_rd_ptr;
    logic [2:0]   wr_fifo_count;

    wire wr_fifo_full  = (wr_fifo_count == WR_FIFO_DEPTH[2:0]);
    wire wr_fifo_empty = (wr_fifo_count == 0);

    logic wr_fifo_push, wr_fifo_pop;
    logic [511:0] wr_fifo_din, wr_fifo_dout;

    assign wr_fifo_dout = wr_fifo_mem[wr_fifo_rd_ptr];

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_fifo_wr_ptr <= '0;
            wr_fifo_rd_ptr <= '0;
            wr_fifo_count  <= '0;
        end else begin
            if (wr_fifo_push && !wr_fifo_full) begin
                wr_fifo_mem[wr_fifo_wr_ptr] <= wr_fifo_din;
                wr_fifo_wr_ptr <= wr_fifo_wr_ptr + 1;
            end
            if (wr_fifo_pop && !wr_fifo_empty)
                wr_fifo_rd_ptr <= wr_fifo_rd_ptr + 1;
            case ({wr_fifo_push && !wr_fifo_full, wr_fifo_pop && !wr_fifo_empty})
                2'b10:   wr_fifo_count <= wr_fifo_count + 1;
                2'b01:   wr_fifo_count <= wr_fifo_count - 1;
                default: ;
            endcase
        end
    end

    // =========================================================================
    // Re-encryption pipeline instance
    // =========================================================================
    logic [511:0] pipe_data_in;
    logic         pipe_data_in_valid;
    logic         pipe_data_in_ready;
    logic [511:0] pipe_data_out;
    logic         pipe_data_out_valid;
    logic         pipe_busy;
    logic         pipe_error;
    logic [31:0]  pipe_block_counter;

    // Tag verification signals
    logic [127:0] pipe_tag_in;        // K_app tag from inline storage
    logic         pipe_tag_in_valid;  // Tag available for this block
    logic [127:0] pipe_tag_out_k2;    // K_gpu tag output (for GPU verification)
    logic         pipe_tag_out_valid;

    p2p_reencrypt_pipe u_reencrypt (
        .clk(clk), .rst_n(rst_n),
        .data_in(pipe_data_in), .data_in_valid(pipe_data_in_valid),
        .data_in_ready(pipe_data_in_ready),
        .data_out(pipe_data_out), .data_out_valid(pipe_data_out_valid),
        .k1_key(k1_key), .k2_key(k2_key),
        .k1_iv_base(k1_iv_base), .k2_iv_base(k2_iv_base),
        .keys_valid(keys_valid),
        .block_counter(pipe_block_counter),
        .tag_in_k1(pipe_tag_in), .tag_in_valid(pipe_tag_in_valid),
        .tag_out_k2(pipe_tag_out_k2), .tag_out_valid(pipe_tag_out_valid),
        .pipe_busy(pipe_busy), .pipe_error(pipe_error)
    );

    // =========================================================================
    // Pipelined DMA Engine
    // Three concurrent activities: READ | CRYPTO | WRITE
    // Plus streaming fast path (software-enabled, hardware-muxed)
    // =========================================================================

    typedef enum logic [2:0] {
        DMA_IDLE,
        DMA_ACTIVE,
        DMA_STREAM,         // Fast path: single block from str_* input
        DMA_STREAM_WRITE,   // Fast path: wait for crypto + write
        DMA_DONE,
        DMA_ERROR
    } dma_state_t;
    dma_state_t dma_state;

    logic [63:0] cur_src_addr, cur_dst_addr;
    logic [31:0] remaining_bytes, cur_iv_counter;

    // Read sub-FSM
    logic read_pending, ar_accepted;

    // Write sub-FSM
    logic write_pending, aw_accepted, w_accepted;

    // Static AXI defaults
    assign axi_arid    = 12'h1;
    assign axi_arlen   = 10'h0;
    assign axi_arsize  = 3'b110;
    assign axi_arburst = 2'b01;
    assign axi_arcache = 4'b0011;
    assign axi_arlock  = 2'b00;
    assign axi_arregion = 4'h0;
    assign axi_arprot  = 3'b000;
    assign axi_arqos   = 4'h0;
    assign axi_aruser  = 6'b00_0010;     // target_hdm=1 (DDR4)

    assign axi_awid    = 12'h2;
    assign axi_awlen   = 10'h0;
    assign axi_awsize  = 3'b110;
    assign axi_awburst = 2'b01;
    assign axi_awcache = 4'b0011;
    assign axi_awlock  = 2'b00;
    assign axi_awregion = 4'h0;
    assign axi_awatop  = 6'h0;
    assign axi_awprot  = 3'b000;
    assign axi_awqos   = 4'h0;
    assign axi_awuser  = 7'b000_0000;    // target_hdm=0 (GPU BAR)

    assign axi_wstrb   = 64'hFFFF_FFFF_FFFF_FFFF;
    assign axi_wlast   = 1'b1;
    assign axi_wuser   = 1'b0;

    // Pipe input: stream data (fast path) or FIFO data (buffered path)
    logic stream_active;
    assign pipe_data_in       = stream_active ? str_data : fifo_dout;
    assign pipe_block_counter = cur_iv_counter;

    // Tag verification: buffered path has tags from tag FIFO, stream path skips
    assign pipe_tag_in       = tag_fifo_dout;
    assign pipe_tag_in_valid = !tag_fifo_empty && !stream_active;

    // Read phase tracking: data read (0) then tag read (1) per block
    logic tag_read_phase;
    logic tag_read_pending;

    // Stream ready: software-enabled AND hardware-ready
    assign str_ready_int = stream_enable && keys_valid && (dma_state == DMA_IDLE)
                           && !pipe_busy && wr_fifo_empty && !write_pending
                           && (reg_stream_dst != 64'h0);
    assign str_ready = str_ready_int;

    // Completion condition (buffered path) — include tag FIFO drain
    wire dma_all_done = (remaining_bytes == 0) && fifo_empty && tag_fifo_empty
                        && !pipe_busy && wr_fifo_empty
                        && !write_pending && !read_pending && !tag_read_pending;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            dma_state        <= DMA_IDLE;
            dma_busy         <= 1'b0;
            dma_done         <= 1'b0;
            dma_error        <= 1'b0;
            blocks_completed <= '0;
            read_pending     <= 1'b0;
            ar_accepted      <= 1'b0;
            write_pending    <= 1'b0;
            aw_accepted      <= 1'b0;
            w_accepted       <= 1'b0;
            stream_active    <= 1'b0;
            tag_read_phase   <= 1'b0;
            tag_read_pending <= 1'b0;
            wr_fifo_push     <= 1'b0;
            wr_fifo_pop      <= 1'b0;
            axi_arvalid      <= 1'b0;
            axi_rready       <= 1'b0;
            axi_awvalid      <= 1'b0;
            axi_wvalid       <= 1'b0;
            axi_bready       <= 1'b0;
            pipe_data_in_valid <= 1'b0;
            fifo_push        <= 1'b0;
            fifo_pop         <= 1'b0;
            tag_fifo_push    <= 1'b0;
            tag_fifo_pop     <= 1'b0;
        end else begin
            fifo_push          <= 1'b0;
            fifo_pop           <= 1'b0;
            tag_fifo_push      <= 1'b0;
            tag_fifo_pop       <= 1'b0;
            pipe_data_in_valid <= 1'b0;
            wr_fifo_push       <= 1'b0;
            wr_fifo_pop        <= 1'b0;

            case (dma_state)
                // =====================================================
                DMA_IDLE: begin
                    dma_busy      <= 1'b0;
                    stream_active <= 1'b0;

                    // Priority 1: Firmware-triggered buffered DMA
                    if (reg_ctrl[0] && keys_valid && !dma_busy) begin
                        cur_src_addr     <= reg_src_addr;
                        cur_dst_addr     <= reg_dst_addr;
                        remaining_bytes  <= reg_length;
                        cur_iv_counter   <= reg_iv_base;
                        blocks_completed <= '0;
                        dma_busy         <= 1'b1;
                        dma_done         <= 1'b0;
                        dma_error        <= 1'b0;
                        read_pending     <= 1'b0;
                        tag_read_pending <= 1'b0;
                        tag_read_phase   <= 1'b0;
                        write_pending    <= 1'b0;
                        stream_active    <= 1'b0;
                        dma_state        <= DMA_ACTIVE;
                    end
                    // Priority 2: Fast path (software-enabled mux)
                    else if (str_valid && str_ready_int) begin
                        stream_active      <= 1'b1;
                        cur_dst_addr       <= reg_stream_dst;
                        pipe_data_in_valid <= 1'b1;
                        cur_iv_counter     <= cur_iv_counter + 1;
                        dma_busy           <= 1'b1;
                        dma_state          <= DMA_STREAM;
                    end
                end

                // =====================================================
                // FAST PATH: crypto then write single block
                // =====================================================
                DMA_STREAM: begin
                    if (pipe_error) begin
                        dma_error <= 1'b1;
                        dma_state <= DMA_ERROR;
                    end else if (pipe_data_out_valid) begin
                        wr_fifo_din  <= pipe_data_out;
                        wr_fifo_push <= 1'b1;
                        dma_state    <= DMA_STREAM_WRITE;
                    end
                end

                DMA_STREAM_WRITE: begin
                    // Issue write from write FIFO
                    if (!wr_fifo_empty && !write_pending) begin
                        axi_awvalid   <= 1'b1;
                        axi_awaddr    <= cur_dst_addr;
                        axi_wvalid    <= 1'b1;
                        axi_wdata     <= wr_fifo_dout;
                        wr_fifo_pop   <= 1'b1;
                        write_pending <= 1'b1;
                        aw_accepted   <= 1'b0;
                        w_accepted    <= 1'b0;
                    end

                    if (write_pending && axi_awvalid && axi_awready) begin
                        axi_awvalid <= 1'b0;
                        aw_accepted <= 1'b1;
                    end
                    if (write_pending && axi_wvalid && axi_wready) begin
                        axi_wvalid <= 1'b0;
                        w_accepted <= 1'b1;
                    end
                    if (write_pending && (aw_accepted || !axi_awvalid)
                                      && (w_accepted  || !axi_wvalid))
                        axi_bready <= 1'b1;

                    if (write_pending && axi_bvalid && axi_bready) begin
                        axi_bready       <= 1'b0;
                        write_pending    <= 1'b0;
                        blocks_completed <= blocks_completed + 1;
                        stream_active    <= 1'b0;
                        dma_busy         <= 1'b0;
                        if (axi_bresp != 2'b00) begin
                            dma_error <= 1'b1;
                            dma_state <= DMA_ERROR;
                        end else begin
                            dma_state <= DMA_IDLE;
                        end
                    end
                end

                // =====================================================
                // BUFFERED PATH: concurrent read/crypto/write from DDR4
                // =====================================================
                DMA_ACTIVE: begin
                    // ----- READ SCHEDULER (two-phase: data then tag) -----
                    // Phase 0: read 512-bit data block from cur_src_addr
                    // Phase 1: read 512-bit tag word from tag table (lower 128 bits = tag)
                    // Tag table addr = reg_tag_base + (block_index * 16)
                    // where block_index = (cur_src_addr - reg_src_addr) / 64
                    if (!read_pending && !tag_read_pending && remaining_bytes > 0
                        && !fifo_full && !tag_fifo_full) begin
                        // Phase 0: data read
                        axi_arvalid  <= 1'b1;
                        axi_araddr   <= cur_src_addr;
                        read_pending <= 1'b1;
                        ar_accepted  <= 1'b0;
                        tag_read_phase <= 1'b0;
                    end

                    if (read_pending && axi_arvalid && axi_arready) begin
                        axi_arvalid <= 1'b0;
                        axi_rready  <= 1'b1;
                        ar_accepted <= 1'b1;
                    end

                    if (ar_accepted && axi_rvalid && axi_rready) begin
                        axi_rready <= 1'b0;
                        if (axi_rresp != 2'b00) begin
                            dma_error <= 1'b1;
                            read_pending <= 1'b0;
                            dma_state <= DMA_ERROR;
                        end else if (!tag_read_phase) begin
                            // Phase 0 complete: got data, push to data FIFO
                            fifo_din     <= axi_rdata;
                            fifo_push    <= 1'b1;
                            read_pending <= 1'b0;
                            // Start phase 1: tag read
                            if (reg_tag_base != 64'h0) begin
                                tag_read_pending <= 1'b1;
                                tag_read_phase   <= 1'b1;
                                axi_arvalid      <= 1'b1;
                                axi_araddr       <= reg_tag_base + {cur_iv_counter, 4'h0};
                                ar_accepted      <= 1'b0;
                            end else begin
                                // No tag table configured: push empty tag
                                tag_fifo_din  <= 128'h0;
                                tag_fifo_push <= 1'b1;
                                cur_src_addr    <= cur_src_addr + 64;
                                remaining_bytes <= remaining_bytes - 32'd64;
                            end
                        end else begin
                            // Phase 1 complete: got tag word, extract lower 128 bits
                            tag_fifo_din     <= axi_rdata[127:0];
                            tag_fifo_push    <= 1'b1;
                            tag_read_pending <= 1'b0;
                            tag_read_phase   <= 1'b0;
                            cur_src_addr    <= cur_src_addr + 64;
                            remaining_bytes <= remaining_bytes - 32'd64;
                        end
                    end

                    // Handle tag read AR handshake (reuses read_pending path)
                    if (tag_read_pending && axi_arvalid && axi_arready) begin
                        axi_arvalid <= 1'b0;
                        axi_rready  <= 1'b1;
                        ar_accepted <= 1'b1;
                    end

                    // ----- CRYPTO SCHEDULER -----
                    // Feed pipe only when both data and tag are available
                    if (!fifo_empty && !tag_fifo_empty && pipe_data_in_ready
                        && !wr_fifo_full && !pipe_busy) begin
                        pipe_data_in_valid <= 1'b1;
                        fifo_pop           <= 1'b1;
                        tag_fifo_pop       <= 1'b1;
                        cur_iv_counter     <= cur_iv_counter + 1;
                    end

                    if (pipe_data_out_valid) begin
                        wr_fifo_din  <= pipe_data_out;
                        wr_fifo_push <= 1'b1;
                    end

                    if (pipe_error) begin
                        dma_error <= 1'b1;
                        dma_state <= DMA_ERROR;
                    end

                    // ----- WRITE SCHEDULER -----
                    if (!wr_fifo_empty && !write_pending) begin
                        axi_awvalid   <= 1'b1;
                        axi_awaddr    <= cur_dst_addr;
                        axi_wvalid    <= 1'b1;
                        axi_wdata     <= wr_fifo_dout;
                        wr_fifo_pop   <= 1'b1;
                        write_pending <= 1'b1;
                        aw_accepted   <= 1'b0;
                        w_accepted    <= 1'b0;
                    end

                    if (write_pending && axi_awvalid && axi_awready) begin
                        axi_awvalid <= 1'b0;
                        aw_accepted <= 1'b1;
                    end
                    if (write_pending && axi_wvalid && axi_wready) begin
                        axi_wvalid <= 1'b0;
                        w_accepted <= 1'b1;
                    end
                    if (write_pending && (aw_accepted || !axi_awvalid)
                                      && (w_accepted  || !axi_wvalid))
                        axi_bready <= 1'b1;

                    if (write_pending && axi_bvalid && axi_bready) begin
                        axi_bready       <= 1'b0;
                        write_pending    <= 1'b0;
                        cur_dst_addr     <= cur_dst_addr + 64;
                        blocks_completed <= blocks_completed + 1;
                        if (axi_bresp != 2'b00) begin
                            dma_error <= 1'b1;
                            dma_state <= DMA_ERROR;
                        end
                    end

                    if (dma_all_done)
                        dma_state <= DMA_DONE;
                end

                // =====================================================
                DMA_DONE: begin
                    dma_done  <= 1'b1;
                    dma_busy  <= 1'b0;
                    dma_state <= DMA_IDLE;
                end

                DMA_ERROR: begin
                    dma_error <= 1'b1;
                    dma_busy  <= 1'b0;
                    dma_state <= DMA_IDLE;
                end

                default: dma_state <= DMA_IDLE;
            endcase

            // Abort
            if (reg_ctrl[1] && dma_busy) begin
                axi_arvalid      <= 1'b0;
                axi_rready       <= 1'b0;
                axi_awvalid      <= 1'b0;
                axi_wvalid       <= 1'b0;
                axi_bready       <= 1'b0;
                read_pending     <= 1'b0;
                tag_read_pending <= 1'b0;
                tag_read_phase   <= 1'b0;
                write_pending    <= 1'b0;
                stream_active    <= 1'b0;
                dma_error        <= 1'b1;
                dma_busy         <= 1'b0;
                dma_state        <= DMA_IDLE;
            end
        end
    end

endmodule
