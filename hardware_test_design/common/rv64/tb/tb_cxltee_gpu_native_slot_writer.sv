`timescale 1ns/1ps
module tb_cxltee_gpu_native_slot_writer;
  logic clk=0; always #5 clk=~clk;
  logic rst_n=0,session_valid=1,revoke=0;
  logic [31:0] active_generation=7,desc_generation=7;
  logic desc_valid=0,desc_ready;
  logic [31:0] desc_cipher_addr=32'h10000,desc_tag_addr=32'h20000;
  logic [63:0] desc_reservation_id=1;
  logic [15:0] desc_length=4096;
  logic s_valid=0,s_ready,s_last=0,record_abort=0;
  logic [63:0] s_data=0;
  logic [3:0] m_awid,m_bid=0;
  logic [31:0] m_awaddr;
  logic [7:0] m_awlen;
  logic [2:0] m_awsize;
  logic [1:0] m_awburst,m_bresp=0;
  logic m_awvalid,m_awready=1,m_wvalid,m_wready=1,m_wlast,m_bvalid=0,m_bready;
  logic [511:0] m_wdata;
  logic [63:0] m_wstrb;
  logic completion,rejected,quarantined,cleanup_done;
  logic [63:0] completion_reservation_id;
  int aw_count=0,w_count=0,b_count=0,done_count=0;
  bit automatic_response=1,check_payload=1;
  cxltee_gpu_native_slot_writer #(.ADDR_WIDTH(32),.ID_WIDTH(4)) dut(.*);
  function automatic logic [63:0] native_word(input logic [63:0] value);
    for(int b=0;b<8;b++)native_word[8*b+:8]=value[8*(7-b)+:8];
  endfunction
  always @(posedge clk) begin
    if (!rst_n) begin aw_count<=0;w_count<=0;b_count<=0;done_count<=0;m_bvalid<=0; end
    else begin
      if (m_awvalid&&m_awready) begin
        assert(m_awid==0 && m_awlen==0 && m_awsize==6 && m_awburst==1) else $fatal(1,"AW attributes");
        assert(m_awaddr==(aw_count==64?desc_tag_addr:desc_cipher_addr+64*aw_count)) else $fatal(1,"AW address %d",aw_count);
        aw_count<=aw_count+1;
      end
      if(m_wvalid&&m_wready) begin
        assert(m_wlast) else $fatal(1,"missing WLAST");
        if(check_payload) begin
          if(w_count<64) begin
            assert(m_wstrb=='1) else $fatal(1,"cipher strobe");
            for(int j=0;j<8;j++) assert(m_wdata[64*j+:64]==native_word(64'(w_count)*8+(64'(j)^64'd1))) else $fatal(1,"cipher word %d",w_count*8+j);
          end else begin
            assert(m_wstrb==64'hffff && m_wdata[127:0]=={native_word(64'd512),native_word(64'd513)} && m_wdata[511:128]==0) else $fatal(1,"tag layout");
          end
        end
        w_count<=w_count+1;
        if(automatic_response)m_bvalid<=1;
      end
      if(m_bvalid&&m_bready) begin m_bvalid<=0;b_count<=b_count+1; end
      if(desc_ready||quarantined)begin
        for(int i=0;i<514;i++)assert(dut.private_words[i]==0)else $fatal(1,"private buffer not scrubbed at index %0d",i);
      end
      if(completion)begin assert(b_count==65) else $fatal(1,"early publication");done_count<=done_count+1;end
    end
  end
  task automatic tick(input int n=1); repeat(n) @(negedge clk); endtask
  task automatic reset;
    rst_n=0;revoke=0;session_valid=1;desc_valid=0;s_valid=0;s_last=0;record_abort=0;
    m_awready=1;m_wready=1;m_bid=0;m_bresp=0;automatic_response=1;check_payload=1;
    desc_cipher_addr='h10000;desc_tag_addr='h20000;desc_generation=7;desc_length=4096;
    tick(3);rst_n=1;tick(3);
  endtask
  task automatic descriptor(input bit accepted=1);
    assert(desc_ready) else $fatal(1,"descriptor not ready");
    desc_valid=1;tick();
    if(!accepted)assert(rejected)else $fatal(1,"bad descriptor not rejected");
    desc_valid=0;tick();
  endtask
  task automatic stream(input int count=514,input int last_at=513);
    for(int i=0;i<count;i++)begin
      s_valid=1;s_data=64'(i);s_last=(i==last_at);
      do tick();while(!s_ready && i<count-1); // state changes after final transfer
    end
    s_valid=0;s_last=0;
  endtask
  task automatic wait_aw;
    for(int i=0;i<100;i++)begin if(m_awvalid)return;tick();end
    $fatal(1,"AW timeout");
  endtask
  task automatic wait_finish;
    for(int i=0;i<1000;i++)begin if(done_count==1)return;tick();end
    $fatal(1,"completion timeout");
  endtask
  initial begin
    reset();descriptor();stream();wait_finish();
    assert(aw_count==65&&w_count==65&&b_count==65&&completion_reservation_id==1)else $fatal(1,"successful slot counters");
    $display("PASS slot exact bytes/address/strobes and publication");
    reset();desc_cipher_addr='h10001;descriptor(0);tick(4);assert(aw_count==0&&desc_ready)else $fatal(1,"alignment");
    reset();desc_tag_addr=desc_cipher_addr;descriptor(0);tick(4);assert(aw_count==0&&desc_ready)else $fatal(1,"overlap");
    reset();desc_generation=8;descriptor(0);tick(4);assert(aw_count==0&&desc_ready)else $fatal(1,"generation");
    reset();desc_length=4088;descriptor(0);tick(4);assert(aw_count==0&&desc_ready)else $fatal(1,"length");
    reset();desc_cipher_addr=32'hfffff000;descriptor(0);tick(4);assert(aw_count==0&&desc_ready)else $fatal(1,"overflow");
    $display("PASS descriptor rejects align/overlap/generation/length/overflow");
    reset();descriptor();stream(10,9);tick(5);assert(aw_count==0&&done_count==0&&desc_ready)else $fatal(1,"early termination");
    reset();descriptor();stream(514,-1);tick(5);assert(aw_count==0&&done_count==0&&desc_ready)else $fatal(1,"late termination");
    reset();descriptor();stream(10,-1);record_abort=1;tick();record_abort=0;tick(5);assert(aw_count==0&&desc_ready)else $fatal(1,"partial abort");
    reset();descriptor();stream(10,-1);revoke=1;tick(5);assert(aw_count==0&&done_count==0&&!quarantined)else $fatal(1,"preAW revoke");
    reset();descriptor();stream();revoke=1;tick(5);assert(aw_count==0&&done_count==0&&!quarantined)else $fatal(1,"sealed preAW revoke");
    $display("PASS private malformed/partial/revoked records produce zero writes and scrub");
    reset();descriptor();automatic_response=0;stream();
    while(!m_bready)tick();m_bvalid=1;tick();revoke=1;tick(5);
    assert(aw_count==1&&w_count==1&&b_count==1&&quarantined&&done_count==0)else $fatal(1,"between-lines revoke quarantine");
    $display("PASS revoke between acknowledged lines quarantines partial external slot");
    for(int phase=0;phase<3;phase++)begin
      reset();descriptor();
      if(phase==0)m_awready=0;
      if(phase==1)m_wready=0;
      if(phase==2)automatic_response=0;
      stream();wait_aw();
      if(phase>0)begin while(!m_wvalid)tick();end
      if(phase==2)begin while(!m_bready)tick();end
      revoke=1;tick(5);
      assert(!cleanup_done)else $fatal(1,"cleanup before AXI drain");
      if(phase==0)assert(m_awvalid&&aw_count==0)else $fatal(1,"withdrawn AW obligation");
      if(phase==1)assert(m_wvalid&&w_count==0)else $fatal(1,"withdrawn W obligation");
      m_awready=1;m_wready=1;
      if(phase==2)m_bvalid=1;
      tick(20);
      assert(quarantined&&cleanup_done&&done_count==0&&aw_count==1&&w_count==1&&b_count==1&&!desc_ready)else $fatal(1,"revoke drain phase%d",phase);
    end
    $display("PASS revoke drains AW/W/B stalls and quarantines");
    for(int failure=0;failure<2;failure++)begin
      reset();descriptor();if(failure==0)m_bresp=2;else m_bid=1;
      stream();tick(30);assert(quarantined&&cleanup_done&&done_count==0&&aw_count==1)else $fatal(1,"response containment");
    end
    $display("PASS BRESP and BID fail closed");
    reset();descriptor();stream();
    while(b_count<65)tick();revoke=1;tick(5);
    assert(done_count==0&&quarantined)else $fatal(1,"revoke before publication observation");
    $display("PASS final response revoke suppresses pending publication and quarantines");
    reset();descriptor();m_awready=0;stream();wait_aw();tick(5);m_awready=1;m_wready=0;while(!m_wvalid)tick();tick(5);m_wready=1;wait_finish();
    $display("PASS clean reset recovery and successful AW/W stalls");
    $display("PASS tb_cxltee_gpu_native_slot_writer");$finish;
  end
  initial begin #1000000;$fatal(1,"global timeout");end
endmodule
