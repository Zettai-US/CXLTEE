`timescale 1ns/1ps
module tb_cxltee_cxltc001_native;
 logic clk=0;always #5 clk=~clk;
 logic rst_n=0,revoke=0,cv=0,cr,iv=0,ir,ov,orr=1,done,auth;
 logic [63:0] active=9,desc=9,res=1,idata=0,odata;
 logic [1023:0] header;
 logic [255:0] k1,k2;logic [95:0] nonce;logic [7:0] error;
 logic [63:0] source[0:543],expected[0:513];logic [1023:0] configmem[0:3];
 string fixtures,outputdir;integer cycles=0,outputs=0,fd,checks=0,res_counter=0;
 logic capture=0;logic [63:0] previous_actual,held_output;logic held_stall=0;
 logic bv=0,br,bfatal;logic [63:0] bd;
 cxltee_cxltc001_native_producer dut(.clk(clk),.rst_n(rst_n),.revoke(revoke),
 .context_valid(cv),.context_ready(cr),.active_generation(active),.descriptor_generation(desc),.reservation_id(res),
 .expected_header(header),.k1_key(k1),.k2_key(k2),.native_nonce(nonce),
 .in_valid(iv),.in_ready(ir),.in_data(idata),.out_valid(ov),.out_ready(orr),.out_data(odata),
 .done(done),.error_status(error),.k1_authenticated(auth));
 hdm_secure_record_parser baseline(.clk(clk),.rst_n(rst_n),.zeroize(1'b0),.clear_error(1'b0),
 .in_valid(bv),.in_ready(br),.in_data(bd),.record_valid(),.record_ready(1'b1),
 .record_session_id(),.record_epoch(),.record_direction(),.record_stream_id(),.record_sequence(),
 .record_length(),.record_nonce(),.record_aad(),.cipher_valid(),.cipher_ready(1'b1),
 .cipher_data(),.cipher_last(),.tag_valid(),.tag_ready(1'b1),.tag(),.fatal_error(bfatal),.error_status());
 always @(posedge clk) begin
  cycles<=cycles+1;if(cycles>5000000)$fatal(1,"TIMEOUT checks=%0d state=%d",checks,dut.state);
  if(held_stall && rst_n && !revoke && active==dut.generation && (!ov || odata!==held_output))$fatal(1,"output changed under stall");
  held_stall<=ov && !orr;held_output<=odata;
  if(ov && !auth)$fatal(1,"output before K1 authentication");
  if((dut.state==dut.ERECORD || dut.state==dut.EPLAIN || dut.state==dut.EOUT) && !auth)$fatal(1,"K2 admission before complete K1 authentication");
  if(ov && orr) begin
   if(odata!==expected[outputs])$fatal(1,"native mismatch %0d",outputs);
   if(capture && outputs%2==1) begin
    for(integer j=7;j>=0;j=j-1)$fwrite(fd,"%c",odata[j*8 +:8]);
    for(integer j=7;j>=0;j=j-1)$fwrite(fd,"%c",previous_actual[j*8 +:8]);
   end
   previous_actual<=odata;outputs<=outputs+1;
  end
 end
 task automatic mark(input string label);
  begin checks=checks+1;$display("COVER %s cycles=%0d",label,cycles);end
 endtask
 task automatic load_case(input string dir);
  begin
   $readmemh({dir,"/record.hex"},source);$readmemh({dir,"/expected.hex"},expected);
   $readmemh({dir,"/config.hex"},configmem);
   header=configmem[0];k1=configmem[1][255:0];k2=configmem[2][255:0];nonce=configmem[3][95:0];
  end
 endtask
 task automatic restore_context;
  begin header=configmem[0];k1=configmem[1][255:0];k2=configmem[2][255:0];nonce=configmem[3][95:0];desc=active;end
 endtask
 task automatic check_scrub;
  begin
   while(!cr)@(negedge clk);
   for(integer i=0;i<544;i=i+1)if(dut.raw[i]!==0)$fatal(1,"raw scrub %0d",i);
   for(integer i=0;i<64;i=i+1)if(dut.plain[i]!==0)$fatal(1,"plain scrub %0d",i);
   if(dut.key1!==0 || dut.key2!==0 || dut.hdr!==0 || dut.nonce2!==0)$fatal(1,"context scrub");
  end
 endtask
 task automatic admit(input logic [63:0] reservation,input bit reject);
  begin
   check_scrub();res=reservation;cv=1;@(negedge clk);cv=0;
   if(reject && (!done || error==0))$fatal(1,"descriptor unexpectedly accepted");
  end
 endtask
 task automatic fresh;
  begin outputs=0;orr=1;res_counter=res_counter+1;admit(64'(res_counter),0);end
 endtask
 task automatic send_record(input integer corrupt_word);
  begin
   for(integer i=0;i<544;i=i+1) begin
    while(!ir)@(negedge clk);iv=1;idata=source[i] ^ (i==corrupt_word ? 64'd1:64'd0);
    @(negedge clk);iv=0;
   end
  end
 endtask
 task automatic result(input bit success);
  begin
   while(!done)@(negedge clk);
   if(success) begin if(error!=0 || outputs!=514)$fatal(1,"success error=%h outputs=%0d",error,outputs);end
   else if(error==0 || outputs!=0)$fatal(1,"failure leaked outputs=%0d error=%h",outputs,error);
   check_scrub();
  end
 endtask
 task automatic recover;
  begin restore_context();fresh();send_record(-1);result(1);end
 endtask
 task automatic lifecycle(input integer phase,input integer mode);
  string pname,mname;
  begin
   fresh();
   if(phase==0)begin
    for(integer i=0;i<8;i=i+1)begin while(!ir)@(negedge clk);iv=1;idata=source[i];@(negedge clk);iv=0;end
    pname="K1_COLLECT";
   end else begin
    send_record(-1);
    case(phase)
     1:begin while(!(dut.state==dut.WAITDATA && dut.chunk==5))@(negedge clk);pname="K1_CRYPTO";end
     2:begin while(dut.state!=dut.AUTH)@(negedge clk);pname="K1_AUTH";end
     3:begin while(!(dut.state==dut.EPLAIN && dut.pwi==40))@(negedge clk);pname="K2_COLLECT";end
     4:begin while(!(dut.state==dut.EOUT && dut.enc.state==5'd9))@(negedge clk);pname="K2_CRYPTO";end
     5:begin while(outputs<512)@(negedge clk);orr=0;while(!ov)@(negedge clk);pname="TAG_LOW";end
     6:begin while(outputs<513)@(negedge clk);orr=0;while(!ov)@(negedge clk);pname="TAG_HIGH";end
    endcase
   end
   case(mode)
    0:begin rst_n=0;mname="RESET";end
    1:begin revoke=1;mname="REVOKE";end
    2:begin active=active+1;mname="GENERATION";end
   endcase
   #1;if(ov || ir)$fatal(1,"lifecycle interface remained open %s %s",pname,mname);
   @(negedge clk);rst_n=1;revoke=0;held_stall=0;orr=1;desc=active;
   check_scrub();recover();mark({mname,"_",pname,"_SCRUB_AND_RECOVERY"});
  end
 endtask
 initial begin
  if(!$value$plusargs("FIXTURES=%s",fixtures))fixtures="/tmp/cxltc001-vectors";
  if(!$value$plusargs("OUTPUT=%s",outputdir))outputdir=fixtures;
  load_case(fixtures);repeat(5)@(negedge clk);rst_n=1;
  for(integer i=0;i<8;i=i+1)begin bd=source[i];bv=1;@(negedge clk);end
  bv=0;if(!bfatal)$fatal(1,"existing v1 parser accepted CXLTC001");mark("BASELINE_EXISTING_V1_PARSER_REJECTS_REAL_CXLTC001");
  desc=8;res_counter=1;admit(1,1);desc=active;admit(1,1);mark("INVALID_GENERATION_BURNS_RESERVATION");
  header[0]=1;res_counter=2;admit(2,1);restore_context();admit(2,1);mark("INVALID_CANONICAL_HEADER_BURNS_RESERVATION");
  fresh();send_record(0);result(0);admit(64'(res_counter),1);mark("CORRUPT_HEADER_AND_CONSUMED_RESERVATION");
  fresh();send_record(16);result(0);mark("CORRUPT_CIPHERTEXT");
  fresh();send_record(528);result(0);mark("CORRUPT_TAG");
  fresh();send_record(543);result(0);mark("CORRUPT_PADDING");
  header[800]=~header[800];fresh();send_record(-1);result(0);restore_context();mark("WRONG_TRUSTED_CATALOG_IDENTITY");
  capture=1;fd=$fopen({outputdir,"/actual_cxltc.bin"},"wb");fresh();
  k1=0;k2=0;nonce=0;header=0;desc=99;res=999;send_record(-1);restore_context();
  fork
   begin result(1);end
   begin
    while(outputs<512)begin @(negedge clk);orr=(cycles%7!=0 && cycles%7!=1);end
    orr=0;repeat(5)@(negedge clk);orr=1;
    while(outputs<513)@(negedge clk);orr=0;repeat(5)@(negedge clk);orr=1;
    while(outputs<514)@(negedge clk);
   end
  join
  $fclose(fd);capture=0;mark("IMMUTABLE_CONTEXT_CIPHERTEXT_AND_BOTH_TAG_STALLS");
  for(integer c=0;c<3;c=c+1)begin
   load_case($sformatf("%s/case%0d",fixtures,c));
   capture=1;fd=$fopen($sformatf("%s/actual_cxltc_%0d.bin",outputdir,c),"wb");
   fresh();send_record(-1);result(1);$fclose(fd);capture=0;mark($sformatf("ACTUAL_STORAGESESSION_VERSION_%0d_NATIVE_NONCE_%0d",7+c,c+1));
  end
  for(integer mode=0;mode<3;mode=mode+1)
   for(integer phase=0;phase<7;phase=phase+1)lifecycle(phase,mode);
  $display("PASS CXLTC001 named_checks=%0d cycles=%0d timeout_limit=5000000",checks,cycles);$finish;
 end
endmodule
