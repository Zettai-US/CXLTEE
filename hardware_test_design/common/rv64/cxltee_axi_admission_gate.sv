// Transactional AXI4 admission gate for an HDM ingress channel.
//
// The permit decision is sampled only when AW/AR is accepted.  A transaction
// accepted while permitted is allowed to drain even if the live policy closes;
// subsequent transactions observe the new policy immediately.  Denied traffic
// is consumed locally and completed with DECERR, so a hostile requester cannot
// wedge the CXL link by repeatedly targeting a closed window.
//
// This first implementation intentionally permits at most one outstanding
// write and one outstanding read.  That makes the security transition atomic
// at transaction boundaries; a later multi-entry queue must preserve the same
// per-transaction admission snapshot.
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
    input  logic                      write_permit,
    input  logic                      read_permit,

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
    localparam logic [1:0] AXI_DECERR = 2'b11;

    logic write_admitted;
    logic write_data_done;
    logic write_protocol_error;
    logic [ID_WIDTH-1:0] denied_write_id;
    logic [LEN_WIDTH:0] write_beats_left;

    logic read_admitted;
    logic [ID_WIDTH-1:0] denied_read_id;
    logic [LEN_WIDTH:0] read_beats_left;

    assign s_awready = !write_busy && (write_permit ? m_awready : 1'b1);
    assign m_awvalid = !write_busy && write_permit && s_awvalid;
    assign m_awid = s_awid;
    assign m_awaddr = s_awaddr;
    assign m_awlen = s_awlen;
    assign m_awsize = s_awsize;
    assign m_awburst = s_awburst;
    assign m_awprot = s_awprot;
    assign m_awqos = s_awqos;
    assign m_awcache = s_awcache;
    assign m_awlock = s_awlock;
    assign m_awregion = s_awregion;
    assign m_awuser = s_awuser;

    assign s_wready = write_busy && !write_data_done &&
                      (write_admitted ? m_wready : 1'b1);
    assign m_wvalid = write_busy && write_admitted && !write_data_done &&
                      s_wvalid;
    assign m_wdata = s_wdata;
    assign m_wstrb = s_wstrb;
    assign m_wlast = s_wlast;
    assign m_wuser = s_wuser;

    assign s_bvalid = write_busy && write_data_done &&
                      (write_admitted ? m_bvalid : 1'b1);
    assign s_bid = write_admitted ? m_bid : denied_write_id;
    assign s_bresp = write_admitted ?
                     (write_protocol_error ? AXI_DECERR : m_bresp) : AXI_DECERR;
    assign s_buser = write_admitted ? m_buser : '0;
    assign m_bready = write_busy && write_admitted && write_data_done &&
                      s_bready;

    assign s_arready = !read_busy && (read_permit ? m_arready : 1'b1);
    assign m_arvalid = !read_busy && read_permit && s_arvalid;
    assign m_arid = s_arid;
    assign m_araddr = s_araddr;
    assign m_arlen = s_arlen;
    assign m_arsize = s_arsize;
    assign m_arburst = s_arburst;
    assign m_arprot = s_arprot;
    assign m_arqos = s_arqos;
    assign m_arcache = s_arcache;
    assign m_arlock = s_arlock;
    assign m_arregion = s_arregion;
    assign m_aruser = s_aruser;

    assign s_rvalid = read_busy && (read_admitted ? m_rvalid : 1'b1);
    assign s_rid = read_admitted ? m_rid : denied_read_id;
    assign s_rdata = read_admitted ? m_rdata : '0;
    assign s_rresp = read_admitted ? m_rresp : AXI_DECERR;
    assign s_rlast = read_admitted ? m_rlast : (read_beats_left == 1);
    assign s_ruser = read_admitted ? m_ruser : '0;
    assign m_rready = read_busy && read_admitted && s_rready;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            write_busy <= 1'b0;
            write_admitted <= 1'b0;
            write_data_done <= 1'b0;
            write_protocol_error <= 1'b0;
            denied_write_id <= '0;
            write_beats_left <= '0;
        end else begin
            if (!write_busy && s_awvalid && s_awready) begin
                write_busy <= 1'b1;
                write_admitted <= write_permit;
                write_data_done <= 1'b0;
                write_protocol_error <= 1'b0;
                denied_write_id <= s_awid;
                write_beats_left <= {1'b0, s_awlen} + 1'b1;
            end else if (write_busy) begin
                if (s_wvalid && s_wready) begin
                    if (s_wlast != (write_beats_left == 1))
                        write_protocol_error <= 1'b1;
                    if (write_beats_left != 0)
                        write_beats_left <= write_beats_left - 1'b1;
                    if (write_beats_left == 1)
                        write_data_done <= 1'b1;
                end
                if (s_bvalid && s_bready) begin
                    write_busy <= 1'b0;
                    write_admitted <= 1'b0;
                    write_data_done <= 1'b0;
                    write_beats_left <= '0;
                end
            end
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            read_busy <= 1'b0;
            read_admitted <= 1'b0;
            denied_read_id <= '0;
            read_beats_left <= '0;
        end else begin
            if (!read_busy && s_arvalid && s_arready) begin
                read_busy <= 1'b1;
                read_admitted <= read_permit;
                denied_read_id <= s_arid;
                read_beats_left <= {1'b0, s_arlen} + 1'b1;
            end else if (read_busy && s_rvalid && s_rready) begin
                if (read_beats_left != 0)
                    read_beats_left <= read_beats_left - 1'b1;
                if ((!read_admitted && read_beats_left == 1) ||
                    (read_admitted && (m_rlast || read_beats_left == 1))) begin
                    read_busy <= 1'b0;
                    read_admitted <= 1'b0;
                    read_beats_left <= '0;
                end
            end
        end
    end

`ifndef SYNTHESIS
    property forwarded_aw_was_permitted;
        @(posedge clk) m_awvalid |-> (s_awvalid && write_permit && !write_busy);
    endproperty
    assert property (forwarded_aw_was_permitted);

    property forwarded_ar_was_permitted;
        @(posedge clk) m_arvalid |-> (s_arvalid && read_permit && !read_busy);
    endproperty
    assert property (forwarded_ar_was_permitted);

    property no_write_data_without_admission;
        @(posedge clk) m_wvalid |-> (write_busy && write_admitted);
    endproperty
    assert property (no_write_data_without_admission);
`endif
endmodule
