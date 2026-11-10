`timescale 1ns/1ps
module tb_cxltee_pf1_response_router;
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0,host_read=0,host_write=0,key_hit=0,control_hit=0,attest_hit=0,status_hit=0;
 logic reset_write=0,reset_ready=0,local_close=0;
 logic [63:0] status_data=64'h79;
 logic [2:0] backend_wait=0,backend_valid=0,backend_read,backend_write;
 logic [2:0][63:0] backend_data='0;
 logic host_wait,host_valid;
 logic [63:0] host_data;
 integer accepted=0,completed=0;
 cxltee_pf1_response_router dut(.*);
 task tick; @(posedge clk); #1; endtask
 task idle;
  @(negedge clk);host_read=0;host_write=0;key_hit=0;control_hit=0;attest_hit=0;status_hit=0;reset_write=0;backend_valid=0;
 endtask
 task check(input logic condition,input string msg);
  if(!condition) $fatal(1,"%s",msg);
 endtask
 always @(posedge clk) if(rst_n) begin
  if(host_read&&!host_wait) accepted<=accepted+1;
  if(host_valid) begin
   if(completed>=accepted) $fatal(1,"UNSOLICITED_OR_ZERO_CYCLE_COMPLETION");
   completed<=completed+1;
  end
 end
 initial begin
  repeat(2) tick(); @(negedge clk);rst_n=1;
  // First acceptance must not produce a combinational reply.
  host_read=1;status_hit=1;#1;check(!host_valid,"zero-cycle status");
  tick();check(host_valid&&host_data==64'h79,"registered public status");
  idle();status_data=64'h99;key_hit=1;#1;check(host_data==64'h79,"status must be sampled");tick();
  // Request ownership survives address changes and unrelated backend replies.
  @(negedge clk);host_read=1;key_hit=1;tick();check(!host_valid,"backend must be pending");
  idle();attest_hit=1;host_read=1;backend_valid=3'b100;backend_data[2]=64'hbad;
  tick();check(host_wait&&!host_valid&&backend_read==0,"pending blocks another request");
  @(negedge clk);backend_valid=3'b001;backend_data[0]=64'h1234;
  tick();check(host_valid&&host_data==64'h1234,"saved route selects original key response");
  idle();tick();
  // Backend waitstates do not accept/duplicate a transaction.
  @(negedge clk);control_hit=1;host_read=1;backend_wait[1]=1;
  repeat(3) begin tick();check(host_wait&&!host_valid,"waitstate");end
  @(negedge clk);backend_wait=0;tick();
  idle();backend_valid=3'b010;backend_data[1]=64'h5678;
  tick();check(host_valid&&host_data==64'h5678,"delayed control response");
  // Closing after reply capture must immediately hide private data.
  @(negedge clk);local_close=1;#1;check(host_valid&&host_data==0,"closed reply data masking");tick();
  idle();local_close=0;attest_hit=1;host_read=1;tick();
  idle();local_close=1;tick();check(host_valid&&host_data==0,"flush cancels pending read once");
  idle();backend_valid=3'b100;backend_data[2]=64'hffff;tick();
  idle();repeat(3)begin tick();check(!host_valid,"no late duplicate reply");end
  // Closed reads, poisoned/unmapped address, and status all complete locally.
  @(negedge clk);host_read=1;key_hit=1;#1;check(backend_read==0,"closed request not forwarded");
  tick();check(host_valid&&host_data==0,"closed zero response");idle();tick();
  @(negedge clk);host_read=1;local_close=0;tick();check(host_valid&&host_data==0,"reserved response");idle();tick();
  // Closed session reset waits for transport readiness, then issues once.
  @(negedge clk);host_write=1;control_hit=1;reset_write=1;local_close=1;
  tick();check(host_wait&&backend_write==0,"reset waits for transport");
  @(negedge clk);reset_ready=1;#1;check(!host_wait&&backend_write==3'b010,"reset allowed only when ready");tick();idle();tick();
  // Reset cancels pending ownership, and reset itself stalls the host.
  @(negedge clk);local_close=0;host_read=1;attest_hit=1;tick();
  @(negedge clk);rst_n=0;#1;check(host_wait&&!host_valid&&backend_read==0,"reset stalls");
  // Final read was canceled by interface reset, not a missing completion.
  check(accepted==completed+1,"all pre-reset reads completed exactly once");
  $display("PF1_RESPONSE_ROUTER_PASS accepted=%0d completed=%0d reset_canceled=1",accepted,completed);$finish;
 end
 initial begin #10000;$fatal(1,"timeout");end
endmodule
