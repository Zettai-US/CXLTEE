`timescale 1ns/1ps
// UNIT_ONLY synthetic CPU master, idle DigitalTop pin stub. Actual wrapper,
// trust controller, attestation, native MMIO, RAMs and island remain under test.
// Read-data source substitutions below test snapshotting; no grants are forced.
module tb_fullwrapper_mmio_read;
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0, arvalid=0, rready=0, stop_new=0, scrub_close=0;
 logic [34:0] addr=0; logic [3:0] id=0;
 logic [31:0] trust_value=0;
 logic [63:0] attest_value=0;
 logic [18:0][63:0] kim_data=0;
 logic kim_ready=0, crypto_error=0;
 integer cycle=0, accepts=0, fifo_index=0, responses=0, ar_count=0, retires=0;
 integer trust_enables=0, attest_enables=0, wait_left=0, response_delay=0;
 integer head=0, tail=0;
 integer due[0:127]; logic [31:0] words[0:127];
 logic unsolicited=0, avvalid, avwait;
 logic [31:0] avdata;
 wire avread; wire [3:0] avaddr;
 rv64_cxl_top #(.NATIVE_MMIO_ENABLE(1'b1)) dut(
  .sys_clk(clk),.sys_rst_n(rst_n),.cxl_clk(clk),.cxl_rst_n(rst_n),
  .m_axi_awready(1'b1),.m_axi_wready(1'b1),.m_axi_bvalid('0),.m_axi_bid('0),.m_axi_bresp('0),
  .m_axi_arready(1'b1),.m_axi_rvalid('0),.m_axi_rid('0),.m_axi_rdata('0),.m_axi_rresp('0),.m_axi_rlast('0),
  .native_cfg_ready('0),.native_cfg_readdata('0),.secure_session_transport_ready(1'b1),.secure_session_crypto_ready(1'b1),
  .jtag_tck('0),.jtag_tms(1'b1),.jtag_tdi('0),.uart_rx(1'b1),
  .sdm_avmm_read(avread),.sdm_avmm_address(avaddr),.sdm_avmm_readdata(avdata),.sdm_avmm_readdatavalid(avvalid),.sdm_avmm_waitrequest(avwait),
  .attest_host_address('0),.attest_host_write('0),.attest_host_read('0),.attest_host_writedata('0),.attest_host_byteenable('0),
  .kim_msg_ready(kim_ready),.kim_msg_data(kim_data),.crypto_error(crypto_error),
  .security_scrub_request(scrub_close),.security_scrub_epoch('0),.teardown_epoch('0),.fw_quiesce_request('0),
  .rocket_stop_new_axi(stop_new),.rocket_local_reset_request('0),.private_scrub_request('0),.restart_release_request('0),
  .pre_reset_fault('0),.post_reset_fault('0),.runtime_reload_enable('0));
 always_comb begin
  force dut.rocket_mmio_ar_valid=arvalid; force dut.rocket_mmio_ar_addr=addr; force dut.rocket_mmio_ar_id=id;
  force dut.rocket_mmio_r_ready=rready;
  force dut.trust_rdata=trust_value; force dut.attest_fw_readdata=attest_value;
 end
 // Ordinary Avalon acceptance EVERY read && !waitrequest; no edge deduplication.
 always_comb begin
  avwait=(wait_left>0);
  avvalid=unsolicited || (response_delay==0 && avread && !avwait) || (head<tail && due[head]==cycle);
  avdata=32'hbad0bad0;
  if(response_delay==0 && avread && !avwait) avdata=32'h12340000+32'(fifo_index);
  if(head<tail && due[head]==cycle) avdata=words[head];
 end
 always @(posedge clk) if(rst_n) begin
  cycle<=cycle+1;
  if(avread && avwait) wait_left<=wait_left-1;
  if(avread && !avwait) begin
   accepts<=accepts+1; fifo_index<=fifo_index+1;
   if(response_delay>0) begin due[tail]=cycle+response_delay; words[tail]=32'h12340000+32'(fifo_index); tail<=tail+1; end
  end
  if(head<tail && due[head]==cycle) head<=head+1;
  if(avvalid && !unsolicited) responses<=responses+1;
  if(dut.trust_rd_en) trust_enables<=trust_enables+1;
  if(dut.attest_fw_read) attest_enables<=attest_enables+1;
  if(dut.rocket_mmio_ar_valid && dut.rocket_mmio_ar_ready) ar_count<=ar_count+1;
  if(dut.rocket_mmio_r_valid && dut.rocket_mmio_r_ready) retires<=retires+1;
 end
 task automatic launch(input logic [34:0] a,input logic [3:0] tag);
  @(negedge clk); addr=a;id=tag;arvalid=1;#1;
  if(!dut.rocket_mmio_ar_ready) $fatal(1,"MMIO_AR_ACCEPT_REQUIRED addr=%h",a);
  @(posedge clk);@(negedge clk);arvalid=0;addr=35'h47ffc0ffc;id=4'hf;
 endtask
 task automatic stable(input logic [63:0] expected,input logic [3:0] tag,input integer clocks);
  for(integer k=0;k<clocks;k++) begin
   #1;
   if(!dut.rocket_mmio_r_valid || dut.rocket_mmio_r_data!==expected || dut.rocket_mmio_r_id!=tag || dut.rocket_mmio_r_resp!=0 || !dut.rocket_mmio_r_last || dut.rocket_mmio_ar_ready)
    $fatal(1,"MMIO_STABLE_CAPTURE_REQUIRED data=%h expected=%h id=%h expected_id=%h",dut.rocket_mmio_r_data,expected,dut.rocket_mmio_r_id,tag);
   @(posedge clk);@(negedge clk);
  end
 endtask
 task automatic consume;
  rready=1;@(posedge clk);@(negedge clk);rready=0;
  #1;if(dut.rocket_mmio_r_valid || dut.rocket_obligation_count!=0 || dut.mmio_read_valid || dut.mmio_read_issued || dut.mmio_read_data!=0) $fatal(1,"MMIO_EXACT_COMPLETION_DRAIN_AND_BUFFER_ERASURE_REQUIRED");
 endtask
 task automatic sdm_case(input integer waits,input integer delay_cycles,input bit upper,input bit close_policy);
  integer before_accept,before_fifo,before_retire; logic [31:0] word_value; logic [63:0] expected;
  before_accept=accepts;before_fifo=fifo_index;before_retire=retires;
  wait_left=waits;response_delay=delay_cycles;
  word_value=32'h12340000+32'(before_fifo);expected=upper?{word_value,32'h0}:{32'h0,word_value};
  launch(upper?35'h47ffe0014:35'h47ffe0010,4'(before_accept));
  // Unaccepted unsolicited validity must not create an AXI response.
  if(waits>0) begin
   unsolicited=1;@(posedge clk);@(negedge clk);unsolicited=0;#1;
   if(dut.rocket_mmio_r_valid) $fatal(1,"MMIO_UNISSUED_RESPONSE_IGNORED_REQUIRED");
  end
  if(close_policy) begin
   wait(accepts==before_accept+1);@(negedge clk);
   if(dut.rocket_mmio_r_valid) $fatal(1,"CLOSURE_MUST_PRECEDE_DELAYED_RESPONSE");
   stop_new=1;scrub_close=1;
  end
  repeat(waits+delay_cycles+3) @(negedge clk);
  if(accepts!=before_accept+1 || fifo_index!=before_fifo+1) $fatal(1,"MMIO_SINGLE_ACCEPT_REQUIRED waits=%0d delay=%0d accepts=%0d expected=%0d",waits,delay_cycles,accepts,before_accept+1);
  if(dut.rocket_obligation_count!=1) $fatal(1,"MMIO_PENDING_OBLIGATION_REQUIRED");
  stable(expected,4'(before_accept),5);
  // Late extra valid while buffered must never overwrite the first response.
  unsolicited=1;@(posedge clk);@(negedge clk);unsolicited=0;stable(expected,4'(before_accept),2);
  consume();stop_new=0;scrub_close=0;repeat(2) @(negedge clk);
  if(accepts!=before_accept+1 || retires!=before_retire+1 || head!=tail) $fatal(1,"MMIO_SINGLE_FIFO_POP_OR_DRAIN_REQUIRED");
  $display("SDM_CASE_PASS wait=%0d delay=%0d upper=%0d close=%0d word=%h accepts=1 pops=1",waits,delay_cycles,upper,close_policy,word_value);
 endtask
 task automatic snapshot(input logic [34:0] a,input logic [63:0] expected,input bit trust_read,input bit attest_read);
  integer te,ae;te=trust_enables;ae=attest_enables;
  launch(a,4'ha);repeat(2) @(negedge clk);
  trust_value=32'h87654321;attest_value=64'hfedcba9876543210;kim_data='1;kim_ready=~kim_ready;crypto_error=~crypto_error;
  stable(expected,4'ha,5);
  if(trust_enables!=te+int'(trust_read) || attest_enables!=ae+int'(attest_read)) $fatal(1,"MMIO_ONE_READ_ENABLE_REQUIRED trust=%0d attest=%0d",trust_enables-te,attest_enables-ae);
  consume();
 endtask
 initial begin
  repeat(8) @(negedge clk);rst_n=1;repeat(5) @(negedge clk);
  unsolicited=1;repeat(2) @(negedge clk);unsolicited=0;
  if(dut.rocket_mmio_r_valid || dut.rocket_obligation_count!=0) $fatal(1,"MMIO_IDLE_UNSOLICITED_IGNORED_REQUIRED");
  for(integer w=0;w<2;w++) for(integer d=0;d<3;d++) begin
   sdm_case(w==0?0:3,d==0?0:(d==1?1:5),0,0);
   sdm_case(w==0?0:3,d==0?0:(d==1?1:5),1,w==1&&d==2);
  end
  trust_value=32'h11223344;snapshot(35'h47fff0100,64'h11223344,1,0);
  trust_value=32'h55667788;snapshot(35'h47fff0104,64'h5566778800000000,1,0);
  attest_value=64'h1020304050607080;snapshot(35'h47ffc0000,64'h1020304050607080,0,1);
  kim_data[1]=64'h0102030405060708;snapshot(35'h47ffd0008,64'h0102030405060708,0,0);
  kim_ready=1;snapshot(35'h47fff004c,64'h0000000100000000,0,0);
  crypto_error=0;snapshot(35'h47fff0024,64'h0,0,0);
  // Late SDM response after consumption is not retained for the next request.
  unsolicited=1;repeat(2) @(negedge clk);unsolicited=0;
  sdm_case(0,5,1,0);
  if(ar_count!=retires || accepts!=13 || fifo_index!=13 || trust_enables!=2 || attest_enables!=1) $fatal(1,"MMIO_FINAL_EXACT_TOTALS_REQUIRED");
  // Reset explicitly discards an accepted pending response under existing contract.
  wait_left=0;response_delay=5;launch(35'h47ffe0014,4'h5);@(negedge clk);rst_n=0;
  repeat(2) @(negedge clk);#1;
  if(dut.rocket_mmio_r_valid || avread || dut.mmio_read_valid || dut.mmio_read_issued || dut.mmio_read_data!=0) $fatal(1,"MMIO_RESET_CLEAR_REQUIRED");
  $display("FULLWRAPPER_MMIO_READ_PASS UNIT_ONLY no_CPU_execution cases=12 fifo_reads=13 snapshots=6 exact_accept_retire_drain=1");$finish;
 end
 initial begin #30000;$fatal(1,"MMIO_COMPLETION_REQUIRED");end
endmodule
