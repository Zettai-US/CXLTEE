// stream_router.sv — Elastic FIFO + DDR4 spillover between hdm_bb_interceptor
// (TD CXL.mem write path, post-re-encryption) and the GPU read path
// (cafu2ip_aximm0 OUT_BAR window, served as PCIe MRd CplDs).
//
// Topology:
//
//   hdm_bb_interceptor.m_*  ──► wi_*  (write-in slave)        ┐
//                                     │                       │
//                                  ┌──┴──┐                    │
//                                  │FIFO │ on-chip BRAM       │
//                                  │     │ FIFO_DEPTH × 512b  │
//                                  └──┬──┘                    ├─► rs_* (read-serve slave)
//                                     │ count >= FIFO_HI?     │   ──► GPU MRd CplD
//                                     │   spill to DDR4       │
//                                     │ count <  FIFO_LO?     │
//                                     │   drain from DDR4     │
//                                     ▼                       │
//                              sp_* (spill master)             ┘
//                              ───► EMIF AXI slave
//
// Strict in-order log model:
//   * write_log_ptr increments on each accepted write beat
//   * read_log_ptr  increments on each accepted read beat
//   * count_live = write_log_ptr - read_log_ptr  (entries in flight)
//   * FIFO holds entries [read_log_ptr, min(write_log_ptr, read_log_ptr+FIFO_DEPTH))
//   * DDR4 holds entries [read_log_ptr+FIFO_DEPTH, write_log_ptr) when applicable
//
// Address handling:
//   * The wi_awaddr field is IGNORED — writes are appended at write_log_ptr.
//   * The rs_araddr field MUST be 0 modulo 64 and equal to read_log_ptr * 64
//     (or, alternatively, configurable so the host-side software treats the
//     OUT_BAR as a circular streaming window). For v1 we assume the consumer
//     reads strictly in-order from offset 0.
//
// Backpressure:
//   * If FIFO is full AND DDR4 spill region is full, wi_awready/wi_wready
//     deassert. Upstream (CXL IP) holds credits.
//
// Underrun (read past write_log_ptr):
//   * Default policy: return CplD with all-zero data + RRESP=2'b10 (slverr)
//     so the consumer can detect over-read. error_status[0] sets sticky.

`timescale 1ns/1ps

module stream_router #(
    parameter int ADDR_W          = 52,
    parameter int DATA_W          = 512,
    parameter int ID_W            = 12,
    parameter int LEN_W           = 8,
    parameter int FIFO_DEPTH      = 256,    // beats; ~16 KB at 512b
    parameter int FIFO_HI         = FIFO_DEPTH - 8,   // start spill
    parameter int FIFO_LO         = 8,                // start drain (when FIFO almost empty)
    parameter int SPILL_BYTES_LOG2 = 22,    // 4 MB DDR4 spill region
    parameter logic [ADDR_W-1:0] SPILL_BASE_ADDR = 'h0_2000_0000  // DDR4 HPA where spill lives
) (
    input  logic clk,
    input  logic rst_n,

    // =====================================================================
    // Write-in slave (driven by hdm_bb_interceptor master)
    // =====================================================================
    input  logic                wi_awvalid,
    output logic                wi_awready,
    input  logic [ID_W-1:0]     wi_awid,
    input  logic [ADDR_W-1:0]   wi_awaddr,
    input  logic [LEN_W-1:0]    wi_awlen,
    input  logic [2:0]          wi_awsize,
    input  logic [1:0]          wi_awburst,
    input  logic [3:0]          wi_awcache,
    input  logic [2:0]          wi_awprot,
    input  logic [3:0]          wi_awqos,
    input  logic [3:0]          wi_awregion,
    input  logic                wi_awuser,
    input  logic [1:0]          wi_awlock,

    input  logic                wi_wvalid,
    output logic                wi_wready,
    input  logic [DATA_W-1:0]   wi_wdata,
    input  logic [DATA_W/8-1:0] wi_wstrb,
    input  logic                wi_wlast,
    input  logic                wi_wuser,

    output logic                wi_bvalid,
    input  logic                wi_bready,
    output logic [ID_W-1:0]     wi_bid,
    output logic [1:0]          wi_bresp,
    output logic                wi_buser,

    // Write-in does not serve reads; tie off
    input  logic                wi_arvalid,
    output logic                wi_arready,
    output logic                wi_rvalid,
    input  logic                wi_rready,
    output logic [DATA_W-1:0]   wi_rdata,
    output logic [1:0]          wi_rresp,
    output logic                wi_rlast,

    // =====================================================================
    // Read-serve slave (driven by cafu2ip_aximm0 OUT_BAR decode)
    // =====================================================================
    input  logic                rs_arvalid,
    output logic                rs_arready,
    input  logic [ID_W-1:0]     rs_arid,
    input  logic [ADDR_W-1:0]   rs_araddr,
    input  logic [LEN_W-1:0]    rs_arlen,
    input  logic [2:0]          rs_arsize,
    input  logic [1:0]          rs_arburst,

    output logic                rs_rvalid,
    input  logic                rs_rready,
    output logic [ID_W-1:0]     rs_rid,
    output logic [DATA_W-1:0]   rs_rdata,
    output logic [1:0]          rs_rresp,
    output logic                rs_rlast,

    // Read-serve slave write channels tied off (read-only window)
    input  logic                rs_awvalid,
    output logic                rs_awready,
    input  logic                rs_wvalid,
    output logic                rs_wready,
    output logic                rs_bvalid,
    input  logic                rs_bready,
    output logic [1:0]          rs_bresp,

    // =====================================================================
    // Spill master (to EMIF AXI4 slave)
    // =====================================================================
    output logic                sp_awvalid,
    input  logic                sp_awready,
    output logic [ID_W-1:0]     sp_awid,
    output logic [ADDR_W-1:0]   sp_awaddr,
    output logic [LEN_W-1:0]    sp_awlen,
    output logic [2:0]          sp_awsize,
    output logic [1:0]          sp_awburst,
    output logic [3:0]          sp_awcache,
    output logic [2:0]          sp_awprot,

    output logic                sp_wvalid,
    input  logic                sp_wready,
    output logic [DATA_W-1:0]   sp_wdata,
    output logic [DATA_W/8-1:0] sp_wstrb,
    output logic                sp_wlast,

    input  logic                sp_bvalid,
    output logic                sp_bready,
    input  logic [ID_W-1:0]     sp_bid,
    input  logic [1:0]          sp_bresp,

    output logic                sp_arvalid,
    input  logic                sp_arready,
    output logic [ID_W-1:0]     sp_arid,
    output logic [ADDR_W-1:0]   sp_araddr,
    output logic [LEN_W-1:0]    sp_arlen,
    output logic [2:0]          sp_arsize,
    output logic [1:0]          sp_arburst,
    output logic [3:0]          sp_arcache,
    output logic [2:0]          sp_arprot,

    input  logic                sp_rvalid,
    output logic                sp_rready,
    input  logic [ID_W-1:0]     sp_rid,
    input  logic [DATA_W-1:0]   sp_rdata,
    input  logic [1:0]          sp_rresp,
    input  logic                sp_rlast,

    // =====================================================================
    // Status / debug (wired to DEBUG_REG by the wrapper)
    // =====================================================================
    output logic [7:0]          spill_in_use_pct,    // 0..100
    output logic [7:0]          error_status         // [0]=underrun, [1]=stale, [2]=ecc_poison
);

    localparam int FIFO_PTR_W   = $clog2(FIFO_DEPTH + 1);
    localparam int SPILL_BEATS  = (1 << (SPILL_BYTES_LOG2 - 6));   // 64 B per beat
    localparam int SPILL_PTR_W  = $clog2(SPILL_BEATS + 1);

    // ---------------------------------------------------------------------
    // FIFO storage (BRAM; synthesis will infer a true dual-port RAM)
    // ---------------------------------------------------------------------
    logic [DATA_W-1:0] fifo_mem [FIFO_DEPTH];
    logic [$clog2(FIFO_DEPTH)-1:0] fifo_wptr, fifo_rptr;
    logic [FIFO_PTR_W-1:0] fifo_count;
    wire fifo_full   = (fifo_count == FIFO_DEPTH);
    wire fifo_empty  = (fifo_count == 0);
    wire fifo_hi_wm  = (fifo_count >= FIFO_HI);
    wire fifo_lo_wm  = (fifo_count <= FIFO_LO);

    // ---------------------------------------------------------------------
    // Spill state — circular buffer in DDR4
    // ---------------------------------------------------------------------
    logic [SPILL_PTR_W-1:0] sp_wbeat, sp_rbeat;     // beat-granular pointers
    logic [SPILL_PTR_W-1:0] sp_count;
    wire spill_full   = (sp_count == SPILL_BEATS);
    wire spill_empty  = (sp_count == 0);

    assign spill_in_use_pct = (sp_count * 8'd100) >>> (SPILL_BYTES_LOG2 - 6);

    // ---------------------------------------------------------------------
    // Tie off unused channels
    // ---------------------------------------------------------------------
    assign wi_arready = 1'b0;
    assign wi_rvalid  = 1'b0;
    assign wi_rdata   = '0;
    assign wi_rresp   = 2'b00;
    assign wi_rlast   = 1'b0;

    assign rs_awready = 1'b0;
    assign rs_wready  = 1'b0;
    assign rs_bvalid  = 1'b0;
    assign rs_bresp   = 2'b00;

    // ---------------------------------------------------------------------
    // Write-in path
    // ---------------------------------------------------------------------
    // Strategy: accept (aw, w) together when:
    //   - FIFO not full         → push to FIFO
    //   - FIFO full but spill not full → forward beat to spill master
    //   - both full             → backpressure
    //
    // For simplicity the AXI write address handshake and the AXI write data
    // handshake are accepted in lockstep on the same cycle.

    logic sp_in_flight;     // 1 if a spill write is in progress
    logic drain_in_flight;  // 1 if a spill read is in progress

    wire wi_route_fifo  = !fifo_full;
    wire wi_route_spill = fifo_full && !spill_full && !sp_in_flight;

    wire wi_accept = wi_awvalid && wi_wvalid && (wi_route_fifo || wi_route_spill);
    assign wi_awready = wi_accept;
    assign wi_wready  = wi_accept;

    // Track outstanding B response per accepted beat
    logic        b_pending;
    logic [ID_W-1:0] b_pending_id;
    assign wi_bvalid = b_pending;
    assign wi_bid    = b_pending_id;
    assign wi_bresp  = 2'b00;
    assign wi_buser  = 1'b0;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            fifo_wptr   <= '0;
            fifo_rptr   <= '0;
            fifo_count  <= '0;
            sp_wbeat    <= '0;
            sp_rbeat    <= '0;
            sp_count    <= '0;
            sp_in_flight <= 1'b0;
            drain_in_flight <= 1'b0;
            sp_awvalid  <= 1'b0;
            sp_wvalid   <= 1'b0;
            sp_awid     <= '0;
            sp_awaddr   <= '0;
            sp_awlen    <= '0;
            sp_awsize   <= 3'b110;       // 64 B per beat
            sp_awburst  <= 2'b01;        // INCR
            sp_awcache  <= 4'b0011;      // bufferable + modifiable
            sp_awprot   <= 3'b010;       // unprivileged, non-secure, data
            sp_wdata    <= '0;
            sp_wstrb    <= '0;
            sp_wlast    <= 1'b0;
            sp_bready   <= 1'b1;
            // Spill read master idle (drain logic below)
            sp_arvalid  <= 1'b0;
            sp_arid     <= '0;
            sp_araddr   <= '0;
            sp_arlen    <= '0;
            sp_arsize   <= 3'b110;
            sp_arburst  <= 2'b01;
            sp_arcache  <= 4'b0011;
            sp_arprot   <= 3'b010;
            sp_rready   <= 1'b1;
            b_pending      <= 1'b0;
            b_pending_id   <= '0;
            error_status   <= '0;
            rs_rvalid      <= 1'b0;
            rs_rdata       <= '0;
            rs_rresp       <= 2'b00;
            rs_rid         <= '0;
            rs_rlast       <= 1'b0;
        end else begin
            // Compute fifo_count delta this cycle by netting all sources.
            // Sources: write-in route_fifo (+1), drain push (+1), read pop (-1).
            automatic logic do_fifo_push      = wi_accept && wi_route_fifo;
            automatic logic do_fifo_pop       = rs_arvalid && rs_arready && !fifo_empty;
            automatic logic do_drain_push     = sp_rvalid && sp_rready && drain_in_flight;
            automatic logic [FIFO_PTR_W-1:0] count_next = fifo_count
                + (do_fifo_push  ? 1'b1 : 1'b0)
                + (do_drain_push ? 1'b1 : 1'b0)
                - (do_fifo_pop   ? 1'b1 : 1'b0);

            // ---- Write-in accept ----
            if (wi_accept) begin
                if (wi_route_fifo) begin
                    fifo_mem[fifo_wptr] <= wi_wdata;
                    fifo_wptr  <= (fifo_wptr == FIFO_DEPTH-1) ? '0 : fifo_wptr + 1'b1;
                end else if (wi_route_spill) begin
                    // Issue spill write
                    sp_awvalid <= 1'b1;
                    sp_awaddr  <= SPILL_BASE_ADDR + (sp_wbeat << 6);
                    sp_awlen   <= 8'd0;
                    sp_awid    <= wi_awid;
                    sp_wvalid  <= 1'b1;
                    sp_wdata   <= wi_wdata;
                    sp_wstrb   <= wi_wstrb;
                    sp_wlast   <= 1'b1;
                    sp_in_flight <= 1'b1;
                    sp_wbeat   <= (sp_wbeat == SPILL_BEATS-1) ? '0 : sp_wbeat + 1'b1;
                    sp_count   <= sp_count + 1'b1;
                end
                b_pending    <= 1'b1;
                b_pending_id <= wi_awid;
            end

            // Spill write handshake
            if (sp_awvalid && sp_awready) sp_awvalid <= 1'b0;
            if (sp_wvalid  && sp_wready ) sp_wvalid  <= 1'b0;
            if (!sp_awvalid && !sp_wvalid && sp_in_flight && sp_bvalid) begin
                sp_in_flight <= 1'b0;
            end

            // Clear B
            if (b_pending && wi_bready) b_pending <= 1'b0;

            // ---- Read-serve path ----
            // Pop from FIFO when available; underrun otherwise
            if (rs_arvalid && rs_arready) begin
                if (!fifo_empty) begin
                    rs_rdata <= fifo_mem[fifo_rptr];
                    rs_rresp <= 2'b00;
                    rs_rid   <= rs_arid;
                    rs_rlast <= 1'b1;
                    rs_rvalid <= 1'b1;
                    fifo_rptr <= (fifo_rptr == FIFO_DEPTH-1) ? '0 : fifo_rptr + 1'b1;
                end else begin
                    // Underrun
                    rs_rdata <= '0;
                    rs_rresp <= 2'b10;        // SLVERR
                    rs_rid   <= rs_arid;
                    rs_rlast <= 1'b1;
                    rs_rvalid <= 1'b1;
                    error_status[0] <= 1'b1;
                end
            end
            if (rs_rvalid && rs_rready) rs_rvalid <= 1'b0;

            // ---- Drain from DDR4 into FIFO when FIFO low and spill non-empty ----
            // Issue an AXI read on spill master; on completion push data into FIFO.
            // Simplified: only one outstanding drain at a time.
            if (fifo_lo_wm && !spill_empty && !sp_arvalid && !drain_in_flight) begin
                sp_arvalid <= 1'b1;
                sp_araddr  <= SPILL_BASE_ADDR + (sp_rbeat << 6);
                sp_arid    <= '0;
                sp_arlen   <= 8'd0;
                drain_in_flight <= 1'b1;
            end
            if (sp_arvalid && sp_arready) sp_arvalid <= 1'b0;

            if (sp_rvalid && sp_rready && drain_in_flight) begin
                // Push drained beat into FIFO tail
                fifo_mem[fifo_wptr] <= sp_rdata;
                fifo_wptr  <= (fifo_wptr == FIFO_DEPTH-1) ? '0 : fifo_wptr + 1'b1;
                sp_rbeat   <= (sp_rbeat == SPILL_BEATS-1) ? '0 : sp_rbeat + 1'b1;
                sp_count   <= sp_count - 1'b1;
                drain_in_flight <= 1'b0;
            end

            // Net update of fifo_count once per cycle
            fifo_count <= count_next;
        end
    end

    assign rs_arready = !rs_rvalid;        // accept new AR when no R outstanding

endmodule
