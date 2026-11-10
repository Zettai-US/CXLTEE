`timescale 1ns/1ps
module tb_cxltee_native_mc_writer;
 import ddr_mc_top_common_pkg::*;
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0,mem_ready=0,revoke=0,desc_valid=0,desc_ready;
 logic s_valid=0,s_ready,s_last=0;logic [63:0] s_data=0;
 logic [7:0] s_awid,awid,awlen8,s_bid,bid=0;
 logic [51:0] s_awaddr,awaddr;logic [9:0] s_awlen,awlen;
 logic [2:0] s_awsize,awsize;logic [1:0] s_awburst,awburst;
 logic s_awvalid,s_awready,s_wvalid,s_wready,s_wlast,s_bready,s_bvalid;
 logic awvalid,awready,wvalid,wready,wlast,bready,bvalid=0;
 logic [511:0] s_wdata,wdata;logic [63:0] s_wstrb,wstrb;
 logic [1:0] s_bresp,bresp=0;
 logic completion,rejected,quarantined,cleanup_done,adapter_busy;
 logic [63:0] completion_id;
 t_reqfifo_data req;
 wire [511:0] captured_data=req.writedata;
 integer mode=0,requests=0,responses=0,completions=0;
 integer delay_b=0;logic pending_b=0;
 assign s_awlen={2'b0,awlen8};
 cxltee_gpu_native_slot_writer #(.ADDR_WIDTH(52),.ID_WIDTH(8)) writer(
 .clk,.rst_n,.session_valid(1'b1),.revoke,.active_generation(32'd1),
 .desc_valid,.desc_ready,.desc_cipher_addr(52'h1000),.desc_tag_addr(52'h3000),
 .desc_generation(32'd1),.desc_reservation_id(64'd1),.desc_length(16'd4096),
 .s_valid,.s_ready,.s_data,.s_last,.record_abort(1'b0),
 .m_awid(s_awid),.m_awaddr(s_awaddr),.m_awlen(awlen8),.m_awsize(s_awsize),.m_awburst(s_awburst),.m_awvalid(s_awvalid),.m_awready(s_awready),
 .m_wdata(s_wdata),.m_wstrb(s_wstrb),.m_wlast(s_wlast),.m_wvalid(s_wvalid),.m_wready(s_wready),
 .m_bid(s_bid),.m_bresp(s_bresp),.m_bvalid(s_bvalid),.m_bready(s_bready),
 .completion(completion),.completion_reservation_id(completion_id),.rejected(rejected),.quarantined(quarantined),.cleanup_done(cleanup_done));
`ifdef MC_ADAPTER_BYPASS
 assign {awid,awaddr,awlen,awsize,awburst,awvalid,wdata,wstrb,wlast,wvalid}=
        {s_awid,s_awaddr,s_awlen,s_awsize,s_awburst,s_awvalid,s_wdata,s_wstrb,s_wlast,s_wvalid};
 assign {s_awready,s_wready,s_bid,s_bresp,s_bvalid,bready}={awready,wready,bid,bresp,bvalid,s_bready};
 assign adapter_busy=0;
`else
 cxltee_native_mc_write_adapter adapter(.clk,.rst_n,.busy(adapter_busy),
 .s_awid,.s_awaddr,.s_awlen,.s_awsize,.s_awburst,.s_awvalid,.s_awready,
 .s_wdata,.s_wstrb,.s_wlast,.s_wvalid,.s_wready,.s_bid,.s_bresp,.s_bvalid,.s_bready,
 .m_awid(awid),.m_awaddr(awaddr),.m_awlen(awlen),.m_awsize(awsize),.m_awburst(awburst),.m_awvalid(awvalid),.m_awready(awready),
 .m_wdata(wdata),.m_wstrb(wstrb),.m_wlast(wlast),.m_wvalid(wvalid),.m_wready(wready),
 .m_bid(bid),.m_bresp(bresp),.m_bvalid(bvalid),.m_bready(bready));
`endif
 cxltee_native_mc_frontend_sim frontend(.*);
 function automatic logic [63:0] native_word(input logic [63:0] value);
  for(int b=0;b<8;b++)native_word[b*8+:8]=value[(7-b)*8+:8];
 endfunction
 // A modeled memory responder starts only on the actual frontend's capture.
 // It deliberately holds B for many cycles; all payload assertions use req.
 always @(posedge clk) if(rst_n)begin
  if(req.write)begin
   if(pending_b||bvalid)$fatal(1,"duplicate/outstanding MC request");
   if(req.wr_id!==9'h100||awid!==0||awlen!==0||awsize!==6||awburst!==1||!wlast)
    $fatal(1,"MC address/ID/metadata mismatch");
   if(awaddr!==(requests==64?52'h3000:52'h1000+52'(requests)*64))$fatal(1,"native reserved address");
   if(req.address!==46'(awaddr>>MCTOP_CXLIP_CHAN_ADDR_LSB))$fatal(1,"real MC address transform");
   if(req.byteenable!==(requests==64?64'hffff:64'hffffffffffffffff)||req.partial_write!==(requests==64))$fatal(1,"MC native strobes");
   for(int j=0;j<(requests==64?2:8);j++)begin
    if(captured_data[j*64+:64]!==native_word(64'h0102030405060708+64'(requests==64?(513-j):(requests*8+(j^1)))))
     $fatal(1,"NATIVE_PAYLOAD_CORRUPTION line=%0d lane=%0d data=%h",requests,j,captured_data[j*64+:64]);
   end
   if(requests==64&&req.writedata[511:128]!==0)$fatal(1,"tag padding nonzero");
   requests<=requests+1;pending_b<=1;delay_b<=13;
  end
  if(pending_b)begin
   if(delay_b>0)delay_b<=delay_b-1;
   else begin pending_b<=0;bvalid<=1;bid<=mode==6?8'h9a:0;bresp<=(mode==5||(mode==8&&requests==65))?2'b10:0;end
  end
  if(bvalid&&bready)begin bvalid<=0;responses<=responses+1;end
  if(completion)begin
   if(requests!=65||responses!=65||pending_b||bvalid||completion_id!=1||mode!=0)$fatal(1,"early/invalid publication");
   completions<=completions+1;
  end
  if((pending_b||bvalid)&&cleanup_done)$fatal(1,"cleanup before real B drain");
 end
 initial begin
 if(!$value$plusargs("MODE=%d",mode))mode=0;
 repeat(3)@(negedge clk);rst_n=1;
 if(mode==1)revoke=1;
 desc_valid=1;@(negedge clk);desc_valid=0;
 if(mode==1)begin repeat(10)@(negedge clk);if(requests||!cleanup_done||completion)$fatal(1,"closed admission");$display("MC_WRITER_PASS mode=1 requests=0");$finish;end
 for(int i=0;i<514;i++)begin
  s_valid=1;s_data=64'h0102030405060708+64'(i);s_last=(i==513);
  do @(posedge clk);while(!s_ready);
  @(negedge clk);
 end
 s_valid=0;
 if(mode==2)begin
  // Revoke on writer AW presentation, before adapter takes AW.
  wait(s_awvalid);revoke=1;
 end
 if(mode==7)begin
  // AW retained upstream, W has not yet handshaken into the adapter.
  wait(s_awvalid&&s_awready);@(posedge clk);@(negedge clk);revoke=1;
 end
 wait(awvalid);@(negedge clk);
 repeat(4)begin
  if(!awvalid||awready||req.write)$fatal(1,"MC backpressure persistence");
  @(negedge clk);
 end
 if(mode==3)revoke=1; // Both upstream halves accepted, downstream still stalled.
 mem_ready=1;
 if(mode==4)begin wait(requests==1);@(negedge clk);revoke=1;end
 if(mode==9)begin wait(requests==65);@(negedge clk);revoke=1;end
 if(mode==0)begin
  wait(completions==1);wait(cleanup_done);@(negedge clk);
  if(requests!=65||responses!=65||quarantined)$fatal(1,"normal 65 writes");
 end else begin
  wait(cleanup_done);@(negedge clk);
  if(requests!=((mode==8||mode==9)?65:1)||responses!=requests||!quarantined||completions)$fatal(1,"accepted obligation not quarantined/drained");
 end
 repeat(10)@(negedge clk);
 $display("MC_WRITER_PASS mode=%0d requests=%0d responses=%0d completion=%0d",mode,requests,responses,completions);
 // Only after memory responses and private cleanup is reset qualified here.
 rst_n=0;repeat(3)@(negedge clk);rst_n=1;revoke=0;repeat(3)@(negedge clk);
 if(adapter_busy||quarantined||!cleanup_done)$fatal(1,"quiesced hard reset");
 $finish;
 end
 initial begin #300000;$fatal(1,"timeout mode=%0d requests=%0d",mode,requests);end
endmodule
