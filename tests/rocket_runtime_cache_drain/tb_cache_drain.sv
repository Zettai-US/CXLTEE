`timescale 1ns/1ps
module tb_cache_drain;
 logic clk=0,cxl_reset_n=0;
 always #5 clk=~clk;
 integrated_private_harness board(.refclk4(clk),.cxl_reset_n(cxl_reset_n));
 initial begin $assertoff; #300000;cxl_reset_n=1;wait(board.rst_n===1'b1);@(negedge clk);$asserton;end
 `define RAM board.u_rocket_tee.u_runtime_ram
 integer cycles=0,writes=0,responses=0;
 logic [34:0] address;
 logic [15:0] seen=0;
 always @(posedge clk)begin
  cycles<=cycles+1;
  if(board.rst_n)begin
   if(`RAM.s_axi_awvalid && `RAM.s_axi_awready)begin
    address<=`RAM.s_axi_awaddr;
    $display("RUNTIME_WRITE addr=%h len=%d",`RAM.s_axi_awaddr,`RAM.s_axi_awlen);
   end
   if(`RAM.s_axi_wvalid && `RAM.s_axi_wready)begin
    if(address<35'h80040000 || address>=35'h80040080 || `RAM.s_axi_wstrb!=8'hff)$fatal(1,"BAD_WRITE_RANGE");
    if(`RAM.s_axi_wdata!=(64'h1122334455667700+((address-35'h80040000)>>3)))$fatal(1,"BAD_WRITE_DATA");
    seen[(address-35'h80040000)>>3]<=1;address<=address+8;writes<=writes+1;
   end
   if(`RAM.s_axi_bvalid && `RAM.s_axi_bready)begin
    if(`RAM.s_axi_bresp!=0)$fatal(1,"WRITE_DENIED");
    responses<=responses+1;
   end
   if(board.u_rocket_tee.debug_status_reg==32'h5ffe0001)begin
    if(seen!=16'hffff || writes!=16 || responses!=2)$fatal(1,"CACHE_DRAIN_MISSING writes=%d responses=%d seen=%h",writes,responses,seen);
    $display("ACTUAL_ROCKET_L2_DRAIN_PASS writes=%d responses=%d",writes,responses);$finish;
   end
  end
  if(cycles==2000000)$fatal(1,"CACHE_DRAIN_TIMEOUT");
 end
endmodule
