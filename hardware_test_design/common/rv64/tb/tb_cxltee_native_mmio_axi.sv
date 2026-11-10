module tb_cxltee_native_mmio_axi #(parameter bit TEST_ENABLE=1);
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0,admission_enable=1,accept_enable=1;
 logic awvalid=0,awready,wvalid=0,wready,bvalid,bready=0,arvalid=0,arready,rvalid,rready=0;
 logic [34:0] awaddr=0,araddr=0;logic [3:0] awid=0,arid=0,bid,rid;
 logic [7:0] awlen=0,arlen=0;logic [2:0] awsize=2,arsize=2;logic [1:0] awburst=1,arburst=1;
 logic [63:0] wdata=0,rdata;logic [7:0] wstrb=0;logic wlast=1,rlast;logic [1:0] bresp,rresp;
 logic cfg_write,cfg_read,cfg_ready=1,claim_aw,claim_ar,busy;logic [11:0] cfg_address;logic [31:0] cfg_writedata,cfg_readdata;logic [3:0] cfg_byteenable;
 integer writes=0,reads=0;logic [31:0] bank[0:127];
 cxltee_native_mmio_axi #(.ENABLE(TEST_ENABLE)) dut(.*);
 assign cfg_readdata=bank[cfg_address[8:2]];
 always @(posedge clk)begin
  if(cfg_write&&cfg_ready)begin writes<=writes+1;bank[cfg_address[8:2]]<=cfg_writedata;end
  if(cfg_read&&cfg_ready)reads<=reads+1;
 end
 task automatic tick; @(posedge clk); #1; endtask
 task automatic write_address(input logic[34:0] a,input logic[7:0] len=0,input logic[2:0] size=2,input logic[1:0] burst=1);
  @(negedge clk);awaddr=a;awlen=len;awsize=size;awburst=burst;awid=4'ha;awvalid=1;
  #1;if(!awready)$fatal(1,"native address not accepted");tick();awvalid=0;
 endtask
 task automatic beat(input logic[63:0] d,input logic[7:0] s,input logic last=1);
  @(negedge clk);wdata=d;wstrb=s;wlast=last;wvalid=1;#1;
  if(!wready)$fatal(1,"write drain not ready");tick();wvalid=0;
 endtask
 task automatic response(input logic[1:0] expected);
  repeat(5)begin if(bvalid)break;tick();end
  if(!bvalid||bresp!=expected||bid!=10)$fatal(1,"write response/id mismatch");
  repeat(3)begin tick();if(!bvalid||bresp!=expected||bid!=10)$fatal(1,"unstable B response");end
  bready=1;tick();bready=0;
 endtask
 task automatic rd(input logic[34:0] a,input logic[31:0] expected,input logic[1:0] status=0,input logic[7:0] len=0,input logic[2:0] size=2,input logic[1:0] burst=1);
  @(negedge clk);araddr=a;arlen=len;arsize=size;arburst=burst;arid=7;arvalid=1;
  #1;if(!arready)$fatal(1,"read address not accepted");tick();arvalid=0;
  for(integer j=0;j<=int'(len);j++)begin
   repeat(5)begin if(rvalid)break;tick();end
   if(!rvalid||rid!=7||rresp!=status||rlast!=(j==int'(len))||rdata!=(status!=0?64'b0:(a[2]?{expected,32'b0}:{32'b0,expected})))$fatal(1,"read lane/response mismatch");
   repeat(3)begin tick();if(!rvalid||rid!=7||rresp!=status||rlast!=(j==int'(len))||rdata!=(status!=0?64'b0:(a[2]?{expected,32'b0}:{32'b0,expected})))$fatal(1,"unstable R response");end
   rready=1;tick();rready=0;
  end
 endtask
 initial begin
  for(integer i=0;i<128;i++)bank[i]=0;
  repeat(3)tick();rst_n=1;tick();
  if(!TEST_ENABLE)begin
   write_address(35'h47fff0808);beat(5,15);response(2);
   write_address(35'h47fff0800);beat(2,15);response(2);
   rd(35'h47fff0808,0,2);
   if(writes!=0||reads!=0)$fatal(1,"disabled adapter reached CSR");
   $display("NATIVE_MMIO_DISABLED_PASS");$finish;
  end
  write_address(35'h47fff0808);beat(64'h01234567,8'h0f);response(0);
  if(writes!=1||bank[2]!=32'h01234567)$fatal(1,"canonical lower CSR write missing");
  write_address(35'h47fff080c);beat(64'h89abcdef00000000,8'hf0);response(0);
  rd(35'h47fff0808,32'h01234567);rd(35'h47fff080c,32'h89abcdef);
  write_address(35'h47fff1808);beat(1,15);response(2);
  write_address(35'h47fff0809);beat(1,15);response(2);
  write_address(35'h47fff0808,0,3);beat(1,255);response(2);
  write_address(35'h47fff0808,0,2,2);beat(1,15);response(2);
  write_address(35'h47fff0808);beat(1,8'h03);response(2);
  write_address(35'h47fff0808);beat(1,15,0);response(2);
  write_address(35'h47fff0808,2);beat(1,15,1);beat(2,15,0);beat(3,15,1);response(2);
  rd(35'h47fff1808,0,2);rd(35'h47fff0809,0,2);rd(35'h47fff0808,0,2,2);
  rd(35'h47fff0808,0,2,0,3);rd(35'h47fff0808,0,2,0,2,2);
  if(writes!=2||reads!=2)$fatal(1,"malformed AXI reached CSR");
  write_address(35'h47fff0808);admission_enable=0;beat(5,15);response(2);admission_enable=1;
  write_address(35'h47fff0808);cfg_ready=0;beat(5,15);tick();admission_enable=0;tick();admission_enable=1;cfg_ready=1;response(2);
  admission_enable=0;rd(35'h47fff0808,32'h01234567);admission_enable=1;
  if(writes!=2||reads!=3)$fatal(1,"closed authority reached CSR");
  admission_enable=0;write_address(35'h47fff0800);beat(2,15);response(0);write_address(35'h47fff0800);beat(8,15);response(0);
  if(writes!=4)$fatal(1,"cleanup command blocked");
  admission_enable=1;write_address(35'h47fff0810);cfg_ready=0;beat(64'h11223344,15);
  repeat(3)begin tick();if(!cfg_write||cfg_address!=12'h10||cfg_writedata!=32'h11223344||bvalid)$fatal(1,"CSR request not stable under wait");end
  cfg_ready=1;tick();admission_enable=0;response(0);
  if(writes!=5||bank[4]!=32'h11223344)$fatal(1,"backpressured CSR did not commit once");
  admission_enable=1;rd(35'h47fff0808,0,2,255);
  awaddr=35'h47fff0030;#1;if(claim_aw)$fatal(1,"legacy canonical address claimed");
  awaddr=35'h47fff1030;#1;if(!claim_aw)$fatal(1,"legacy high alias unhandled");
  accept_enable=0;#1;if(awready||arready)$fatal(1,"closed accept gate");
  $display("NATIVE_MMIO_AXI_PASS canonical lanes IDs backpressure malformed drain cancellation");$finish;
 end
 initial begin #30000;$fatal(1,"test watchdog");end
endmodule
