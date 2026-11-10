`timescale 1ns/1ps
// Normative path uses real parser/authentication/AES/GHASH; no crypto mocks.
module tb_hdm_gpu_native;
logic clk=0; always #2 clk=~clk;
logic rst_n=0,clear_error=0,keys_valid=1,session_valid=1,session_update=0,session_revoke=0;
logic [255:0] k1_key=256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
logic [255:0] k2_key=256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
logic [63:0] session_id=64'h1122334455667788,initial_sequence=5,in_data,out_data;
logic [31:0] epoch=32'h01020304;logic direction=0;logic [15:0] stream_id=16'h1234;
logic in_valid=0,in_ready,out_valid,out_ready=1,session_ready,lifecycle_cleanup_done,record_done,record_rejected,fatal_error;
logic [23:0] error_status;
logic native_context_valid=0,native_context_ready;
logic [95:0] native_nonce=96'ha0a1a2a3a4a5a6a700000000;
logic [31:0] native_context_generation=7,native_key_generation=7;
logic [63:0] native_reservation_id=1;logic [15:0] native_context_length=4096;
`ifdef BASELINE_LEGACY
hdm_secure_record_translator dut(.clk(clk),.rst_n(rst_n),.clear_error(clear_error),.keys_valid(keys_valid),.session_valid(session_valid),.session_update(session_update),.session_revoke(session_revoke),.session_ready(session_ready),.lifecycle_cleanup_done(lifecycle_cleanup_done),.k1_key(k1_key),.k2_key(k2_key),.session_id(session_id),.initial_sequence(initial_sequence),.epoch(epoch),.direction(direction),.stream_id(stream_id),.in_valid(in_valid),.in_ready(in_ready),.in_data(in_data),.out_valid(out_valid),.out_ready(out_ready),.out_data(out_data),.record_done(record_done),.record_rejected(record_rejected),.fatal_error(fatal_error),.error_status(error_status));
`else
hdm_secure_record_translator #(.GPU_NATIVE_OUTPUT(1)) dut(.*);
`endif
logic [63:0] src[0:521],expected[0:513],got[0:1023];
int count=0,done_count=0,reject_count=0,cycles=0; bit allow_output=0,compare_output=1,auth_seen=0;
int tag_low_stalls=0,tag_high_stalls=0;
logic stalled=0;logic[63:0] held;
string fixtures,output_dir;
always @(posedge clk) begin
 if(rst_n)begin
 cycles++;
`ifndef BASELINE_LEGACY
 if(native_context_valid&&native_context_ready&&dut.native_context_legal)auth_seen=0;
`endif
 if(dut.record_accepted)auth_seen=1;
 if(dut.plain_valid&&!auth_seen)$fatal(1,"plaintext release before this record authentication");
 if(out_valid&&!auth_seen)$fatal(1,"output before K1 authentication");
 if(out_valid&&!out_ready&&count==512)tag_low_stalls++;
 if(out_valid&&!out_ready&&count==513)tag_high_stalls++;
 if(stalled && !session_revoke && !session_update && (!out_valid || out_data!==held))$fatal(1,"stalled output changed");
 stalled=out_valid&&!out_ready;held=out_data;
 if(out_valid)begin
  if(!allow_output)$fatal(1,"output before complete K1 authenticated input");
  if(out_ready)begin
   if(compare_output && (count>=514 || out_data!==expected[count]))$fatal(1,"native mismatch index=%0d got=%016h expected=%016h",count,out_data,expected[count]);
   got[count]=out_data;count++;
  end
 end
 if(record_done)done_count++;
 if(record_rejected)reject_count++;
 end else begin stalled=0;end
end
task automatic tick(input int n=1);repeat(n)@(negedge clk);endtask
task automatic configure;
 auth_seen=0;session_update=1;tick();session_update=0;
 for(int i=0;!session_ready&&i<5000;i++)tick();
 if(!session_ready)$fatal(1,"session timeout");
endtask
task automatic context_send(input int idx,input int reservation=1);
 native_nonce=96'ha0a1a2a3a4a5a6a700000000+96'(idx);native_reservation_id=64'(reservation);
`ifndef BASELINE_LEGACY
 for(int i=0;!native_context_ready&&i<5000;i++)tick();
 if(!native_context_ready)$fatal(1,"context timeout");
 native_context_valid=1;tick();native_context_valid=0;
`endif
endtask
task automatic send_word(input logic[63:0] word);
 in_data=word;in_valid=1;
 for(int i=0;!in_ready&&i<5000;i++)tick();
 if(!in_ready)$fatal(1,"input timeout count=%0d error=%h",count,error_status);
 tick();in_valid=0;
endtask
task automatic load_record(input int idx);
 $readmemh($sformatf("%s/input_%0d.mem",fixtures,idx),src);
 $readmemh($sformatf("%s/expected_%0d.mem",fixtures,idx),expected);
endtask
task automatic wait_done(input int target);
 for(int i=0;done_count<target&&i<50000;i++)tick();
 if(done_count!=target)$fatal(1,"record timeout done=%0d reject=%0d errors=%h",done_count,reject_count,error_status);
 if(count!=514)$fatal(1,"output length %0d",count);
endtask
task automatic dump_record(input int idx);
 int f,b; f=$fopen($sformatf("%s/actual_%0d.mem",output_dir,idx),"w");
 for(int i=0;i<514;i++)$fwrite(f,"%016h\n",got[i]);$fclose(f);
 f=$fopen($sformatf("%s/actual_%0d.bin",output_dir,idx),"wb");
 for(int i=0;i<514;i+=2)begin
  for(int j=7;j>=0;j--)begin b=int'(got[i+1]>>(j*8))&255;$fwrite(f,"%c",b);end
  for(int j=7;j>=0;j--)begin b=int'(got[i]>>(j*8))&255;$fwrite(f,"%c",b);end
 end
 $fclose(f);
endtask
task automatic success(input int idx,input int reservation);
 int target;target=done_count+1;count=0;tag_low_stalls=0;tag_high_stalls=0;allow_output=0;load_record(idx);context_send(idx,reservation);
 for(int i=0;i<522;i++)begin if(i==521)allow_output=1;send_word(src[i]);end
 // Stall each tag word separately and early ciphertext; check stability monitor.
 for(int lane=0;lane<514;lane++)begin
  for(int t=0;count<lane&&t<50000;t++)tick();
  if(lane==0||lane==100||lane>=512)begin out_ready=0;tick(9);out_ready=1;end
  for(int t=0;count==lane&&t<50000;t++)tick();
 end
 wait_done(target);
 if(tag_low_stalls<8||tag_high_stalls<8)$fatal(1,"tag stall coverage low=%0d high=%0d",tag_low_stalls,tag_high_stalls);
 dump_record(idx);tick(10);
 $display("PASS native exact ciphertext/tag record %0d",idx);
endtask
task automatic invalid_contexts;
 int before_reject;before_reject=reject_count;
 native_context_generation=8;context_send(0,10);tick(3);
 if(reject_count!=before_reject+1 || in_ready || !error_status[22])$fatal(1,"generation context accepted");
 // Updating the live generation input cannot change the captured key snapshot.
 native_key_generation=8;native_context_generation=8;context_send(0,11);tick(3);
 if(reject_count!=before_reject+2 || in_ready)$fatal(1,"generation snapshot changed without session update");
 native_key_generation=7;native_context_generation=7;native_context_length=64;context_send(0,12);tick(3);
 if(reject_count!=before_reject+3 || in_ready)$fatal(1,"bad context length accepted");
 native_context_length=4096;context_send(0,12);tick(3);
 if(reject_count!=before_reject+4 || in_ready)$fatal(1,"burned reservation replay accepted");
 $display("PASS invalid generation/length/burned reservation and snapshot");
 success(0,13);
 before_reject=reject_count;context_send(1,13);tick(3);
 if(reject_count!=before_reject+1 || in_ready)$fatal(1,"completed reservation replay accepted");
 $display("PASS completed reservation replay");
endtask

task automatic negative_record(input int kind);
 int r0,d0,total;total=522; r0=reject_count;d0=done_count;count=0;allow_output=0;
 configure();load_record(0);context_send(0,1);
 if(kind==0)src[30]^=64'h1;
 if(kind==1)src[520]^=64'h1;
 if(kind==2)src[0]^=64'h1;
 // AAD tamper that leaves parser fields legal but changes the bound session ID.
 if(kind==3)src[1]^=64'h1;
 if(kind==4)begin src[3]=4;src[5]=4;end
 if(kind==5)begin $readmemh($sformatf("%s/input_short.mem",fixtures),src,0,17);total=18;end
 for(int j=0;j<total;j++)begin
  in_valid=1;in_data=src[j];
  for(int k=0;!in_ready && reject_count==r0 && !fatal_error && k<5000;k++)tick();
  if(reject_count!=r0 || fatal_error)begin in_valid=0;break;end
  if(!in_ready)$fatal(1,"negative ingress timeout kind=%0d",kind);
  tick();in_valid=0;
 end
 for(int k=0;reject_count==r0&&!fatal_error&&k<30000;k++)tick();
 tick(20);
 if(count!=0||done_count!=d0|| (reject_count==r0&&!fatal_error))$fatal(1,"negative escaped kind=%0d",kind);
 if(in_ready)$fatal(1,"negative context not burned kind=%0d",kind);
 $display("PASS rejected storage tamper/replay case %0d",kind);
 configure();success(0,1);
endtask

task automatic continuous_boundary(input bit bad_tag);
 int old_done,old_reject;old_done=done_count;old_reject=reject_count;
 configure();load_record(0);count=0;allow_output=!bad_tag;context_send(0,1);
 if(bad_tag)src[521]^=64'h1;
 for(int i=0;i<522;i++)send_word(src[i]);
 // Keep the next source header continuously presented before K1 verdict,
 // throughout output or rejection, and until a fresh trusted reservation.
 in_valid=1;in_data=64'h0000080143584c54;
 for(int t=0;t<50000;t++)begin
  if(in_ready)$fatal(1,"continuous source crossed native reservation boundary badtag=%0d",bad_tag);
  tick();
  if((!bad_tag&&done_count>old_done)||(bad_tag&&reject_count>old_reject))break;
 end
 for(int t=0;t<30;t++)begin
  if(in_ready)$fatal(1,"completed native reservation reopened ingress badtag=%0d",bad_tag);
  tick();
 end
 in_valid=0;
 if(bad_tag)begin
  if(count||done_count!=old_done||reject_count!=old_reject+1)$fatal(1,"bad boundary verdict");
 end else begin
  if(count!=514||done_count!=old_done+1)$fatal(1,"good boundary verdict");
 end
 success(bad_tag?0:1,2);
 $display("PASS continuous source boundary badtag=%0d and fresh-context recovery",bad_tag);
endtask

task automatic accepted_record_replay;
 int old_reject,old_done;
 configure();success(0,1);old_reject=reject_count;old_done=done_count;
 count=0;allow_output=0;load_record(0);context_send(1,2);
 for(int j=0;j<522;j++)begin
  in_valid=1;in_data=src[j];
  for(int t=0;!in_ready&&reject_count==old_reject&&t<5000;t++)tick();
  if(reject_count!=old_reject)begin in_valid=0;break;end
  if(!in_ready)$fatal(1,"accepted replay ingress timeout");
  tick();in_valid=0;
 end
 for(int t=0;reject_count==old_reject&&t<30000;t++)tick();
 if(reject_count!=old_reject+1||done_count!=old_done||count||in_ready)$fatal(1,"accepted seq5 replay escaped/burn failed");
 tick(20);success(1,3);
 $display("PASS exact previously accepted seq5 replay rejected and reservation burned");
endtask

// State encodings from real decrypt/encrypt enums: K1 WAIT_PLAINTEXT=9;
// K2 COLLECT=3, WAIT_DATA=9. State-qualified observations only, never forced.
task automatic lifecycle_abort(input int phase,input bit reset_event);
 int old_done,stopped_count;
 configure();load_record(0);count=0;allow_output=0;context_send(0,1);old_done=done_count;
 if(phase==0)begin
  for(int i=0;i<80;i++)send_word(src[i]);
 end else begin
  for(int i=0;i<522;i++)begin if(i==521)allow_output=1;send_word(src[i]);end
  if(phase==1)begin
   for(int t=0;dut.u_decrypt.state!=4'd9&&t<40000;t++)tick();
   if(dut.u_decrypt.state!=4'd9)$fatal(1,"K1 crypto state not reached");
  end else if(phase==5 || phase==6)begin
   for(int t=0;(phase==5 ? (dut.u_encrypt.state!=5'd3 || dut.u_encrypt.input_word_count<16'd16) : dut.u_encrypt.state!=5'd9)&&t<40000;t++)tick();
   if(phase==5 && (dut.u_encrypt.state!=5'd3 || dut.u_encrypt.input_word_count<16'd16))$fatal(1,"K2 collection state not reached");
   if(phase==6 && dut.u_encrypt.state!=5'd9)$fatal(1,"K2 crypto state not reached");
   $display("COVER real K2 state phase=%0d state=%0d words=%0d reset=%0d",phase,dut.u_encrypt.state,dut.u_encrypt.input_word_count,reset_event);
  end
  else begin
   out_ready=0;
   for(int t=0;!out_valid&&t<40000;t++)tick();
   if(!out_valid)$fatal(1,"abort output wait");
   if(phase>=3)begin
    out_ready=1;
    for(int t=0;count<(phase==3?512:513)&&t<10000;t++)tick();
    out_ready=0;tick(3);
   end
  end
 end
 if(reset_event)rst_n=0;else session_revoke=1;
 tick();
 if(out_valid||in_ready)$fatal(1,"lifecycle interface remains open");
 stopped_count=count;tick(12);
 if(count!=stopped_count||done_count!=old_done)$fatal(1,"aborted output completed");
 if(reset_event)rst_n=1;else session_revoke=0;
 tick(10);configure();out_ready=1;success(0,1);
 $display("PASS lifecycle abort phase=%0d reset=%0d and clean recovery",phase,reset_event);
endtask

initial begin
 if(!$value$plusargs("FIXTURES=%s",fixtures))$fatal(1,"FIXTURES required");
 if(!$value$plusargs("OUTPUT=%s",output_dir))output_dir=fixtures;
 tick(5);rst_n=1;tick(5);configure();success(0,1);
`ifndef BASELINE_LEGACY
  success(1,2);success(2,3);
 continuous_boundary(0);continuous_boundary(1);accepted_record_replay();
 configure();invalid_contexts();
 for(int kind=0;kind<6;kind++)negative_record(kind);
 for(int phase=0;phase<7;phase++)begin lifecycle_abort(phase,0);lifecycle_abort(phase,1);end
`endif
 $display("PASS tb_hdm_gpu_native");$finish;
end
initial begin #20000000;$fatal(1,"global timeout");end
endmodule
