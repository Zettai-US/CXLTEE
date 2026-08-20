// Lightweight DCOH completion writeback engine for simulation and simple RTL tests.
module vortex_dcoh_writeback #(
    parameter int AXI_ADDR_WIDTH = 64,
    parameter int AXI_DATA_WIDTH = 512,
    parameter int AXI_ID_WIDTH = 4,
    parameter int MAX_OUTSTANDING = 4,
    parameter int COMPLETION_FIFO_DEPTH = 8
) (
    input  logic                      clk,
    input  logic                      rst_n,

    input  logic [AXI_ADDR_WIDTH-1:0] completion_base_addr,
    input  logic                      dcoh_enable,

    input  logic                      kernel_done,
    input  logic [31:0]               kernel_status,
    input  logic [63:0]               kernel_result,
    input  logic [AXI_ADDR_WIDTH-1:0] completion_addr,

    output logic [AXI_ID_WIDTH-1:0]   m_axi_dcoh_awid,
    output logic [AXI_ADDR_WIDTH-1:0] m_axi_dcoh_awaddr,
    output logic [7:0]                m_axi_dcoh_awlen,
    output logic [2:0]                m_axi_dcoh_awsize,
    output logic [1:0]                m_axi_dcoh_awburst,
    output logic                      m_axi_dcoh_awlock,
    output logic [3:0]                m_axi_dcoh_awcache,
    output logic [2:0]                m_axi_dcoh_awprot,
    output logic [3:0]                m_axi_dcoh_awqos,
    output logic                      m_axi_dcoh_awvalid,
    input  logic                      m_axi_dcoh_awready,
    output logic                      m_axi_dcoh_awuser,

    output logic [AXI_DATA_WIDTH-1:0] m_axi_dcoh_wdata,
    output logic [AXI_DATA_WIDTH/8-1:0] m_axi_dcoh_wstrb,
    output logic                      m_axi_dcoh_wlast,
    output logic                      m_axi_dcoh_wvalid,
    input  logic                      m_axi_dcoh_wready,
    output logic                      m_axi_dcoh_wuser,

    input  logic [AXI_ID_WIDTH-1:0]   m_axi_dcoh_bid,
    input  logic [1:0]                m_axi_dcoh_bresp,
    input  logic                      m_axi_dcoh_bvalid,
    output logic                      m_axi_dcoh_bready,

    output logic                      dcoh_busy,
    output logic                      dcoh_done,
    output logic [31:0]               dcoh_status,
    output logic [$clog2(MAX_OUTSTANDING+1)-1:0] outstanding_count
);

    typedef enum logic [1:0] {
        ST_IDLE,
        ST_ADDR_DATA,
        ST_RESP
    } state_t;

    state_t state;
    logic [AXI_ADDR_WIDTH-1:0] write_addr;

    assign m_axi_dcoh_awid    = '0;
    assign m_axi_dcoh_awlen   = 8'h00;
    assign m_axi_dcoh_awsize  = 3'd6;   // 64-byte beat
    assign m_axi_dcoh_awburst = 2'b01;  // INCR
    assign m_axi_dcoh_awlock  = 1'b0;
    assign m_axi_dcoh_awcache = 4'b0011;
    assign m_axi_dcoh_awprot  = 3'b000;
    assign m_axi_dcoh_awqos   = 4'h0;
    assign m_axi_dcoh_awuser  = 1'b0;
    assign m_axi_dcoh_wlast   = 1'b1;
    assign m_axi_dcoh_wuser   = 1'b0;
    assign m_axi_dcoh_bready  = (state == ST_RESP);

    always_comb begin
        m_axi_dcoh_wdata = '0;
        m_axi_dcoh_wdata[31:0]   = 32'hDEAD_BEEF;
        m_axi_dcoh_wdata[63:32]  = kernel_status;
        m_axi_dcoh_wdata[127:64] = kernel_result;
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= ST_IDLE;
            write_addr <= '0;
            m_axi_dcoh_awaddr <= '0;
            m_axi_dcoh_awvalid <= 1'b0;
            m_axi_dcoh_wvalid <= 1'b0;
            m_axi_dcoh_wstrb <= '0;
            dcoh_busy <= 1'b0;
            dcoh_done <= 1'b0;
            dcoh_status <= '0;
            outstanding_count <= '0;
        end else begin
            dcoh_done <= 1'b0;

            case (state)
                ST_IDLE: begin
                    m_axi_dcoh_awvalid <= 1'b0;
                    m_axi_dcoh_wvalid <= 1'b0;
                    dcoh_busy <= 1'b0;
                    outstanding_count <= '0;
                    if (kernel_done && dcoh_enable) begin
                        write_addr <= (completion_addr != '0) ? completion_addr : completion_base_addr;
                        m_axi_dcoh_awaddr <= (completion_addr != '0) ? completion_addr : completion_base_addr;
                        m_axi_dcoh_wstrb <= {{(AXI_DATA_WIDTH/8)-16{1'b0}}, 16'hFFFF};
                        m_axi_dcoh_awvalid <= 1'b1;
                        m_axi_dcoh_wvalid <= 1'b1;
                        dcoh_busy <= 1'b1;
                        outstanding_count <= 1;
                        state <= ST_ADDR_DATA;
                    end
                end

                ST_ADDR_DATA: begin
                    dcoh_busy <= 1'b1;
                    if (m_axi_dcoh_awvalid && m_axi_dcoh_awready) begin
                        m_axi_dcoh_awvalid <= 1'b0;
                    end
                    if (m_axi_dcoh_wvalid && m_axi_dcoh_wready) begin
                        m_axi_dcoh_wvalid <= 1'b0;
                    end
                    if ((!m_axi_dcoh_awvalid || m_axi_dcoh_awready) &&
                        (!m_axi_dcoh_wvalid || m_axi_dcoh_wready)) begin
                        state <= ST_RESP;
                    end
                end

                ST_RESP: begin
                    dcoh_busy <= 1'b1;
                    if (m_axi_dcoh_bvalid) begin
                        dcoh_status <= {30'h0, m_axi_dcoh_bresp};
                        dcoh_done <= 1'b1;
                        outstanding_count <= '0;
                        state <= ST_IDLE;
                    end
                end

                default: state <= ST_IDLE;
            endcase
        end
    end

endmodule
