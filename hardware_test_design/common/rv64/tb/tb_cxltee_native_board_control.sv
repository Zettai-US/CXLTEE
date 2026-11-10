`timescale 1ns/1ps
module tb_cxltee_native_board_control;
logic cfg_run=1;logic cfg_clk=0,hdm_clk=0;always #5 if(cfg_run)cfg_clk=~cfg_clk;always #7 hdm_clk=~hdm_clk;
logic cfg_rst_n=0,hdm_rst_n=0,cfg_write=0,cfg_read=0;
logic cfg_secrets_scrubbed;logic life=0;logic completion_valid=0;logic cr=1,cv,installed,revoke;logic [63:0] generation,reservation_id,session_id,input_addr,cipher_addr,tag_addr;logic [1023:0] expected_header;logic [255:0] k1_key,k2_key;logic [95:0] native_nonce;
logic [11:0] cfg_address=0;logic [31:0] cfg_writedata=0,cfg_readdata;logic [3:0] cfg_byteenable=15;logic cfg_ready;
cxltee_native_board_control dut(.cfg_clk,.cfg_rst_n,.hdm_clk,.hdm_rst_n,.lifecycle_revoke(life),.cfg_write,.cfg_read,.cfg_address,.cfg_writedata,.cfg_byteenable,.cfg_ready,.cfg_readdata,
.context_ready(cr),.context_valid(cv),.installed,.revoke,.cfg_secrets_scrubbed,.generation,.reservation_id,.session_id,.input_addr,.cipher_addr,.tag_addr,.expected_header,.k1_key,.k2_key,.native_nonce,.endpoint_busy(1'b0),.endpoint_cleanup_done(1'b1),.endpoint_quarantined(1'b0),.result_valid(completion_valid),.result_success(1'b1),.result_id(64'd1),.result_error(8'b0));
task automatic wr(input integer w,input logic [31:0] d);@(negedge cfg_clk);cfg_write=1;cfg_address=12'(w*4);cfg_writedata=d;@(negedge cfg_clk);cfg_write=0;endtask
initial begin
#30;cfg_rst_n=1;hdm_rst_n=1;repeat(10)@(negedge cfg_clk);
wr(2,9);wr(3,0);wr(6,19);wr(7,0);for(integer i=28;i<36;i++)wr(i,32'(i));wr(0,4);
repeat(20)@(negedge cfg_clk);cfg_address=4;#1;if(!cfg_readdata[0])$fatal(1,"complete protected INSTALL did not become installed across independent clocks");
$display("PASS complete protected INSTALL");
// Partial commands and busy/stale staging must not replace installed authority.
wr(2,55);wr(0,4);cfg_address=4;#1;if(!cfg_readdata[5]||!cfg_readdata[0])$fatal(1,"partial install not rejected");
wr(0,8);wr(2,1);cfg_byteenable=1;wr(3,99);cfg_byteenable=15;cfg_address=4;#1;if(!cfg_readdata[5])$fatal(1,"partial CSR strobes accepted");
// Either independent reset invalidates authority on both sides.
hdm_rst_n=0;#20;hdm_rst_n=1;repeat(10)@(negedge cfg_clk);cfg_address=4;#1;if(cfg_readdata[0])$fatal(1,"peer reset retained installed authority");
wr(2,10);wr(3,0);wr(6,20);wr(7,0);for(integer i=28;i<36;i++)wr(i,32'(i+1));wr(0,4);
repeat(20)@(negedge cfg_clk);cfg_address=4;#1;if(!cfg_readdata[0])$fatal(1,"fresh install after peer reset failed");
// Commit a complete descriptor while destination backpressures; mutation
// attempts cannot alter the stable mailbox or installed key slot.
cr=0;for(integer i=2;i<15;i++)wr(i,0);wr(2,10);wr(4,1);wr(6,20);wr(8,32'h10000);wr(10,32'h20000);wr(12,32'h30000);wr(14,4096);
for(integer i=16;i<19;i++)wr(i,32'(i));for(integer i=20;i<28;i++)wr(i,32'(i));for(integer i=36;i<68;i++)wr(i,32'(i));wr(0,1);
repeat(15)@(negedge cfg_clk);if(!cv||reservation_id!=1||generation!=10||native_nonce!={32'd16,32'd17,32'd18})$fatal(1,"descriptor CDC delivery");
wr(2,99);wr(36,99);repeat(10)@(negedge cfg_clk);if(generation!=10||expected_header[1023-:32]!=36)$fatal(1,"busy mutation replaced committed descriptor");
cr=1;repeat(20)@(negedge cfg_clk);if(cv||k1_key!=0||expected_header!=0||native_nonce!=0)$fatal(1,"context secrets retained after admission");
for(integer i=0;i<68;i++)if(dut.payload[i]!=0||dut.stage[i]!=0)$fatal(1,"CSR secret retained after acknowledgment %0d",i);
$display("PASS descriptor CDC backpressure, busy mutation rejection, secret scrub");
wr(0,8);if(!dut.await_reserve_result)$fatal(1,"early ACK released inflight reservation");
@(negedge hdm_clk);completion_valid=1;@(negedge hdm_clk);completion_valid=0;repeat(20)@(negedge cfg_clk);
wr(0,8);repeat(10)@(negedge cfg_clk);if(dut.await_reserve_result)$fatal(1,"valid ACK did not release owner");
// A stale-generation rejection is retained; another command cannot replace it
// until explicit owner ACK_RESULT. Rejected ID2 also burns local high water.
for(integer i=2;i<15;i++)wr(i,0);wr(2,9);wr(4,2);wr(6,20);wr(8,32'h10000);wr(10,32'h20000);wr(12,32'h30000);wr(14,4096);
for(integer i=16;i<19;i++)wr(i,32'(i));for(integer i=20;i<28;i++)wr(i,32'(i));for(integer i=36;i<68;i++)wr(i,32'(i));wr(0,1);
repeat(20)@(negedge cfg_clk);cfg_address=68*4;#1;if(cfg_readdata!=2)$fatal(1,"stale reject result absent");
for(integer i=2;i<15;i++)wr(i,0);wr(2,9);wr(4,3);wr(6,20);wr(8,32'h10000);wr(10,32'h20000);wr(12,32'h30000);wr(14,4096);
for(integer i=16;i<19;i++)wr(i,32'(i));for(integer i=20;i<28;i++)wr(i,32'(i));for(integer i=36;i<68;i++)wr(i,32'(i));wr(0,1);
repeat(20)@(negedge cfg_clk);cfg_address=68*4;#1;if(cfg_readdata!=2)$fatal(1,"unacknowledged result overwritten");
wr(0,8);
for(integer i=2;i<15;i++)wr(i,0);wr(2,9);wr(4,3);wr(6,20);wr(8,32'h10000);wr(10,32'h20000);wr(12,32'h30000);wr(14,4096);
for(integer i=16;i<19;i++)wr(i,32'(i));for(integer i=20;i<28;i++)wr(i,32'(i));for(integer i=36;i<68;i++)wr(i,32'(i));wr(0,1);repeat(20)@(negedge cfg_clk);cfg_address=68*4;#1;if(cfg_readdata!=3)$fatal(1,"command after result ACK blocked");wr(0,8);
$display("PASS result retained until explicit acknowledgment and next rejection delivered");
wr(20,32'hdeadbeef);wr(28,32'hcafebabe);cfg_run=0;life=1;
repeat(10)@(negedge hdm_clk);if(cfg_secrets_scrubbed)$fatal(1,"stopped cfg clock falsely acknowledged secret cleanup");
if(dut.stage[20]==0)$fatal(1,"clock-stop test did not retain staged secret");cfg_run=1;repeat(10)@(negedge cfg_clk);
if(!cfg_secrets_scrubbed)$fatal(1,"actual secret scrub was not acknowledged");
if(installed||k2_key!=0)$fatal(1,"external revoke retained HDM authority");
for(integer i=0;i<68;i++)if(dut.stage[i]!=0)$fatal(1,"external revoke retained staging %0d",i);
wr(20,33);wr(0,4);wr(0,1);repeat(10)@(negedge cfg_clk);if(installed||cv||dut.written!=0)$fatal(1,"external revoke accepted commands");
// Completion housekeeping remains possible under a held lifecycle close.
@(negedge hdm_clk);completion_valid=1;@(negedge hdm_clk);completion_valid=0;repeat(20)@(negedge cfg_clk);
if(!dut.snapshot_valid)$fatal(1,"held revoke result was lost");wr(0,8);repeat(10)@(negedge cfg_clk);
if(dut.snapshot_valid||dut.result_pending)$fatal(1,"held revoke prevented result acknowledgment");
life=0;repeat(10)@(negedge cfg_clk);wr(2,10);wr(3,0);wr(6,20);wr(7,0);for(integer i=28;i<36;i++)wr(i,32'(i+1));wr(0,4);
repeat(20)@(negedge cfg_clk);if(!installed)$fatal(1,"fresh install after external revoke failed");
$display("PASS external revoke staging scrub, authority removal, held command rejection, fresh install");
cfg_rst_n=0;#20;cfg_rst_n=1;repeat(10)@(negedge cfg_clk);cfg_address=4;#1;if(cfg_readdata[0])$fatal(1,"cfg reset retained installed authority");
$display("PASS partial commands, partial strobes, independent reset authority invalidation, fresh reinstall");$finish;
end
endmodule
