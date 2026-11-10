// NEGATIVE CONTROL only: scalar ordered ingress assumption.
module cxltee_native_striped_hdm_endpoint #(
 parameter logic [63:0] HDM_BASE=0, HDM_BYTES=64'h400000000
)(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic native_ce,
 input logic [1:0] ingress_write_pending,input logic transport_busy,
 input logic cfg_write,cfg_read,input logic [11:0] cfg_address,
 input logic [31:0] cfg_writedata,input logic [3:0] cfg_byteenable,
 output logic cfg_ready,output logic [31:0] cfg_readdata,
 input logic [1:0][7:0] s_awid,input logic [1:0][51:0] s_awaddr,input logic [1:0][9:0] s_awlen,
 input logic [1:0][2:0] s_awsize,input logic [1:0][1:0] s_awburst,input logic [1:0] s_awvalid,output logic [1:0] s_awready,
 input logic [1:0][511:0] s_wdata,input logic [1:0][63:0] s_wstrb,input logic [1:0] s_wlast,s_wvalid,output logic [1:0] s_wready,
 output logic [1:0][7:0] s_bid,output logic [1:0][1:0] s_bresp,output logic [1:0] s_bvalid,input logic [1:0] s_bready,
 output logic [7:0] m_awid,output logic [51:0] m_awaddr,output logic [9:0] m_awlen,
 output logic [2:0] m_awsize,output logic [1:0] m_awburst,output logic m_awvalid,input logic m_awready,
 output logic [511:0] m_wdata,output logic [63:0] m_wstrb,output logic m_wlast,m_wvalid,input logic m_wready,
 input logic [7:0] m_bid,input logic [1:0] m_bresp,input logic m_bvalid,output logic m_bready,
 output logic authority_valid,publication_valid,output logic [63:0] publication_reservation_id,
 output logic busy,cleanup_done,quarantined,output logic [7:0] error_status,output logic k1_authenticated
);
 logic [2:0] replay_state=0;logic [6:0] replay_index=0;logic [511:0] encrypted_lines[0:67];wire context_active=ctx;
 wire sel=s_awvalid[1]||s_wvalid[1]||s_bready[1];wire ar,wr,bv;wire [7:0] bi;wire [1:0] br;wire ctx;wire [51:0] addr;
 assign s_awready=sel?{ar,1'b0}:{1'b0,ar};assign s_wready=sel?{wr,1'b0}:{1'b0,wr};
 assign s_bvalid=sel?{bv,1'b0}:{1'b0,bv};assign s_bid={bi,bi};assign s_bresp={br,br};
 cxltee_native_hdm_endpoint scalar(.cfg_clk,.cfg_rst_n,.hdm_clk,.hdm_rst_n,.external_revoke,.admission_enable,
 .native_ce(native_ce),
 .transport_busy,.ingress_record_abort(1'b0),.ingress_write_pending(|ingress_write_pending),.ingress_context_active(ctx),.ingress_context_addr(addr),
 .cfg_write,.cfg_read,.cfg_address,.cfg_writedata,.cfg_byteenable,.cfg_ready,.cfg_readdata,
 .s_awid(s_awid[sel]),.s_awaddr(s_awaddr[sel]),.s_awlen(s_awlen[sel]),.s_awsize(s_awsize[sel]),.s_awburst(s_awburst[sel]),.s_awvalid(s_awvalid[sel]),.s_awready(ar),
 .s_wdata(s_wdata[sel]),.s_wstrb(s_wstrb[sel]),.s_wlast(s_wlast[sel]),.s_wvalid(s_wvalid[sel]),.s_wready(wr),.s_bid(bi),.s_bresp(br),.s_bvalid(bv),.s_bready(s_bready[sel]),
 .m_awid,.m_awaddr,.m_awlen,.m_awsize,.m_awburst,.m_awvalid,.m_awready,.m_wdata,.m_wstrb,.m_wlast,.m_wvalid,.m_wready,.m_bid,.m_bresp,.m_bvalid,.m_bready,
 .authority_valid,.publication_valid,.publication_reservation_id,.busy,.cleanup_done,.quarantined,.error_status,.k1_authenticated);
endmodule
