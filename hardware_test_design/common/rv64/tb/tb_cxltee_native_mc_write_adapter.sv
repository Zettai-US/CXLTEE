`timescale 1ns/1ps
module tb_cxltee_native_mc_write_adapter;
 import ddr_mc_top_common_pkg::*;
 logic clk=0;always #5 clk=~clk;
 logic rst_n=0,mem_ready=0,busy;
 logic [7:0] s_awid=0,m_awid,s_bid,m_bid=0;
 logic [51:0] s_awaddr=0,m_awaddr;
 logic [9:0] s_awlen=0,m_awlen;
 logic [2:0] s_awsize=6,m_awsize;
 logic [1:0] s_awburst=1,m_awburst,s_bresp,m_bresp=0;
 logic s_awvalid=0,s_awready,s_wvalid=0,s_wready,s_wlast=1,s_bvalid,s_bready=0;
 logic m_awvalid,m_awready,m_wvalid,m_wready,m_wlast,m_bvalid=0,m_bready;
 logic [511:0] s_wdata=0,m_wdata;logic [63:0] s_wstrb=0,m_wstrb;
 logic frontend_awready,frontend_wready;
 t_reqfifo_data req;
 integer captures=0;
 cxltee_native_mc_write_adapter dut(.*);
 cxltee_native_mc_frontend_sim frontend(.clk,.rst_n,.mem_ready,
  .awid(m_awid),.awaddr(m_awaddr),.awlen(m_awlen),.awsize(m_awsize),.awburst(m_awburst),
  .awvalid(m_awvalid),.awready(frontend_awready),.wdata(m_wdata),.wstrb(m_wstrb),
  .wlast(m_wlast),.wvalid(m_wvalid),.wready(frontend_wready),.req);
 assign m_awready=$test$plusargs("BAD_READY")?1'b1:frontend_awready;
 assign m_wready=$test$plusargs("BAD_READY")?1'b0:frontend_wready;
 always @(posedge clk)if(rst_n&&req.write)begin
  captures<=captures+1;
  if(req.writedata!==512'h112233445566778899aabbccddeeff01||req.byteenable!==64'hffff||req.wr_id!==9'h1a5||!req.partial_write)
   $fatal(1,"ADAPTER_REAL_MC_PAYLOAD_ID_STROBE");
  if(m_awaddr!==52'hf23456789a000||m_awlen!==0||m_awsize!==6||m_awburst!==1||!m_wlast||!m_wvalid)
   $fatal(1,"ADAPTER_COMPLETE_REQUEST_METADATA");
 end
 task automatic check_held;
  if(!busy||s_awready||s_wready||!m_awvalid||!m_wvalid||s_bvalid||m_bready||
    m_wdata!==512'h112233445566778899aabbccddeeff01||m_wstrb!==64'hffff||m_awid!==8'ha5||m_awaddr!==52'hf23456789a000)
    $fatal(1,"ADAPTER_STALLED_REQUEST_PERSISTENCE");
 endtask
 initial begin
 repeat(3)@(negedge clk);rst_n=1;
 if($test$plusargs("BAD_SHAPE"))s_awlen=1;
 for(int order=0;order<3;order++)begin
  mem_ready=0;repeat(4)@(negedge clk);
  s_awid=8'ha5;s_awaddr=52'hf23456789a000;
  s_wdata=512'h112233445566778899aabbccddeeff01;s_wstrb=64'hffff;
  s_awvalid=order!=1;s_wvalid=order!=0;
  @(negedge clk);s_awvalid=0;s_wvalid=0;
  if(order!=2)begin
   if(!busy||m_awvalid||m_wvalid||s_bvalid)$fatal(1,"ADAPTER_PARTIAL_REQUEST_EMITTED");
   if(order==0?(s_awready||!s_wready):(!s_awready||s_wready))$fatal(1,"ADAPTER_HALF_STORAGE_BOUND");
   repeat(4)@(negedge clk);
   s_awvalid=order==1;s_wvalid=order==0;
   @(negedge clk);s_awvalid=0;s_wvalid=0;
  end
  // Change all upstream inputs and offer a duplicate while full. It must
  // never overwrite the retained request or be accepted behind its B.
  s_awid=8'h7f;s_awaddr=52'hdead000;s_wdata='1;s_wstrb='1;
  s_awvalid=1;s_wvalid=1;
  repeat(7)begin check_held();@(negedge clk);end
  s_awvalid=0;s_wvalid=0;mem_ready=1;
  wait(captures==order+1);@(negedge clk);
  if(m_awvalid||m_wvalid||!busy||s_awready||s_wready)$fatal(1,"ADAPTER_DUPLICATE_OR_EARLY_RELEASE");
  // An unacknowledged B retains the transaction even after an arbitrary
  // delay; there is no locally generated response in this interval.
  repeat(12)begin
   if(s_bvalid||!busy||m_awvalid)$fatal(1,"ADAPTER_FABRICATED_B");
   @(negedge clk);
  end
  m_bid=8'h5a;m_bresp=2'b10;m_bvalid=1;
  repeat(8)begin
   @(negedge clk);
   if(!s_bvalid||s_bid!==8'h5a||s_bresp!==2'b10||m_bready||!busy||s_awready||s_wready)
    $fatal(1,"ADAPTER_REAL_B_BACKPRESSURE");
  end
  s_bready=1;@(negedge clk);m_bvalid=0;s_bready=0;
  if(busy||!s_awready||!s_wready||captures!=order+1)$fatal(1,"ADAPTER_RELEASE_AFTER_REAL_B");
 end
 rst_n=0;repeat(3)@(negedge clk);rst_n=1;@(negedge clk);
 if(busy||m_awvalid||s_bvalid)$fatal(1,"ADAPTER_QUIESCED_RESET");
 $display("MC_ADAPTER_PASS AW_FIRST W_FIRST SIMULTANEOUS B_BACKPRESSURE");$finish;
 end
 initial begin #30000;$fatal(1,"timeout");end
endmodule
