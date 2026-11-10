// Explicit board-slice test composition. Endpoint crypto/control, admission
// and IOPMP plus the unmodified board MC write request frontend are real RTL.
// Host, native provider, logical-address DDR/B responses and GPU are models.
// The logical DDR image verifies crypto/write-request bytes, not physical
// placement or MC read/write arbitration. Read stimulus bypasses that frontend.
module cxltee_native_board_sim_top(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic cfg_write,cfg_read,input logic [11:0] cfg_address,
 input logic [31:0] cfg_writedata,input logic [3:0] cfg_byteenable,
 output logic cfg_ready,output logic [31:0] cfg_readdata,
 input logic [7:0] s_awid,input logic [51:0] s_awaddr,input logic [9:0] s_awlen,
 input logic [2:0] s_awsize,input logic [1:0] s_awburst,input logic s_awvalid,output logic s_awready,
 input logic [511:0] s_wdata,input logic [63:0] s_wstrb,input logic s_wlast,s_wvalid,output logic s_wready,
 output logic [7:0] s_bid,output logic [1:0] s_bresp,output logic s_bvalid,input logic s_bready,
 output logic [7:0] m_awid,output logic [51:0] m_awaddr,output logic [9:0] m_awlen,
 output logic [2:0] m_awsize,output logic [1:0] m_awburst,output logic m_awvalid,input logic m_awready,
 output logic [511:0] m_wdata,output logic [63:0] m_wstrb,output logic m_wlast,m_wvalid,input logic m_wready,
 input logic [7:0] m_bid,input logic [1:0] m_bresp,input logic m_bvalid,output logic m_bready,
 output logic authority_valid,publication_valid,output logic [63:0] publication_reservation_id,
 output logic busy,cleanup_done,quarantined,output logic [7:0] error_status,output logic k1_authenticated,
 input logic [3:0] host_source,
 input logic policy_cfg_write,policy_cfg_lock,
 input logic [63:0] policy_base,policy_limit,
 input logic [15:0] policy_source_mask,
 output logic policy_locked,policy_error,
 input logic  s_arvalid,
 output logic  s_arready,
 input logic [8-1:0] s_arid,
 input logic [52-1:0] s_araddr,
 input logic [10-1:0] s_arlen,
 input logic [2:0] s_arsize,
 input logic [1:0] s_arburst,
 output logic  s_rvalid,
 input logic  s_rready,
 output logic [8-1:0] s_rid,
 output logic [512-1:0] s_rdata,
 output logic [1:0] s_rresp,
 output logic  s_rlast,
 output logic  m_arvalid,
 input logic  m_arready,
 output logic [8-1:0] m_arid,
 output logic [52-1:0] m_araddr,
 output logic [10-1:0] m_arlen,
 output logic [2:0] m_arsize,
 output logic [1:0] m_arburst,
 input logic  m_rvalid,
 output logic  m_rready,
 input logic [8-1:0] m_rid,
 input logic [512-1:0] m_rdata,
 input logic [1:0] m_rresp,
 input logic  m_rlast,
 output logic mc_capture,
 output logic [511:0] mc_capture_data,
 output logic [63:0] mc_capture_strb,
 output logic [45:0] mc_capture_address,
 output logic [8:0] mc_capture_id,
 output logic mc_shared_ready
);
 logic actual_mc_awready,actual_mc_wready;
 ddr_mc_top_common_pkg::t_reqfifo_data mc_request;
 assign mc_capture=mc_request.write;
 assign mc_capture_data=mc_request.writedata;
 assign mc_capture_strb=mc_request.byteenable;
 assign mc_capture_address=mc_request.address;
 assign mc_capture_id=mc_request.wr_id;
 assign mc_shared_ready=actual_mc_awready;
 cxltee_native_mc_frontend_sim actual_mc_frontend(
 .clk(hdm_clk),.rst_n(hdm_rst_n),.mem_ready(m_awready&&m_wready),
 .awid(m_awid),.awaddr(m_awaddr),.awlen(m_awlen),.awsize(m_awsize),.awburst(m_awburst),
 .awvalid(m_awvalid),.awready(actual_mc_awready),.wdata(m_wdata),.wstrb(m_wstrb),
 .wlast(m_wlast),.wvalid(m_wvalid),.wready(actual_mc_wready),.req(mc_request));
logic  a_awvalid;
logic  a_awready;
logic [8-1:0] a_awid;
logic [52-1:0] a_awaddr;
logic [10-1:0] a_awlen;
logic [2:0] a_awsize;
logic [1:0] a_awburst;
logic [2:0] a_awprot;
logic [3:0] a_awqos;
logic [3:0] a_awcache;
logic [1:0] a_awlock;
logic [3:0] a_awregion;
logic [1-1:0] a_awuser;
logic  a_wvalid;
logic  a_wready;
logic [512-1:0] a_wdata;
logic [64-1:0] a_wstrb;
logic  a_wlast;
logic [1-1:0] a_wuser;
logic  a_bvalid;
logic  a_bready;
logic [8-1:0] a_bid;
logic [1:0] a_bresp;
logic [1-1:0] a_buser;
logic ingress_pending;
logic wd_valid,wd_grant,wd_deny,rd_valid,rd_grant,rd_deny,lock_w,lock_r,err_w,err_r;
assign policy_locked=lock_w&&lock_r;assign policy_error=err_w||err_r;
cxltee_iopmp policy_writes(.clk(hdm_clk),.rst_n(hdm_rst_n&&cfg_rst_n),
 .cfg_write(policy_cfg_write),.cfg_index(2'b0),.cfg_entry_enable(1'b1),.cfg_allow_read(1'b1),.cfg_allow_write(1'b1),
 .cfg_base(policy_base),.cfg_limit(policy_limit),.cfg_source_mask(policy_source_mask),.cfg_lock(policy_cfg_lock),
 .policy_locked(lock_w),.config_error(err_w),.bulk_data_enable(admission_enable),.keyed(authority_valid),
 .req_valid(s_awvalid&&s_awready),.req_write(1'b1),.req_source(host_source),
 .req_address({12'b0,s_awaddr}),.req_length_bytes((({22'b0,s_awlen}+32'd1)<<s_awsize)),.decision_valid(wd_valid),.grant(wd_grant),.deny(wd_deny));
cxltee_iopmp policy_reads(.clk(hdm_clk),.rst_n(hdm_rst_n&&cfg_rst_n),
 .cfg_write(policy_cfg_write),.cfg_index(2'b0),.cfg_entry_enable(1'b1),.cfg_allow_read(1'b1),.cfg_allow_write(1'b1),
 .cfg_base(policy_base),.cfg_limit(policy_limit),.cfg_source_mask(policy_source_mask),.cfg_lock(policy_cfg_lock),
 .policy_locked(lock_r),.config_error(err_r),.bulk_data_enable(admission_enable),.keyed(authority_valid),
 .req_valid(s_arvalid&&s_arready),.req_write(1'b0),.req_source(host_source),
 .req_address({12'b0,s_araddr}),.req_length_bytes((({22'b0,s_arlen}+32'd1)<<s_arsize)),.decision_valid(rd_valid),.grant(rd_grant),.deny(rd_deny));
cxltee_axi_admission_gate admission(
.clk(hdm_clk),
.rst_n(hdm_rst_n&&cfg_rst_n),
.write_decision_valid(wd_valid),
.write_decision_grant(wd_grant),
.read_decision_valid(rd_valid),
.read_decision_grant(rd_grant),
.s_awvalid(s_awvalid),
.s_awready(s_awready),
.s_awid(s_awid),
.s_awaddr(s_awaddr),
.s_awlen(s_awlen),
.s_awsize(s_awsize),
.s_awburst(s_awburst),
.s_awprot('0),
.s_awqos('0),
.s_awcache('0),
.s_awlock('0),
.s_awregion('0),
.s_awuser('0),
.s_wvalid(s_wvalid),
.s_wready(s_wready),
.s_wdata(s_wdata),
.s_wstrb(s_wstrb),
.s_wlast(s_wlast),
.s_wuser('0),
.s_bvalid(s_bvalid),
.s_bready(s_bready),
.s_bid(s_bid),
.s_bresp(s_bresp),
.s_buser(),
.s_arvalid(s_arvalid),
.s_arready(s_arready),
.s_arid(s_arid),
.s_araddr(s_araddr),
.s_arlen(s_arlen),
.s_arsize(s_arsize),
.s_arburst(s_arburst),
.s_arprot('0),
.s_arqos('0),
.s_arcache('0),
.s_arlock('0),
.s_arregion('0),
.s_aruser('0),
.s_rvalid(s_rvalid),
.s_rready(s_rready),
.s_rid(s_rid),
.s_rdata(s_rdata),
.s_rresp(s_rresp),
.s_rlast(s_rlast),
.s_ruser(),
.m_awvalid(a_awvalid),
.m_awready(a_awready),
.m_awid(a_awid),
.m_awaddr(a_awaddr),
.m_awlen(a_awlen),
.m_awsize(a_awsize),
.m_awburst(a_awburst),
.m_awprot(a_awprot),
.m_awqos(a_awqos),
.m_awcache(a_awcache),
.m_awlock(a_awlock),
.m_awregion(a_awregion),
.m_awuser(a_awuser),
.m_wvalid(a_wvalid),
.m_wready(a_wready),
.m_wdata(a_wdata),
.m_wstrb(a_wstrb),
.m_wlast(a_wlast),
.m_wuser(a_wuser),
.m_bvalid(a_bvalid),
.m_bready(a_bready),
.m_bid(a_bid),
.m_bresp(a_bresp),
.m_buser('0),
.m_arvalid(m_arvalid),
.m_arready(m_arready),
.m_arid(m_arid),
.m_araddr(m_araddr),
.m_arlen(m_arlen),
.m_arsize(m_arsize),
.m_arburst(m_arburst),
.m_arprot(),
.m_arqos(),
.m_arcache(),
.m_arlock(),
.m_arregion(),
.m_aruser(),
.m_rvalid(m_rvalid),
.m_rready(m_rready),
.m_rid(m_rid),
.m_rdata(m_rdata),
.m_rresp(m_rresp),
.m_rlast(m_rlast),
.m_ruser('0),
.write_busy(ingress_pending),
.read_busy()
);
cxltee_native_hdm_endpoint endpoint(
.transport_busy(1'b0),.ingress_record_abort(1'b0),
.ingress_context_active(),.ingress_context_addr(),
.cfg_clk(cfg_clk),
.cfg_rst_n(cfg_rst_n),
.hdm_clk(hdm_clk),
.hdm_rst_n(hdm_rst_n),
.external_revoke(external_revoke),
.admission_enable(admission_enable),
.ingress_write_pending(ingress_pending),
.cfg_write(cfg_write),
.cfg_read(cfg_read),
.cfg_address(cfg_address),
.cfg_writedata(cfg_writedata),
.cfg_byteenable(cfg_byteenable),
.cfg_ready(cfg_ready),
.cfg_readdata(cfg_readdata),
.s_awid(a_awid),
.s_awaddr(a_awaddr),
.s_awlen(a_awlen),
.s_awsize(a_awsize),
.s_awburst(a_awburst),
.s_awvalid(a_awvalid),
.s_awready(a_awready),
.s_wdata(a_wdata),
.s_wstrb(a_wstrb),
.s_wlast(a_wlast),
.s_wvalid(a_wvalid),
.s_wready(a_wready),
.s_bid(a_bid),
.s_bresp(a_bresp),
.s_bvalid(a_bvalid),
.s_bready(a_bready),
.m_awid(m_awid),
.m_awaddr(m_awaddr),
.m_awlen(m_awlen),
.m_awsize(m_awsize),
.m_awburst(m_awburst),
.m_awvalid(m_awvalid),
.m_awready(actual_mc_awready),
.m_wdata(m_wdata),
.m_wstrb(m_wstrb),
.m_wlast(m_wlast),
.m_wvalid(m_wvalid),
.m_wready(actual_mc_wready),
.m_bid(m_bid),
.m_bresp(m_bresp),
.m_bvalid(m_bvalid),
.m_bready(m_bready),
.authority_valid(authority_valid),
.publication_valid(publication_valid),
.publication_reservation_id(publication_reservation_id),
.busy(busy),
.cleanup_done(cleanup_done),
.quarantined(quarantined),
.error_status(error_status),
.k1_authenticated(k1_authenticated)
);
endmodule
