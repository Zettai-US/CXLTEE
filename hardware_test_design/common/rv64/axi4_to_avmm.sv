// axi4_to_avmm.sv - AXI4 slave to Avalon-MM master bridge
// Bridges the CXL IP's ip2hdm_aximm AXI4 outputs to the DDR4 EMIF's
// Avalon-MM slave interface.
//
// Simplifications for this use case:
//   - Single-beat transactions only (awlen/arlen = 0)
//   - Write and read are mutually exclusive (no interleaving)
//   - 512-bit data width on both sides
//   - Address truncated from AXI to Avalon, optionally dropping channel
//     interleave bits above the 64B line offset.

module axi4_to_avmm #(
    parameter AXI_ADDR_WIDTH          = 52,
    parameter AXI_ID_WIDTH            = 8,
    parameter AMM_ADDR_WIDTH          = 26,
    parameter DATA_WIDTH              = 512,
    parameter CHANNEL_INTERLEAVE_BITS = 0
)(
    input  logic clk,
    input  logic rst_n,

    // AXI4 Slave (from CXL IP ip2hdm_aximm)
    input  logic                       axi_awvalid,
    output logic                       axi_awready,
    input  logic [AXI_ID_WIDTH-1:0]    axi_awid,
    input  logic [AXI_ADDR_WIDTH-1:0]  axi_awaddr,
    input  logic [9:0]                 axi_awlen,
    input  logic [2:0]                 axi_awsize,
    input  logic [1:0]                 axi_awburst,

    input  logic                       axi_wvalid,
    output logic                       axi_wready,
    input  logic [DATA_WIDTH-1:0]      axi_wdata,
    input  logic [DATA_WIDTH/8-1:0]    axi_wstrb,
    input  logic                       axi_wlast,

    output logic                       axi_bvalid,
    input  logic                       axi_bready,
    output logic [AXI_ID_WIDTH-1:0]    axi_bid,
    output logic [1:0]                 axi_bresp,

    input  logic                       axi_arvalid,
    output logic                       axi_arready,
    input  logic [AXI_ID_WIDTH-1:0]    axi_arid,
    input  logic [AXI_ADDR_WIDTH-1:0]  axi_araddr,
    input  logic [9:0]                 axi_arlen,
    input  logic [2:0]                 axi_arsize,
    input  logic [1:0]                 axi_arburst,

    output logic                       axi_rvalid,
    input  logic                       axi_rready,
    output logic [AXI_ID_WIDTH-1:0]    axi_rid,
    output logic [DATA_WIDTH-1:0]      axi_rdata,
    output logic [1:0]                 axi_rresp,
    output logic                       axi_rlast,

    // Avalon-MM Master (to DDR4 EMIF)
    input  logic                       amm_ready,
    output logic                       amm_read,
    output logic                       amm_write,
    output logic [AMM_ADDR_WIDTH-1:0]  amm_address,
    output logic [DATA_WIDTH-1:0]      amm_writedata,
    output logic [DATA_WIDTH/8-1:0]    amm_byteenable,
    output logic [6:0]                 amm_burstcount,
    input  logic [DATA_WIDTH-1:0]      amm_readdata,
    input  logic                       amm_readdatavalid
);

    localparam int AXI_ADDR_LSB = 6 + CHANNEL_INTERLEAVE_BITS;
    localparam int AXI_ADDR_MSB = AXI_ADDR_LSB + AMM_ADDR_WIDTH - 1;

    // =========================================================================
    // FSM
    // =========================================================================
    typedef enum logic [2:0] {
        IDLE,
        WRITE_DATA,
        WRITE_AMM,
        WRITE_RESP,
        READ_AMM,
        READ_RESP
    } state_t;
    state_t state;

    logic [AXI_ID_WIDTH-1:0] pending_id;
    logic [DATA_WIDTH-1:0]   wr_data_buf;
    logic [DATA_WIDTH/8-1:0] wr_strb_buf;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state        <= IDLE;
            axi_awready  <= 1'b0;
            axi_wready   <= 1'b0;
            axi_bvalid   <= 1'b0;
            axi_arready  <= 1'b0;
            axi_rvalid   <= 1'b0;
            axi_rlast    <= 1'b0;
            amm_read     <= 1'b0;
            amm_write    <= 1'b0;
        end else begin
            case (state)
                IDLE: begin
                    axi_awready <= 1'b1;
                    axi_arready <= 1'b1;
                    axi_bvalid  <= 1'b0;
                    axi_rvalid  <= 1'b0;
                    amm_read    <= 1'b0;
                    amm_write   <= 1'b0;

                    if (axi_awvalid) begin
                        pending_id  <= axi_awid;
                        amm_address <= axi_awaddr[AXI_ADDR_MSB:AXI_ADDR_LSB];
                        axi_awready <= 1'b0;
                        axi_arready <= 1'b0;
                        axi_wready  <= 1'b1;
                        state       <= WRITE_DATA;
                    end else if (axi_arvalid) begin
                        pending_id  <= axi_arid;
                        amm_address <= axi_araddr[AXI_ADDR_MSB:AXI_ADDR_LSB];
                        axi_awready <= 1'b0;
                        axi_arready <= 1'b0;
                        amm_read       <= 1'b1;
                        amm_burstcount <= 7'd1;
                        state          <= READ_AMM;
                    end
                end

                // --- Write path ---
                WRITE_DATA: begin
                    if (axi_wvalid) begin
                        wr_data_buf <= axi_wdata;
                        wr_strb_buf <= axi_wstrb;
                        axi_wready  <= 1'b0;
                        amm_write      <= 1'b1;
                        amm_writedata  <= axi_wdata;
                        amm_byteenable <= axi_wstrb;
                        amm_burstcount <= 7'd1;
                        state          <= WRITE_AMM;
                    end
                end

                WRITE_AMM: begin
                    if (amm_ready) begin
                        amm_write  <= 1'b0;
                        axi_bvalid <= 1'b1;
                        axi_bid    <= pending_id;
                        axi_bresp  <= 2'b00;  // OKAY
                        state      <= WRITE_RESP;
                    end
                end

                WRITE_RESP: begin
                    if (axi_bready) begin
                        axi_bvalid <= 1'b0;
                        state      <= IDLE;
                    end
                end

                // --- Read path ---
                READ_AMM: begin
                    if (amm_ready) begin
                        amm_read <= 1'b0;
                        state    <= READ_RESP;
                    end
                end

                READ_RESP: begin
                    if (amm_readdatavalid) begin
                        axi_rvalid <= 1'b1;
                        axi_rid    <= pending_id;
                        axi_rdata  <= amm_readdata;
                        axi_rresp  <= 2'b00;
                        axi_rlast  <= 1'b1;
                    end
                    if (axi_rvalid && axi_rready) begin
                        axi_rvalid <= 1'b0;
                        axi_rlast  <= 1'b0;
                        state      <= IDLE;
                    end
                end

                default: state <= IDLE;
            endcase
        end
    end

endmodule
