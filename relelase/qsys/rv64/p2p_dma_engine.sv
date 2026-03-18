// p2p_dma_engine.sv - CXL.cache Push DMA with Re-Encryption
//
// Reads K1-encrypted data from LPDDR5 via aximm1 read (target_hdm=1),
// re-encrypts K1→K2 through pipelined AES-GCM,
// writes K2-encrypted data to GPU BAR via aximm1 write (target_hdm=0).
//
// MMIO registers at 0x4_7FFD_0000 (accessible by RocketChip firmware):
//   0x00: DMA_SRC_ADDR[63:0]   - LPDDR5 source (K1 ciphertext)
//   0x08: DMA_DST_ADDR[63:0]   - GPU BAR physical address
//   0x10: DMA_LENGTH[31:0]     - Transfer length in bytes
//   0x14: DMA_CTRL[31:0]       - [0]=start, [1]=abort
//   0x18: DMA_STATUS[31:0]     - [0]=busy, [1]=done, [2]=error, [31:16]=blocks_done
//   0x1C: DMA_IV_BASE[31:0]    - Starting IV counter

module p2p_dma_engine (
    input  logic        clk,
    input  logic        rst_n,

    // =========================================================================
    // MMIO Slave interface (from RocketChip address decoder)
    // Simple register read/write — no AXI needed, directly decoded
    // =========================================================================
    input  logic        mmio_wr_en,
    input  logic [5:0]  mmio_addr,       // Register offset
    input  logic [63:0] mmio_wr_data,
    input  logic        mmio_rd_en,
    output logic [63:0] mmio_rd_data,
    output logic        mmio_rd_valid,

    // =========================================================================
    // AXI4 Master - Read channel (LPDDR5 via aximm1, target_hdm=1)
    // =========================================================================
    output logic        axi_arvalid,
    input  logic        axi_arready,
    output logic [11:0] axi_arid,
    output logic [63:0] axi_araddr,
    output logic [9:0]  axi_arlen,
    output logic [2:0]  axi_arsize,
    output logic [1:0]  axi_arburst,
    output logic [5:0]  axi_aruser,      // [0] = target_hdm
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
    output logic [6:0]  axi_awuser,      // [0] = target_hdm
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

    // Status bits
    logic        dma_busy;
    logic        dma_done;
    logic        dma_error;
    logic [15:0] blocks_completed;

    assign reg_status = {blocks_completed, 13'h0, dma_error, dma_done, dma_busy};

    // MMIO write
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            reg_src_addr <= '0;
            reg_dst_addr <= '0;
            reg_length   <= '0;
            reg_ctrl     <= '0;
            reg_iv_base  <= '0;
        end else begin
            // Auto-clear start bit after one cycle
            if (reg_ctrl[0] && dma_busy)
                reg_ctrl[0] <= 1'b0;

            if (mmio_wr_en) begin
                case (mmio_addr[5:3])
                    3'd0: reg_src_addr <= mmio_wr_data;            // 0x00
                    3'd1: reg_dst_addr <= mmio_wr_data;            // 0x08
                    3'd2: reg_length   <= mmio_wr_data[31:0];      // 0x10
                    3'd3: begin                                     // 0x14 (DMA_CTRL) + 0x18 (DMA_STATUS)
                        if (!mmio_addr[2])
                            reg_ctrl <= mmio_wr_data[31:0];
                        // STATUS is read-only at 0x18
                    end
                    3'd4: begin                                     // 0x1C
                        if (mmio_addr[2])
                            reg_iv_base <= mmio_wr_data[31:0];
                    end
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
                    default: mmio_rd_data <= 64'h0;
                endcase
            end
        end
    end

    // =========================================================================
    // Read-side FIFO (4-deep, 512-bit) — decouples AXI reads from crypto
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
            if (fifo_pop && !fifo_empty) begin
                fifo_rd_ptr <= fifo_rd_ptr + 1;
            end
            // Update count
            case ({fifo_push && !fifo_full, fifo_pop && !fifo_empty})
                2'b10:   fifo_count <= fifo_count + 1;
                2'b01:   fifo_count <= fifo_count - 1;
                default: ;  // 2'b11 or 2'b00: no change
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

    p2p_reencrypt_pipe u_reencrypt (
        .clk            (clk),
        .rst_n          (rst_n),
        .data_in        (pipe_data_in),
        .data_in_valid  (pipe_data_in_valid),
        .data_in_ready  (pipe_data_in_ready),
        .data_out       (pipe_data_out),
        .data_out_valid (pipe_data_out_valid),
        .k1_key         (k1_key),
        .k2_key         (k2_key),
        .k1_iv_base     (k1_iv_base),
        .k2_iv_base     (k2_iv_base),
        .keys_valid     (keys_valid),
        .block_counter  (pipe_block_counter),
        .pipe_busy      (pipe_busy),
        .pipe_error     (pipe_error)
    );

    // =========================================================================
    // DMA FSM
    // =========================================================================
    typedef enum logic [3:0] {
        DMA_IDLE,
        DMA_READ_ISSUE,
        DMA_READ_WAIT,
        DMA_FEED_PIPE,
        DMA_PIPE_WAIT,
        DMA_WRITE_ISSUE,
        DMA_WRITE_DATA,
        DMA_WRITE_RESP,
        DMA_DONE,
        DMA_ERROR
    } dma_state_t;
    dma_state_t dma_state;

    // Transfer tracking
    logic [63:0] cur_src_addr;
    logic [63:0] cur_dst_addr;
    logic [31:0] remaining_bytes;
    logic [31:0] cur_iv_counter;

    // Outstanding read tracking (for pipelining)
    logic [31:0] reads_issued;
    logic [31:0] reads_completed;

    // Buffer for write data from crypto pipe
    logic [511:0] write_data_buf;

    // Static AXI defaults
    assign axi_arid    = 12'h1;          // DMA read ID
    assign axi_arlen   = 10'h0;          // Single beat
    assign axi_arsize  = 3'b110;         // 64 bytes
    assign axi_arburst = 2'b01;          // INCR
    assign axi_arcache = 4'b0011;        // Bufferable
    assign axi_arlock  = 2'b00;
    assign axi_arregion = 4'h0;
    assign axi_arprot  = 3'b000;
    assign axi_arqos   = 4'h0;
    assign axi_aruser  = 6'b00_0010;     // target_hdm=1 (device HDM / LPDDR5)

    assign axi_awid    = 12'h2;          // DMA write ID
    assign axi_awlen   = 10'h0;          // Single beat
    assign axi_awsize  = 3'b110;         // 64 bytes
    assign axi_awburst = 2'b01;          // INCR
    assign axi_awcache = 4'b0011;
    assign axi_awlock  = 2'b00;
    assign axi_awregion = 4'h0;
    assign axi_awatop  = 6'h0;
    assign axi_awprot  = 3'b000;
    assign axi_awqos   = 4'h0;
    assign axi_awuser  = 7'b000_0000;    // target_hdm=0 (host memory / GPU BAR)

    assign axi_wstrb   = 64'hFFFF_FFFF_FFFF_FFFF;  // All bytes valid
    assign axi_wlast   = 1'b1;           // Single beat
    assign axi_wuser   = 1'b0;

    // Pipe feed
    assign pipe_data_in       = fifo_dout;
    assign pipe_block_counter = cur_iv_counter;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            dma_state       <= DMA_IDLE;
            dma_busy        <= 1'b0;
            dma_done        <= 1'b0;
            dma_error       <= 1'b0;
            blocks_completed <= '0;
            axi_arvalid     <= 1'b0;
            axi_rready      <= 1'b0;
            axi_awvalid     <= 1'b0;
            axi_wvalid      <= 1'b0;
            axi_bready      <= 1'b0;
            pipe_data_in_valid <= 1'b0;
            fifo_push       <= 1'b0;
            fifo_pop        <= 1'b0;
        end else begin
            // Pulse defaults
            fifo_push          <= 1'b0;
            fifo_pop           <= 1'b0;
            pipe_data_in_valid <= 1'b0;

            case (dma_state)
                // ---------------------------------------------------------
                DMA_IDLE: begin
                    dma_busy <= 1'b0;
                    if (reg_ctrl[0] && keys_valid && !dma_busy) begin
                        // Latch descriptor
                        cur_src_addr     <= reg_src_addr;
                        cur_dst_addr     <= reg_dst_addr;
                        remaining_bytes  <= reg_length;
                        cur_iv_counter   <= reg_iv_base;
                        blocks_completed <= '0;
                        dma_busy         <= 1'b1;
                        dma_done         <= 1'b0;
                        dma_error        <= 1'b0;
                        reads_issued     <= '0;
                        reads_completed  <= '0;
                        dma_state        <= DMA_READ_ISSUE;
                    end
                end

                // ---------------------------------------------------------
                // TODO(human): DMA_READ_ISSUE pipelining strategy
                // Current: sequential (read → crypto → write → repeat)
                // The FIFO (4-deep) is wired but unused for overlapping.
                // Implement the scheduling logic here to decide whether to:
                //   (a) issue another read (if FIFO not full and bytes remain)
                //   (b) feed the crypto pipe (if FIFO has data and pipe is idle)
                //   (c) both — true pipelining with separate read/write FSMs
                // Consider: what happens if a write stalls while reads continue?
                // How do you handle IV counter ordering when blocks overlap?
                DMA_READ_ISSUE: begin
                    if (remaining_bytes == 0 && !pipe_busy && fifo_empty) begin
                        dma_state <= DMA_DONE;
                    end else if (remaining_bytes > 0 && !fifo_full) begin
                        // Issue AXI read for next 64B block
                        axi_arvalid <= 1'b1;
                        axi_araddr  <= cur_src_addr;
                        dma_state   <= DMA_READ_WAIT;
                    end else if (!fifo_empty && !pipe_busy) begin
                        // FIFO has data, feed to crypto pipe
                        dma_state <= DMA_FEED_PIPE;
                    end
                end

                // ---------------------------------------------------------
                DMA_READ_WAIT: begin
                    if (axi_arready) begin
                        axi_arvalid     <= 1'b0;
                        axi_rready      <= 1'b1;
                        cur_src_addr    <= cur_src_addr + 64;
                        remaining_bytes <= remaining_bytes - 32'd64;
                        reads_issued    <= reads_issued + 1;
                    end

                    // Capture read data into FIFO
                    if (axi_rvalid && axi_rready) begin
                        fifo_din        <= axi_rdata;
                        fifo_push       <= 1'b1;
                        axi_rready      <= 1'b0;
                        reads_completed <= reads_completed + 1;
                        // Check for AXI errors
                        if (axi_rresp != 2'b00) begin
                            dma_error <= 1'b1;
                            dma_state <= DMA_ERROR;
                        end else begin
                            dma_state <= DMA_FEED_PIPE;
                        end
                    end
                end

                // ---------------------------------------------------------
                DMA_FEED_PIPE: begin
                    if (!fifo_empty && pipe_data_in_ready) begin
                        pipe_data_in_valid <= 1'b1;
                        fifo_pop           <= 1'b1;
                        dma_state          <= DMA_PIPE_WAIT;
                    end else if (fifo_empty && remaining_bytes > 0) begin
                        // Need more data
                        dma_state <= DMA_READ_ISSUE;
                    end
                end

                // ---------------------------------------------------------
                DMA_PIPE_WAIT: begin
                    if (pipe_error) begin
                        dma_error <= 1'b1;
                        dma_state <= DMA_ERROR;
                    end else if (pipe_data_out_valid) begin
                        write_data_buf <= pipe_data_out;
                        cur_iv_counter <= cur_iv_counter + 1;
                        dma_state      <= DMA_WRITE_ISSUE;
                    end
                end

                // ---------------------------------------------------------
                DMA_WRITE_ISSUE: begin
                    axi_awvalid <= 1'b1;
                    axi_awaddr  <= cur_dst_addr;
                    axi_wvalid  <= 1'b1;
                    axi_wdata   <= write_data_buf;
                    dma_state   <= DMA_WRITE_DATA;
                end

                // ---------------------------------------------------------
                DMA_WRITE_DATA: begin
                    if (axi_awready && axi_wready) begin
                        axi_awvalid <= 1'b0;
                        axi_wvalid  <= 1'b0;
                        axi_bready  <= 1'b1;
                        dma_state   <= DMA_WRITE_RESP;
                    end else if (axi_awready) begin
                        axi_awvalid <= 1'b0;
                    end else if (axi_wready) begin
                        axi_wvalid <= 1'b0;
                    end
                end

                // ---------------------------------------------------------
                DMA_WRITE_RESP: begin
                    if (axi_bvalid) begin
                        axi_bready       <= 1'b0;
                        cur_dst_addr     <= cur_dst_addr + 64;
                        blocks_completed <= blocks_completed + 1;
                        if (axi_bresp != 2'b00) begin
                            dma_error <= 1'b1;
                            dma_state <= DMA_ERROR;
                        end else if (remaining_bytes == 0 && fifo_empty && !pipe_busy) begin
                            dma_state <= DMA_DONE;
                        end else begin
                            dma_state <= DMA_READ_ISSUE;
                        end
                    end
                end

                // ---------------------------------------------------------
                DMA_DONE: begin
                    dma_done  <= 1'b1;
                    dma_busy  <= 1'b0;
                    dma_state <= DMA_IDLE;
                end

                // ---------------------------------------------------------
                DMA_ERROR: begin
                    dma_error <= 1'b1;
                    dma_busy  <= 1'b0;
                    dma_state <= DMA_IDLE;
                end

                default: dma_state <= DMA_IDLE;
            endcase

            // Abort handling — immediate stop
            if (reg_ctrl[1] && dma_busy) begin
                axi_arvalid <= 1'b0;
                axi_awvalid <= 1'b0;
                axi_wvalid  <= 1'b0;
                dma_error   <= 1'b1;
                dma_busy    <= 1'b0;
                dma_state   <= DMA_IDLE;
            end
        end
    end

endmodule
