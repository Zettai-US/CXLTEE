// Public synthetic composed simulation. Real admission/IOPMP, native crypto,
// collector/router and two unmodified MC request frontends. Backend responses,
// physical storage, host and provider policy bootstrap are simulation models.
module cxltee_native_two_channel_board_sim_top(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic cfg_write,cfg_read,
 input logic [11:0] cfg_address,
 input logic [31:0] cfg_writedata,
 input logic [3:0] cfg_byteenable,
 output logic cfg_ready,
 output logic [31:0] cfg_readdata,
 input logic [7:0] s_awid [0:1],
 input logic [51:0] s_awaddr [0:1],
 input logic [9:0] s_awlen [0:1],
 input logic [2:0] s_awsize [0:1],
 input logic [1:0] s_awburst [0:1],
 input logic s_awvalid [0:1],
 output logic s_awready [0:1],
 input logic [511:0] s_wdata [0:1],
 input logic [63:0] s_wstrb [0:1],
 input logic s_wlast [0:1],
 input logic s_wvalid [0:1],
 output logic s_wready [0:1],
 output logic [7:0] s_bid [0:1],
 output logic [1:0] s_bresp [0:1],
 output logic s_bvalid [0:1],
 input logic s_bready [0:1],
 input logic [7:0] s_arid [0:1],
 input logic [51:0] s_araddr [0:1],
 input logic [9:0] s_arlen [0:1],
 input logic [2:0] s_arsize [0:1],
 input logic [1:0] s_arburst [0:1],
 input logic s_arvalid [0:1],
 output logic s_arready [0:1],
 output logic [7:0] s_rid [0:1],
 output logic [511:0] s_rdata [0:1],
 output logic [1:0] s_rresp [0:1],
 output logic s_rlast [0:1],
 output logic s_rvalid [0:1],
 input logic s_rready [0:1],
 input logic [3:0] host_source [0:1],
 input logic policy_cfg_write,policy_cfg_lock,
 input logic [63:0] policy_base,policy_limit,
 input logic [15:0] policy_source_mask,
 output logic policy_locked,policy_error,
 input logic mem_ready [0:1],
 input logic m_bvalid [0:1],
 input logic [7:0] m_bid [0:1],
 input logic [1:0] m_bresp [0:1],
 output logic m_bready [0:1],
 input logic m_rvalid [0:1],
 input logic [7:0] m_rid [0:1],
 input logic [511:0] m_rdata [0:1],
 input logic [1:0] m_rresp [0:1],
 input logic m_rlast [0:1],
 output logic m_rready [0:1],
 output logic mc_capture_write [0:1],
 output logic mc_capture_read [0:1],
 output logic mc_capture_partial [0:1],
 output logic [45:0] mc_capture_address [0:1],
 output logic [511:0] mc_capture_data [0:1],
 output logic [63:0] mc_capture_strb [0:1],
 output logic [8:0] mc_capture_wr_id [0:1],
 output logic [8:0] mc_capture_rd_id [0:1],
 output logic admitted_read [0:1],
 output logic native_write_accept,
 output logic mc_offer_collision [0:1],mc_offer_stalled [0:1],
 output logic authority_valid,publication_valid,busy,cleanup_done,quarantined,k1_authenticated,router_protocol_error,
 output logic [63:0] publication_reservation_id,
 output logic [7:0] error_status
);
logic [1:0] [7:0] a_awid_p;
logic [1:0] [51:0] a_awaddr_p;
logic [1:0] [9:0] a_awlen_p;
logic [1:0] [2:0] a_awsize_p;
logic [1:0] [1:0] a_awburst_p;
logic [1:0] a_awvalid_p;
logic [1:0] a_awready_p;
logic [1:0] [511:0] a_wdata_p;
logic [1:0] [63:0] a_wstrb_p;
logic [1:0] a_wlast_p;
logic [1:0] a_wvalid_p;
logic [1:0] a_wready_p;
logic [1:0] [7:0] a_bid_p;
logic [1:0] [1:0] a_bresp_p;
logic [1:0] a_bvalid_p;
logic [1:0] a_bready_p;
logic [1:0] [7:0] r_arid_p;
logic [1:0] [51:0] r_araddr_p;
logic [1:0] [9:0] r_arlen_p;
logic [1:0] [2:0] r_arsize_p;
logic [1:0] [1:0] r_arburst_p;
logic [1:0] r_arvalid_p;
logic [1:0] r_arready_p;
logic [1:0] [7:0] r_rid_p;
logic [1:0] [511:0] r_rdata_p;
logic [1:0] [1:0] r_rresp_p;
logic [1:0] r_rlast_p;
logic [1:0] r_rvalid_p;
logic [1:0] r_rready_p;
logic [1:0] [7:0] m_awid_p;
logic [1:0] [51:0] m_awaddr_p;
logic [1:0] [9:0] m_awlen_p;
logic [1:0] [2:0] m_awsize_p;
logic [1:0] [1:0] m_awburst_p;
logic [1:0] m_awvalid_p;
logic [1:0] m_awready_p;
logic [1:0] [511:0] m_wdata_p;
logic [1:0] [63:0] m_wstrb_p;
logic [1:0] m_wlast_p;
logic [1:0] m_wvalid_p;
logic [1:0] m_wready_p;
logic [1:0] [7:0] m_bid_p;
logic [1:0] [1:0] m_bresp_p;
logic [1:0] m_bvalid_p;
logic [1:0] m_bready_p;
logic [1:0] [7:0] m_arid_p;
logic [1:0] [51:0] m_araddr_p;
logic [1:0] [9:0] m_arlen_p;
logic [1:0] [2:0] m_arsize_p;
logic [1:0] [1:0] m_arburst_p;
logic [1:0] m_arvalid_p;
logic [1:0] m_arready_p;
logic [1:0] [7:0] m_rid_p;
logic [1:0] [511:0] m_rdata_p;
logic [1:0] [1:0] m_rresp_p;
logic [1:0] m_rlast_p;
logic [1:0] m_rvalid_p;
logic [1:0] m_rready_p;
logic [1:0] [2:0] r_arprot_p;
logic [1:0] [3:0] r_arqos_p;
logic [1:0] [3:0] r_arcache_p;
logic [1:0] [1:0] r_arlock_p;
logic [1:0] [3:0] r_arregion_p;
logic [1:0] r_aruser_p;
logic [1:0] r_ruser_p;
logic [1:0] [2:0] m_arprot_p;
logic [1:0] [3:0] m_arqos_p;
logic [1:0] [3:0] m_arcache_p;
logic [1:0] [1:0] m_arlock_p;
logic [1:0] [3:0] m_arregion_p;
logic [1:0] m_aruser_p;
logic [1:0] m_ruser_p;
logic [7:0] n_awid;
logic [51:0] n_awaddr;
logic [9:0] n_awlen;
logic [2:0] n_awsize;
logic [1:0] n_awburst;
logic n_awvalid;
logic n_awready;
logic [511:0] n_wdata;
logic [63:0] n_wstrb;
logic n_wlast;
logic n_wvalid;
logic n_wready;
logic [7:0] n_bid;
logic [1:0] n_bresp;
logic n_bvalid;
logic n_bready;
logic [1:0] gate_wbusy,gate_rbusy,lock_w,lock_r,err_w,err_r;
logic ep_busy,ep_cleanup,ep_authority,router_busy;
wire close_native=external_revoke||router_protocol_error;
assign authority_valid=ep_authority&&!close_native;
assign busy=ep_busy||router_busy||(|gate_wbusy)||(|gate_rbusy);
assign cleanup_done=ep_cleanup&&!router_busy&&!(|gate_wbusy)&&!(|gate_rbusy);
assign policy_locked=(&lock_w)&&(&lock_r);
assign policy_error=(|err_w)||(|err_r);
assign native_write_accept=n_awvalid&&n_awready;
for(genvar c=0;c<2;c++) begin: channel
logic wd_valid,wd_grant,wd_deny,rd_valid,rd_grant,rd_deny;
assign admitted_read[c]=r_arvalid_p[c]&&r_arready_p[c];
// Collision is retained arbitration custody; upstream offers may already be accepted.
// C++ overlaps this same-port ownership with mc_offer_stalled below.
assign mc_offer_collision[c]=router.write_offer_owned&&(router.write_channel==1'(c))&&router.read_offer_owned[c];
assign mc_offer_stalled[c]=(m_awvalid_p[c]&&!m_awready_p[c])||(m_arvalid_p[c]&&!m_arready_p[c]);
cxltee_iopmp policy_writes(.clk(hdm_clk),.rst_n(hdm_rst_n&&cfg_rst_n),
 .cfg_write(policy_cfg_write),.cfg_index(2'b0),.cfg_entry_enable(1'b1),.cfg_allow_read(1'b1),.cfg_allow_write(1'b1),
 .cfg_base(policy_base),.cfg_limit(policy_limit),.cfg_source_mask(policy_source_mask),.cfg_lock(policy_cfg_lock),
 .policy_locked(lock_w[c]),.config_error(err_w[c]),.bulk_data_enable(admission_enable),.keyed(authority_valid),
 .req_valid(s_awvalid[c]&&s_awready[c]),.req_write(1'b1),.req_source(host_source[c]),
 .req_address({12'b0,s_awaddr[c]}),.req_length_bytes((({22'b0,s_awlen[c]}+32'd1)<<s_awsize[c])),.decision_valid(wd_valid),.grant(wd_grant),.deny(wd_deny));
cxltee_iopmp policy_reads(.clk(hdm_clk),.rst_n(hdm_rst_n&&cfg_rst_n),
 .cfg_write(policy_cfg_write),.cfg_index(2'b0),.cfg_entry_enable(1'b1),.cfg_allow_read(1'b1),.cfg_allow_write(1'b1),
 .cfg_base(policy_base),.cfg_limit(policy_limit),.cfg_source_mask(policy_source_mask),.cfg_lock(policy_cfg_lock),
 .policy_locked(lock_r[c]),.config_error(err_r[c]),.bulk_data_enable(admission_enable),.keyed(authority_valid),
 .req_valid(s_arvalid[c]&&s_arready[c]),.req_write(1'b0),.req_source(host_source[c]),
 .req_address({12'b0,s_araddr[c]}),.req_length_bytes((({22'b0,s_arlen[c]}+32'd1)<<s_arsize[c])),.decision_valid(rd_valid),.grant(rd_grant),.deny(rd_deny));
cxltee_axi_admission_gate admission(
.clk(hdm_clk),
.rst_n(hdm_rst_n&&cfg_rst_n),
.write_decision_valid(wd_valid),
.write_decision_grant(wd_grant),
.read_decision_valid(rd_valid),
.read_decision_grant(rd_grant),
.s_awvalid(s_awvalid[c]),
.s_awready(s_awready[c]),
.s_awid(s_awid[c]),
.s_awaddr(s_awaddr[c]),
.s_awlen(s_awlen[c]),
.s_awsize(s_awsize[c]),
.s_awburst(s_awburst[c]),
.s_awprot('0),
.s_awqos('0),
.s_awcache('0),
.s_awlock('0),
.s_awregion('0),
.s_awuser('0),
.s_wvalid(s_wvalid[c]),
.s_wready(s_wready[c]),
.s_wdata(s_wdata[c]),
.s_wstrb(s_wstrb[c]),
.s_wlast(s_wlast[c]),
.s_wuser('0),
.s_bvalid(s_bvalid[c]),
.s_bready(s_bready[c]),
.s_bid(s_bid[c]),
.s_bresp(s_bresp[c]),
.s_buser(),
.s_arvalid(s_arvalid[c]),
.s_arready(s_arready[c]),
.s_arid(s_arid[c]),
.s_araddr(s_araddr[c]),
.s_arlen(s_arlen[c]),
.s_arsize(s_arsize[c]),
.s_arburst(s_arburst[c]),
.s_arprot('0),
.s_arqos('0),
.s_arcache('0),
.s_arlock('0),
.s_arregion('0),
.s_aruser('0),
.s_rvalid(s_rvalid[c]),
.s_rready(s_rready[c]),
.s_rid(s_rid[c]),
.s_rdata(s_rdata[c]),
.s_rresp(s_rresp[c]),
.s_rlast(s_rlast[c]),
.s_ruser(),
.m_awvalid(a_awvalid_p[c]),
.m_awready(a_awready_p[c]),
.m_awid(a_awid_p[c]),
.m_awaddr(a_awaddr_p[c]),
.m_awlen(a_awlen_p[c]),
.m_awsize(a_awsize_p[c]),
.m_awburst(a_awburst_p[c]),
.m_awprot(),
.m_awqos(),
.m_awcache(),
.m_awlock(),
.m_awregion(),
.m_awuser(),
.m_wvalid(a_wvalid_p[c]),
.m_wready(a_wready_p[c]),
.m_wdata(a_wdata_p[c]),
.m_wstrb(a_wstrb_p[c]),
.m_wlast(a_wlast_p[c]),
.m_wuser(),
.m_bvalid(a_bvalid_p[c]),
.m_bready(a_bready_p[c]),
.m_bid(a_bid_p[c]),
.m_bresp(a_bresp_p[c]),
.m_buser('0),
.m_arvalid(r_arvalid_p[c]),
.m_arready(r_arready_p[c]),
.m_arid(r_arid_p[c]),
.m_araddr(r_araddr_p[c]),
.m_arlen(r_arlen_p[c]),
.m_arsize(r_arsize_p[c]),
.m_arburst(r_arburst_p[c]),
.m_arprot(r_arprot_p[c]),
.m_arqos(r_arqos_p[c]),
.m_arcache(r_arcache_p[c]),
.m_arlock(r_arlock_p[c]),
.m_arregion(r_arregion_p[c]),
.m_aruser(r_aruser_p[c]),
.m_rvalid(r_rvalid_p[c]),
.m_rready(r_rready_p[c]),
.m_rid(r_rid_p[c]),
.m_rdata(r_rdata_p[c]),
.m_rresp(r_rresp_p[c]),
.m_rlast(r_rlast_p[c]),
.m_ruser(r_ruser_p[c]),
.write_busy(gate_wbusy[c]),
.read_busy(gate_rbusy[c])
);
ddr_mc_top_common_pkg::t_reqfifo_data req;
assign mc_capture_write[c]=req.write;
assign mc_capture_read[c]=req.read;
assign mc_capture_partial[c]=req.partial_write;
assign mc_capture_address[c]=req.address;
assign mc_capture_data[c]=req.writedata;
assign mc_capture_strb[c]=req.byteenable;
assign mc_capture_wr_id[c]=req.wr_id;
assign mc_capture_rd_id[c]=req.rd_id;
assign m_bvalid_p[c]=m_bvalid[c];
assign m_bid_p[c]=m_bid[c];
assign m_bresp_p[c]=m_bresp[c];
assign m_rvalid_p[c]=m_rvalid[c];
assign m_rid_p[c]=m_rid[c];
assign m_rdata_p[c]=m_rdata[c];
assign m_rresp_p[c]=m_rresp[c];
assign m_rlast_p[c]=m_rlast[c];
assign m_bready[c]=m_bready_p[c];
assign m_rready[c]=m_rready_p[c];
assign m_ruser_p[c]='0;
mc_single_chan_ip2hdm_axi_req_chans actual_mc_frontend(
.ipclk(hdm_clk),.ipresetn(hdm_rst_n),.i_mem_cntrl_ready_post_ram_init_ipclk(mem_ready[c]),
.i_cdc_reqfifo_full_ipclk(1'b0),.i_cdc_reqfifo_empty_ipclk(1'b1),.i_cdc_reqfifo_fill_level_ipclk(6'b0),
.o_ip2reqfifo_new_req_ipclk(req),
.ip2hdm_aximm_awid(m_awid_p[c]),
.ip2hdm_aximm_awaddr(m_awaddr_p[c]),
.ip2hdm_aximm_awlen(m_awlen_p[c]),
.ip2hdm_aximm_awsize(m_awsize_p[c]),
.ip2hdm_aximm_awburst(m_awburst_p[c]),
.ip2hdm_aximm_awvalid(m_awvalid_p[c]),
.hdm2ip_aximm_awready(m_awready_p[c]),
.ip2hdm_aximm_wdata(m_wdata_p[c]),
.ip2hdm_aximm_wstrb(m_wstrb_p[c]),
.ip2hdm_aximm_wlast(m_wlast_p[c]),
.ip2hdm_aximm_wvalid(m_wvalid_p[c]),
.hdm2ip_aximm_wready(m_wready_p[c]),
.ip2hdm_aximm_arid(m_arid_p[c]),
.ip2hdm_aximm_araddr(m_araddr_p[c]),
.ip2hdm_aximm_arlen(m_arlen_p[c]),
.ip2hdm_aximm_arsize(m_arsize_p[c]),
.ip2hdm_aximm_arburst(m_arburst_p[c]),
.ip2hdm_aximm_arvalid(m_arvalid_p[c]),
.hdm2ip_aximm_arready(m_arready_p[c]),
.ip2hdm_aximm_awregion('0),
.ip2hdm_aximm_awuser('0),
.ip2hdm_aximm_awprot('0),
.ip2hdm_aximm_awqos('0),
.ip2hdm_aximm_awcache('0),
.ip2hdm_aximm_awlock('0),
.ip2hdm_aximm_wuser('0),
.ip2hdm_aximm_arregion(m_arregion_p[c]),
.ip2hdm_aximm_aruser(m_aruser_p[c]),
.ip2hdm_aximm_arprot(m_arprot_p[c]),
.ip2hdm_aximm_arqos(m_arqos_p[c]),
.ip2hdm_aximm_arcache(m_arcache_p[c]),
.ip2hdm_aximm_arlock(m_arlock_p[c]));
end
cxltee_native_striped_hdm_endpoint endpoint(
.cfg_clk(cfg_clk),
.cfg_rst_n(cfg_rst_n),
.hdm_clk(hdm_clk),
.hdm_rst_n(hdm_rst_n),
.external_revoke(close_native),
.admission_enable(admission_enable),
.ingress_write_pending(gate_wbusy),
.transport_busy(router_busy||(|gate_rbusy)),
.cfg_write(cfg_write),
.cfg_read(cfg_read),
.cfg_address(cfg_address),
.cfg_writedata(cfg_writedata),
.cfg_byteenable(cfg_byteenable),
.cfg_ready(cfg_ready),
.cfg_readdata(cfg_readdata),
.s_awid(a_awid_p),
.s_awaddr(a_awaddr_p),
.s_awlen(a_awlen_p),
.s_awsize(a_awsize_p),
.s_awburst(a_awburst_p),
.s_awvalid(a_awvalid_p),
.s_awready(a_awready_p),
.s_wdata(a_wdata_p),
.s_wstrb(a_wstrb_p),
.s_wlast(a_wlast_p),
.s_wvalid(a_wvalid_p),
.s_wready(a_wready_p),
.s_bid(a_bid_p),
.s_bresp(a_bresp_p),
.s_bvalid(a_bvalid_p),
.s_bready(a_bready_p),
.m_awid(n_awid),
.m_awaddr(n_awaddr),
.m_awlen(n_awlen),
.m_awsize(n_awsize),
.m_awburst(n_awburst),
.m_awvalid(n_awvalid),
.m_awready(n_awready),
.m_wdata(n_wdata),
.m_wstrb(n_wstrb),
.m_wlast(n_wlast),
.m_wvalid(n_wvalid),
.m_wready(n_wready),
.m_bid(n_bid),
.m_bresp(n_bresp),
.m_bvalid(n_bvalid),
.m_bready(n_bready),
.authority_valid(ep_authority),
.publication_valid(publication_valid),
.publication_reservation_id(publication_reservation_id),
.busy(ep_busy),
.cleanup_done(ep_cleanup),
.quarantined(quarantined),
.error_status(error_status),
.k1_authenticated(k1_authenticated)
);
cxltee_native_two_channel_mc router(
.clk(hdm_clk),
.rst_n(hdm_rst_n),
.busy(router_busy),
.protocol_error(router_protocol_error),
.s_awid(n_awid),
.m_awid(m_awid_p),
.s_awaddr(n_awaddr),
.m_awaddr(m_awaddr_p),
.s_awlen(n_awlen),
.m_awlen(m_awlen_p),
.s_awsize(n_awsize),
.m_awsize(m_awsize_p),
.s_awburst(n_awburst),
.m_awburst(m_awburst_p),
.s_awvalid(n_awvalid),
.m_awvalid(m_awvalid_p),
.s_awready(n_awready),
.m_awready(m_awready_p),
.s_wdata(n_wdata),
.m_wdata(m_wdata_p),
.s_wstrb(n_wstrb),
.m_wstrb(m_wstrb_p),
.s_wlast(n_wlast),
.m_wlast(m_wlast_p),
.s_wvalid(n_wvalid),
.m_wvalid(m_wvalid_p),
.s_wready(n_wready),
.m_wready(m_wready_p),
.s_bid(n_bid),
.m_bid(m_bid_p),
.s_bresp(n_bresp),
.m_bresp(m_bresp_p),
.s_bvalid(n_bvalid),
.m_bvalid(m_bvalid_p),
.s_bready(n_bready),
.m_bready(m_bready_p),
.r_arid(r_arid_p),
.m_arid(m_arid_p),
.r_araddr(r_araddr_p),
.m_araddr(m_araddr_p),
.r_arlen(r_arlen_p),
.m_arlen(m_arlen_p),
.r_arsize(r_arsize_p),
.m_arsize(m_arsize_p),
.r_arburst(r_arburst_p),
.m_arburst(m_arburst_p),
.r_arvalid(r_arvalid_p),
.m_arvalid(m_arvalid_p),
.r_arready(r_arready_p),
.m_arready(m_arready_p),
.r_rid(r_rid_p),
.m_rid(m_rid_p),
.r_rdata(r_rdata_p),
.m_rdata(m_rdata_p),
.r_rresp(r_rresp_p),
.m_rresp(m_rresp_p),
.r_rlast(r_rlast_p),
.m_rlast(m_rlast_p),
.r_rvalid(r_rvalid_p),
.m_rvalid(m_rvalid_p),
.r_rready(r_rready_p),
.m_rready(m_rready_p),
.r_arprot(r_arprot_p),
.m_arprot(m_arprot_p),
.r_arqos(r_arqos_p),
.m_arqos(m_arqos_p),
.r_arcache(r_arcache_p),
.m_arcache(m_arcache_p),
.r_arlock(r_arlock_p),
.m_arlock(m_arlock_p),
.r_arregion(r_arregion_p),
.m_arregion(m_arregion_p),
.r_aruser(r_aruser_p),
.m_aruser(m_aruser_p),
.r_ruser(r_ruser_p),
.m_ruser(m_ruser_p));
endmodule
