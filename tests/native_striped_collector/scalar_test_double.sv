// PROTOCOL UNIT TEST DOUBLE ONLY: no real crypto or board-control proof.
module cxltee_native_hdm_endpoint #(
 parameter logic [63:0] HDM_BASE=0, HDM_BYTES=64'h400000000
)(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic native_ce,
 input logic ingress_write_pending, transport_busy, ingress_record_abort,
 output logic ingress_context_active,output logic [51:0] ingress_context_addr,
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
 output logic busy,cleanup_done,quarantined,output logic [7:0] error_status,output logic k1_authenticated
);
 // Deliberately public test double: context address 0x1000, payload line i+1.
 integer count=0,delay_count=0;logic wait_w=0,finishing=0,failed=0,record_done=0;logic [51:0] captured_addr;
 assign ingress_context_addr=52'h1000;
 assign authority_valid=!external_revoke&&hdm_rst_n;
 assign cfg_ready=1;assign cfg_readdata=0;
 assign s_awready=native_ce&&ingress_context_active&&!wait_w&&!s_bvalid&&!finishing;
 assign s_wready=native_ce&&wait_w;
 assign busy=ingress_context_active||transport_busy;assign cleanup_done=!busy;
 assign quarantined=0;assign k1_authenticated=publication_valid;
 assign m_awid=0;assign m_awaddr=0;assign m_awlen=0;assign m_awsize=6;assign m_awburst=1;assign m_awvalid=0;
 assign m_wdata=0;assign m_wstrb=0;assign m_wlast=1;assign m_wvalid=0;assign m_bready=0;
 always @(posedge hdm_clk or negedge hdm_rst_n)begin
  if(!hdm_rst_n)begin ingress_context_active<=0;s_bvalid<=0;s_bid<=0;s_bresp<=0;publication_valid<=0;publication_reservation_id<=1;error_status<=0;wait_w<=0;finishing<=0;failed<=0;record_done<=0;count<=0;delay_count<=0;end
  else if(native_ce)begin
   publication_valid<=0;
   if(cfg_write&&!busy&&admission_enable)begin ingress_context_active<=1;count<=0;failed<=0;record_done<=0;error_status<=0;end
   if((ingress_record_abort||external_revoke)&&ingress_context_active)begin failed<=1;error_status<=8'h02;if(!wait_w&&!s_bvalid)begin finishing<=1;delay_count<=5;end end
   if(s_awvalid&&s_awready)begin captured_addr<=s_awaddr;s_bid<=s_awid;wait_w<=1;end
   if(s_wvalid&&s_wready)begin
    wait_w<=0;
    if(failed||ingress_record_abort||captured_addr!=52'h1000+52'(count)*64||s_wdata!=512'(count+1))begin failed<=1;s_bresp<=2;error_status<=2;s_bvalid<=1;end
    else if(count==67)begin record_done<=1;delay_count<=65;finishing<=1;end
    else begin count<=count+1;s_bresp<=0;s_bvalid<=1;end
   end
   if(finishing)begin
    if(delay_count!=0)delay_count<=delay_count-1;
    else if(failed)begin finishing<=0;if(record_done)begin s_bvalid<=1;s_bresp<=2;end else ingress_context_active<=0;end
    else begin publication_valid<=1;s_bresp<=0;s_bvalid<=1;finishing<=0;end
   end
   if(s_bvalid&&s_bready)begin s_bvalid<=0;if(failed||record_done)begin ingress_context_active<=0;end end
  end
 end
endmodule
