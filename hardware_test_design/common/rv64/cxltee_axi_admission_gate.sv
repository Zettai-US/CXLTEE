// Registered transactional AXI4 admission gate for an HDM ingress channel.
//
// CXL-facing AWREADY/ARREADY depend only on local state. Every accepted address
// is captured before a fixed-latency policy decision arrives. Admitted
// transactions are then dispatched from those registers; denied reads are
// completed locally with zero-filled OKAY responses, while denied writes are
// drained locally and completed with DECERR. One read and one write may be
// outstanding, preserving transaction-boundary policy atomicity without a
// combinational policy/downstream-ready feedback path into the CXL hard IP.
`timescale 1ns/1ps

module cxltee_axi_admission_gate #(
    parameter integer DATA_WIDTH = 512,
    parameter integer ADDR_WIDTH = 52,
    parameter integer ID_WIDTH = 8,
    parameter integer LEN_WIDTH = 10,
    parameter integer USER_WIDTH = 1
) (
    input  logic                      clk,
    input  logic                      rst_n,
    input  logic                      write_decision_valid,
    input  logic                      write_decision_grant,
    input  logic                      read_decision_valid,
    input  logic                      read_decision_grant,

    input  logic                      s_awvalid,
    output logic                      s_awready,
    input  logic [ID_WIDTH-1:0]       s_awid,
    input  logic [ADDR_WIDTH-1:0]     s_awaddr,
    input  logic [LEN_WIDTH-1:0]      s_awlen,
    input  logic [2:0]                s_awsize,
    input  logic [1:0]                s_awburst,
    input  logic [2:0]                s_awprot,
    input  logic [3:0]                s_awqos,
    input  logic [3:0]                s_awcache,
    input  logic [1:0]                s_awlock,
    input  logic [3:0]                s_awregion,
    input  logic [USER_WIDTH-1:0]     s_awuser,
    input  logic                      s_wvalid,
    output logic                      s_wready,
    input  logic [DATA_WIDTH-1:0]     s_wdata,
    input  logic [DATA_WIDTH/8-1:0]   s_wstrb,
    input  logic                      s_wlast,
    input  logic [USER_WIDTH-1:0]     s_wuser,
    output logic                      s_bvalid,
    input  logic                      s_bready,
    output logic [ID_WIDTH-1:0]       s_bid,
    output logic [1:0]                s_bresp,
    output logic [USER_WIDTH-1:0]     s_buser,

    input  logic                      s_arvalid,
    output logic                      s_arready,
    input  logic [ID_WIDTH-1:0]       s_arid,
    input  logic [ADDR_WIDTH-1:0]     s_araddr,
    input  logic [LEN_WIDTH-1:0]      s_arlen,
    input  logic [2:0]                s_arsize,
    input  logic [1:0]                s_arburst,
    input  logic [2:0]                s_arprot,
    input  logic [3:0]                s_arqos,
    input  logic [3:0]                s_arcache,
    input  logic [1:0]                s_arlock,
    input  logic [3:0]                s_arregion,
    input  logic [USER_WIDTH-1:0]     s_aruser,
    output logic                      s_rvalid,
    input  logic                      s_rready,
    output logic [ID_WIDTH-1:0]       s_rid,
    output logic [DATA_WIDTH-1:0]     s_rdata,
    output logic [1:0]                s_rresp,
    output logic                      s_rlast,
    output logic [USER_WIDTH-1:0]     s_ruser,

    output logic                      m_awvalid,
    input  logic                      m_awready,
    output logic [ID_WIDTH-1:0]       m_awid,
    output logic [ADDR_WIDTH-1:0]     m_awaddr,
    output logic [LEN_WIDTH-1:0]      m_awlen,
    output logic [2:0]                m_awsize,
    output logic [1:0]                m_awburst,
    output logic [2:0]                m_awprot,
    output logic [3:0]                m_awqos,
    output logic [3:0]                m_awcache,
    output logic [1:0]                m_awlock,
    output logic [3:0]                m_awregion,
    output logic [USER_WIDTH-1:0]     m_awuser,
    output logic                      m_wvalid,
    input  logic                      m_wready,
    output logic [DATA_WIDTH-1:0]     m_wdata,
    output logic [DATA_WIDTH/8-1:0]   m_wstrb,
    output logic                      m_wlast,
    output logic [USER_WIDTH-1:0]     m_wuser,
    input  logic                      m_bvalid,
    output logic                      m_bready,
    input  logic [ID_WIDTH-1:0]       m_bid,
    input  logic [1:0]                m_bresp,
    input  logic [USER_WIDTH-1:0]     m_buser,

    output logic                      m_arvalid,
    input  logic                      m_arready,
    output logic [ID_WIDTH-1:0]       m_arid,
    output logic [ADDR_WIDTH-1:0]     m_araddr,
    output logic [LEN_WIDTH-1:0]      m_arlen,
    output logic [2:0]                m_arsize,
    output logic [1:0]                m_arburst,
    output logic [2:0]                m_arprot,
    output logic [3:0]                m_arqos,
    output logic [3:0]                m_arcache,
    output logic [1:0]                m_arlock,
    output logic [3:0]                m_arregion,
    output logic [USER_WIDTH-1:0]     m_aruser,
    input  logic                      m_rvalid,
    output logic                      m_rready,
    input  logic [ID_WIDTH-1:0]       m_rid,
    input  logic [DATA_WIDTH-1:0]     m_rdata,
    input  logic [1:0]                m_rresp,
    input  logic                      m_rlast,
    input  logic [USER_WIDTH-1:0]     m_ruser,

    output logic                      write_busy,
    output logic                      read_busy
);
    localparam logic [1:0] AXI_OKAY   = 2'b00;
    localparam logic [1:0] AXI_DECERR = 2'b11;

    typedef enum logic [2:0] {
        WR_EMPTY, WR_CLASSIFY, WR_SEND_AW, WR_DATA, WR_RESPONSE
    } write_state_t;
    typedef enum logic [1:0] {
        RD_EMPTY, RD_CLASSIFY, RD_SEND_AR, RD_RESPONSE
    } read_state_t;

    write_state_t write_state;
    read_state_t read_state;
    logic write_admitted;
    logic write_protocol_error;
    logic [LEN_WIDTH:0] write_beats_left;
    // Two non-fall-through W custody slots. Upstream capacity is exclusively
    // local registered occupancy, deliberately excluding downstream READY.
    // Hard reset requires the surrounding system's external quiescence contract;
    // policy decisions never clear accepted W data or transaction debt.
    logic [1:0] w_count;
    logic w_read_ptr, w_write_ptr;
    logic [DATA_WIDTH-1:0] w_data_q [0:1];
    logic [DATA_WIDTH/8-1:0] w_strb_q [0:1];
    logic w_last_q [0:1];
    logic [USER_WIDTH-1:0] w_user_q [0:1];
    logic w_expected_last_q [0:1];
    logic w_push, w_pop;
    logic read_admitted;
    logic [LEN_WIDTH:0] read_beats_left;

    logic [ID_WIDTH-1:0] awid_q;
    logic [ADDR_WIDTH-1:0] awaddr_q;
    logic [LEN_WIDTH-1:0] awlen_q;
    logic [2:0] awsize_q;
    logic [1:0] awburst_q;
    logic [2:0] awprot_q;
    logic [3:0] awqos_q, awcache_q, awregion_q;
    logic [1:0] awlock_q;
    logic [USER_WIDTH-1:0] awuser_q;

    logic [ID_WIDTH-1:0] arid_q;
    logic [ADDR_WIDTH-1:0] araddr_q;
    logic [LEN_WIDTH-1:0] arlen_q;
    logic [2:0] arsize_q;
    logic [1:0] arburst_q;
    logic [2:0] arprot_q;
    logic [3:0] arqos_q, arcache_q, arregion_q;
    logic [1:0] arlock_q;
    logic [USER_WIDTH-1:0] aruser_q;

    assign s_awready = rst_n && write_state == WR_EMPTY;
    assign s_arready = rst_n && read_state == RD_EMPTY;
    assign write_busy = write_state != WR_EMPTY;
    assign read_busy = read_state != RD_EMPTY;

    assign m_awvalid = write_state == WR_SEND_AW;
    assign m_awid = awid_q;
    assign m_awaddr = awaddr_q;
    assign m_awlen = awlen_q;
    assign m_awsize = awsize_q;
    assign m_awburst = awburst_q;
    assign m_awprot = awprot_q;
    assign m_awqos = awqos_q;
    assign m_awcache = awcache_q;
    assign m_awlock = awlock_q;
    assign m_awregion = awregion_q;
    assign m_awuser = awuser_q;

    assign s_wready = write_state == WR_DATA && write_beats_left != 0 &&
                      (!write_admitted || w_count < 2);
    assign m_wvalid = write_state == WR_DATA && write_admitted && w_count != 0;
    assign m_wdata = w_data_q[w_read_ptr];
    assign m_wstrb = w_strb_q[w_read_ptr];
    assign m_wlast = w_last_q[w_read_ptr];
    assign m_wuser = w_user_q[w_read_ptr];
    assign w_push = s_wvalid && s_wready && write_admitted;
    assign w_pop = m_wvalid && m_wready;

    assign s_bvalid = write_state == WR_RESPONSE &&
                      (write_admitted ? m_bvalid : 1'b1);
    assign s_bid = write_admitted ? m_bid : awid_q;
    assign s_bresp = write_admitted ?
                     (write_protocol_error ? AXI_DECERR : m_bresp) : AXI_DECERR;
    assign s_buser = write_admitted ? m_buser : '0;
    assign m_bready = write_state == WR_RESPONSE && write_admitted && s_bready;

    assign m_arvalid = read_state == RD_SEND_AR;
    assign m_arid = arid_q;
    assign m_araddr = araddr_q;
    assign m_arlen = arlen_q;
    assign m_arsize = arsize_q;
    assign m_arburst = arburst_q;
    assign m_arprot = arprot_q;
    assign m_arqos = arqos_q;
    assign m_arcache = arcache_q;
    assign m_arlock = arlock_q;
    assign m_arregion = arregion_q;
    assign m_aruser = aruser_q;

    assign s_rvalid = read_state == RD_RESPONSE &&
                      (read_admitted ? m_rvalid : 1'b1);
    assign s_rid = read_admitted ? m_rid : arid_q;
    assign s_rdata = read_admitted ? m_rdata : '0;
    assign s_rresp = read_admitted ? m_rresp : AXI_OKAY;
    assign s_rlast = read_admitted ? m_rlast : (read_beats_left == 1);
    assign s_ruser = read_admitted ? m_ruser : '0;
    assign m_rready = read_state == RD_RESPONSE && read_admitted && s_rready;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            write_state <= WR_EMPTY;
            write_admitted <= 1'b0;
            write_protocol_error <= 1'b0;
            write_beats_left <= '0;
            w_count <= '0;
            w_read_ptr <= 1'b0;
            w_write_ptr <= 1'b0;
            for (integer slot = 0; slot < 2; slot = slot + 1) begin
                w_data_q[slot] <= '0;
                w_strb_q[slot] <= '0;
                w_last_q[slot] <= 1'b0;
                w_user_q[slot] <= '0;
                w_expected_last_q[slot] <= 1'b0;
            end
            awid_q <= '0;
            awaddr_q <= '0;
            awlen_q <= '0;
            awsize_q <= '0;
            awburst_q <= '0;
            awprot_q <= '0;
            awqos_q <= '0;
            awcache_q <= '0;
            awlock_q <= '0;
            awregion_q <= '0;
            awuser_q <= '0;
        end else begin
            case ({w_push, w_pop})
                2'b10: w_count <= w_count + 1'b1;
                2'b01: w_count <= w_count - 1'b1;
                default: ;
            endcase
            if (w_push) begin
                w_data_q[w_write_ptr] <= s_wdata;
                w_strb_q[w_write_ptr] <= s_wstrb;
                w_last_q[w_write_ptr] <= s_wlast;
                w_user_q[w_write_ptr] <= s_wuser;
                w_expected_last_q[w_write_ptr] <= write_beats_left == 1;
                w_write_ptr <= ~w_write_ptr;
            end
            if (w_pop)
                w_read_ptr <= ~w_read_ptr;
            case (write_state)
                WR_EMPTY: begin
                    write_admitted <= 1'b0;
                    write_protocol_error <= 1'b0;
                    write_beats_left <= '0;
                    if (s_awvalid && s_awready) begin
                        awid_q <= s_awid;
                        awaddr_q <= s_awaddr;
                        awlen_q <= s_awlen;
                        awsize_q <= s_awsize;
                        awburst_q <= s_awburst;
                        awprot_q <= s_awprot;
                        awqos_q <= s_awqos;
                        awcache_q <= s_awcache;
                        awlock_q <= s_awlock;
                        awregion_q <= s_awregion;
                        awuser_q <= s_awuser;
                        write_beats_left <= {1'b0, s_awlen} + 1'b1;
                        write_state <= WR_CLASSIFY;
                    end
                end
                WR_CLASSIFY: begin
                    if (write_decision_valid) begin
                        write_admitted <= write_decision_grant;
                        write_state <= write_decision_grant ?
                                       WR_SEND_AW : WR_DATA;
                    end
                end
                WR_SEND_AW: begin
                    if (m_awvalid && m_awready)
                        write_state <= WR_DATA;
                end
                WR_DATA: begin
                    if (s_wvalid && s_wready) begin
                        if (s_wlast != (write_beats_left == 1))
                            write_protocol_error <= 1'b1;
                        if (write_beats_left != 0)
                            write_beats_left <= write_beats_left - 1'b1;
                        if (!write_admitted && write_beats_left == 1)
                            write_state <= WR_RESPONSE;
                    end
                    // Upstream final acceptance does not retire backend debt.
                    // The declared terminal marker is independent of WLAST:
                    // preserve malformed supplied LAST and report sticky DECERR.
                    if (w_pop && w_expected_last_q[w_read_ptr])
                        write_state <= WR_RESPONSE;
                end
                WR_RESPONSE: begin
                    if (s_bvalid && s_bready) begin
                        write_state <= WR_EMPTY;
                        write_admitted <= 1'b0;
                        write_protocol_error <= 1'b0;
                        write_beats_left <= '0;
                    end
                end
                default: write_state <= WR_EMPTY;
            endcase
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            read_state <= RD_EMPTY;
            read_admitted <= 1'b0;
            read_beats_left <= '0;
            arid_q <= '0;
            araddr_q <= '0;
            arlen_q <= '0;
            arsize_q <= '0;
            arburst_q <= '0;
            arprot_q <= '0;
            arqos_q <= '0;
            arcache_q <= '0;
            arlock_q <= '0;
            arregion_q <= '0;
            aruser_q <= '0;
        end else begin
            case (read_state)
                RD_EMPTY: begin
                    read_admitted <= 1'b0;
                    read_beats_left <= '0;
                    if (s_arvalid && s_arready) begin
                        arid_q <= s_arid;
                        araddr_q <= s_araddr;
                        arlen_q <= s_arlen;
                        arsize_q <= s_arsize;
                        arburst_q <= s_arburst;
                        arprot_q <= s_arprot;
                        arqos_q <= s_arqos;
                        arcache_q <= s_arcache;
                        arlock_q <= s_arlock;
                        arregion_q <= s_arregion;
                        aruser_q <= s_aruser;
                        read_beats_left <= {1'b0, s_arlen} + 1'b1;
                        read_state <= RD_CLASSIFY;
                    end
                end
                RD_CLASSIFY: begin
                    if (read_decision_valid) begin
                        read_admitted <= read_decision_grant;
                        read_state <= read_decision_grant ?
                                      RD_SEND_AR : RD_RESPONSE;
                    end
                end
                RD_SEND_AR: begin
                    if (m_arvalid && m_arready)
                        read_state <= RD_RESPONSE;
                end
                RD_RESPONSE: begin
                    if (s_rvalid && s_rready) begin
                        if (read_beats_left != 0)
                            read_beats_left <= read_beats_left - 1'b1;
                        if ((!read_admitted && read_beats_left == 1) ||
                            (read_admitted &&
                             (m_rlast || read_beats_left == 1))) begin
                            read_state <= RD_EMPTY;
                            read_admitted <= 1'b0;
                            read_beats_left <= '0;
                        end
                    end
                end
                default: read_state <= RD_EMPTY;
            endcase
        end
    end

`ifndef SYNTHESIS
    property forwarded_aw_is_registered;
        @(posedge clk) m_awvalid |->
            (write_state == WR_SEND_AW && write_admitted);
    endproperty
    assert property (forwarded_aw_is_registered);

    property forwarded_ar_is_registered;
        @(posedge clk) m_arvalid |->
            (read_state == RD_SEND_AR && read_admitted);
    endproperty
    assert property (forwarded_ar_is_registered);

    property no_write_data_without_admission;
        @(posedge clk) m_wvalid |->
            (write_state == WR_DATA && write_admitted);
    endproperty
    assert property (no_write_data_without_admission);

    assert property (@(posedge clk) disable iff (!rst_n) w_count <= 2);
    assert property (@(posedge clk) disable iff (!rst_n)
        w_count != 0 |-> write_busy && write_admitted);
    assert property (@(posedge clk) disable iff (!rst_n)
        write_state == WR_RESPONSE |-> w_count == 0);
    assert property (@(posedge clk) disable iff (!rst_n)
        m_wvalid && !m_wready |=> m_wvalid &&
        $stable({m_wdata, m_wstrb, m_wlast, m_wuser}));
`endif
endmodule
