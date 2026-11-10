// Native endpoint to the board MC's COUPLED single-beat request interface.
// The vendor MC captures AW, WDATA and WSTRB together on AWVALID && AWREADY;
// it ignores WVALID and ties AWREADY/WREADY to the same ready signal. This
// downstream interface is not a general independent-channel AXI slave.
// Fixed board widths: 52 address, 8 ID, 10 AWLEN, 512 data, 64 byte enables.
// Other native endpoint sidebands are fixed zero at the board boundary.
// No lifecycle reset/flush: accepted halves and B obligations survive revoke.
// Hard reset requires the owner to quiesce all external DMA/responses first.
`timescale 1ns/1ps
module cxltee_native_mc_write_adapter(
 input logic clk,rst_n,
 input logic [7:0] s_awid,input logic [51:0] s_awaddr,input logic [9:0] s_awlen,
 input logic [2:0] s_awsize,input logic [1:0] s_awburst,input logic s_awvalid,output logic s_awready,
 input logic [511:0] s_wdata,input logic [63:0] s_wstrb,input logic s_wlast,s_wvalid,output logic s_wready,
 output logic [7:0] s_bid,output logic [1:0] s_bresp,output logic s_bvalid,input logic s_bready,
 output logic [7:0] m_awid,output logic [51:0] m_awaddr,output logic [9:0] m_awlen,
 output logic [2:0] m_awsize,output logic [1:0] m_awburst,output logic m_awvalid,input logic m_awready,
 output logic [511:0] m_wdata,output logic [63:0] m_wstrb,output logic m_wlast,m_wvalid,input logic m_wready,
 input logic [7:0] m_bid,input logic [1:0] m_bresp,input logic m_bvalid,output logic m_bready,
 output logic busy
);
 logic have_aw,have_w,await_b;
 assign s_awready=rst_n&&!have_aw&&!await_b;
 assign s_wready=rst_n&&!have_w&&!await_b;
 assign m_awvalid=rst_n&&have_aw&&have_w&&!await_b;
 assign m_wvalid=m_awvalid;
 // Only the genuine MC response can release the transaction and its storage.
 // The downstream B owner must retain ID/response/valid until BREADY.
 assign s_bid=m_bid;
 assign s_bresp=m_bresp;
 assign s_bvalid=rst_n&&await_b&&m_bvalid;
 assign m_bready=rst_n&&await_b&&s_bready;
 assign busy=have_aw||have_w||await_b;
 always_ff @(posedge clk)begin
  if(!rst_n)begin
   have_aw<=0;have_w<=0;await_b<=0;
   m_awid<=0;m_awaddr<=0;m_awlen<=0;m_awsize<=0;m_awburst<=0;
   m_wdata<=0;m_wstrb<=0;m_wlast<=0;
  end else begin
   if(s_awvalid&&s_awready)begin
    have_aw<=1;m_awid<=s_awid;m_awaddr<=s_awaddr;m_awlen<=s_awlen;
    m_awsize<=s_awsize;m_awburst<=s_awburst;
   end
   if(s_wvalid&&s_wready)begin
    have_w<=1;m_wdata<=s_wdata;m_wstrb<=s_wstrb;m_wlast<=s_wlast;
   end
   if(m_awvalid&&m_awready)await_b<=1;
   if(s_bvalid&&s_bready)begin
    have_aw<=0;have_w<=0;await_b<=0;
    m_awid<=0;m_awaddr<=0;m_awlen<=0;m_awsize<=0;m_awburst<=0;
    m_wdata<=0;m_wstrb<=0;m_wlast<=0;
   end
  end
 end
`ifndef SYNTHESIS
 // A fake independent-channel responder must fail loudly in simulation.
 always @(posedge clk)if(rst_n)begin
  if(m_awvalid)begin
   assert(m_awready==m_wready)else $fatal(1,"NATIVE_MC_SHARED_READY_CONTRACT");
   assert(m_awlen==0&&m_awsize==6&&m_awburst==1&&m_wlast)
     else $fatal(1,"NATIVE_MC_SINGLE_BEAT_CONTRACT");
  end
 end
 assert property(@(posedge clk) disable iff(!rst_n)
  m_awvalid&&!m_awready |=> m_awvalid&&$stable({m_awid,m_awaddr,m_awlen,m_awsize,m_awburst,m_wdata,m_wstrb,m_wlast}));
 assert property(@(posedge clk) disable iff(!rst_n)
  s_bvalid&&!s_bready |=> s_bvalid&&$stable({s_bid,s_bresp}));
`endif
endmodule
