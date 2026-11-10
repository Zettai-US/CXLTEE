`timescale 1ns/1ps
// Actual parser, replay gate, K1 authentication/decryption, K2 native encryption,
// and slot writer. Public synthetic fixtures only; no GPU or vendor IP model.
module tb_cxltee_gpu_native_pipeline;
  logic clk=0;always #2 clk=~clk;
  logic rst_n=0,clear_error=0,keys_valid=1,session_valid=1,session_update=0,session_revoke=0;
  logic [255:0] k1_key=256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
  logic [255:0] k2_key=256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
  logic [63:0] session_id=64'h1122334455667788,initial_sequence=5,in_data=0,out_data;
  logic [31:0] epoch=32'h01020304;
  logic direction=0;logic [15:0] stream_id=16'h1234;
  logic in_valid=0,in_ready,out_valid,out_ready,session_ready,lifecycle_cleanup_done,record_done,record_rejected,fatal_error;
  logic [23:0] error_status;
  logic native_context_valid=0,native_context_ready;
  logic [95:0] native_nonce=96'ha0a1a2a3a4a5a6a700000000;
  logic [31:0] native_context_generation=7,native_key_generation=7;
  logic [63:0] native_reservation_id=1;
  logic [15:0] native_context_length=4096;


  
  logic [31:0] desc_cipher_addr='h10000,desc_tag_addr='h20000;
  logic [3:0] m_awid,m_bid=0;
  logic [31:0] m_awaddr;
  logic [7:0] m_awlen;
  logic [2:0] m_awsize;
  logic [1:0] m_awburst,m_bresp=0;
  logic m_awvalid,m_awready,m_wvalid,m_wready,m_wlast,m_bvalid=0,m_bready;
  logic [511:0] m_wdata;
  logic [63:0] m_wstrb;
  logic completion,rejected,quarantined;
  logic [63:0] completion_reservation_id;
  int output_count=0,aw_count=0,w_count=0,b_count=0,done_count=0,reject_count=0,published=0,cycle=0,b_delay=0;
  logic [31:0] accepted_addr,bound_cipher_addr='h10000,bound_tag_addr='h20000;
  logic [63:0] bound_reservation_id=1;
  bit hold_aw=0,hold_w=0,hold_b=0;
  logic [63:0] source[0:521];
  byte unsigned expected_bytes[0:4111],cipher_bytes[0:4095],tag_bytes[0:63];
  string fixtures,output_dir;
  cxltee_gpu_native_pipeline #(.ADDR_WIDTH(32)) pipeline(
    .clk(clk),.rst_n(rst_n),.clear_error(clear_error),.keys_valid(keys_valid),.k1_key(k1_key),.k2_key(k2_key),
    .session_valid(session_valid),.session_update(session_update),.session_revoke(session_revoke),
    .session_ready(session_ready),.lifecycle_cleanup_done(lifecycle_cleanup_done),
    .session_id(session_id),.epoch(epoch),.direction(direction),.stream_id(stream_id),.initial_sequence(initial_sequence),
    .native_key_generation(native_key_generation),.context_valid(native_context_valid),.context_ready(native_context_ready),
    .native_nonce(native_nonce),.context_generation(native_context_generation),.reservation_id(native_reservation_id),
    .context_length(native_context_length),.cipher_addr(desc_cipher_addr),.tag_addr(desc_tag_addr),
    .in_valid(in_valid),.in_ready(in_ready),.in_data(in_data),
    .record_done(record_done),.record_rejected(record_rejected),.fatal_error(fatal_error),.error_status(error_status),
    .m_awid(m_awid),.m_awaddr(m_awaddr),.m_awlen(m_awlen),.m_awsize(m_awsize),.m_awburst(m_awburst),.m_awvalid(m_awvalid),.m_awready(m_awready),
    .m_wdata(m_wdata),.m_wstrb(m_wstrb),.m_wlast(m_wlast),.m_wvalid(m_wvalid),.m_wready(m_wready),
    .m_bid(m_bid),.m_bresp(m_bresp),.m_bvalid(m_bvalid),.m_bready(m_bready),
    .completion(completion),.completion_reservation_id(completion_reservation_id),.slot_rejected(rejected),.quarantined(quarantined));
  // Read-only monitors: all normative traffic enters the public wrapper ports.
  assign out_valid=pipeline.native_out_valid;
  assign out_ready=pipeline.native_out_ready;
  assign out_data=pipeline.native_out_data;
  // Independent DDR-side backpressure, including delayed write responses.
  assign m_awready=(cycle%7==0)&&!hold_aw;
  assign m_wready=(cycle%11==0)&&!hold_w;
  always @(posedge clk)begin
    if(!rst_n)begin
      output_count<=0;aw_count<=0;w_count<=0;b_count<=0;done_count<=0;reject_count<=0;published<=0;cycle<=0;b_delay<=0;m_bvalid<=0;
      accepted_addr<=0;
      foreach(cipher_bytes[i])cipher_bytes[i]<=0;
      foreach(tag_bytes[i])tag_bytes[i]<=0;
    end else begin
      cycle<=cycle+1;
      if(out_valid&&out_ready)output_count<=output_count+1;
      if(record_done)done_count<=done_count+1;
      if(record_rejected)reject_count<=reject_count+1;
      if(m_awvalid&&m_awready)begin
        assert(output_count==514)else $fatal(1,"DDR AW before complete private native record");
        assert(m_awaddr==(aw_count==64?bound_tag_addr:bound_cipher_addr+32'(64*aw_count)))else $fatal(1,"slot address");
        assert(m_awid==0&&m_awlen==0&&m_awsize==6&&m_awburst==1)else $fatal(1,"AXI attributes");
        accepted_addr<=m_awaddr;aw_count<=aw_count+1;
      end
      if(m_wvalid&&m_wready)begin
        assert(m_wlast&&aw_count==w_count+1)else $fatal(1,"AXI ownership");
        if(w_count<64)begin
          assert(m_wstrb=='1)else $fatal(1,"cipher byte enables");
          for(int j=0;j<64;j++)begin
            assert(m_wdata[j*8+:8]===expected_bytes[w_count*64+j])else $fatal(1,"native memory byte %0d got=%02h expected=%02h",w_count*64+j,m_wdata[j*8+:8],expected_bytes[w_count*64+j]);
            cipher_bytes[int'(accepted_addr-bound_cipher_addr)+j]<=m_wdata[j*8+:8];
          end
        end else begin
          assert(m_wstrb==64'hffff&&m_wdata[511:128]==0)else $fatal(1,"tag byte enables and upper zero");
          for(int j=0;j<16;j++)begin
            assert(m_wdata[j*8+:8]===expected_bytes[4096+j])else $fatal(1,"native tag byte %0d",j);
            tag_bytes[j]<=m_wdata[j*8+:8];
          end
        end
        w_count<=w_count+1;b_delay<=9;
      end
      if(b_delay>1)b_delay<=b_delay-1;
      if(b_delay==1&&!hold_b)begin b_delay<=0;m_bvalid<=1;end
      if(m_bvalid&&m_bready)begin m_bvalid<=0;b_count<=b_count+1;end
      if(completion)begin
        assert(b_count==65&&done_count==1&&completion_reservation_id==bound_reservation_id)else $fatal(1,"premature publication");
        published<=published+1;
      end
    end
  end
  task automatic tick(input int n=1);repeat(n)@(negedge clk);endtask
  task automatic reset_and_configure;
    rst_n=0;in_valid=0;native_context_valid=0;session_update=0;session_revoke=0;
    hold_aw=0;hold_w=0;hold_b=0;m_bresp=0;m_bid=0;
    desc_cipher_addr='h10000;desc_tag_addr='h20000;native_context_generation=7;
    native_context_length=4096;native_key_generation=7;
    tick(5);rst_n=1;tick(5);session_update=1;tick();session_update=0;
    for(int i=0;!session_ready&&i<5000;i++)tick();
    assert(session_ready)else $fatal(1,"session startup timeout");
  endtask
  task automatic load(input int idx);
    int f,n;
    $readmemh($sformatf("%s/input_%0d.mem",fixtures,idx),source);
    f=$fopen($sformatf("%s/expected_%0d.bin",fixtures,idx),"rb");
    assert(f!=0)else $fatal(1,"missing expected binary");
    n=$fread(expected_bytes,f);$fclose(f);assert(n==4112)else $fatal(1,"fixture binary size");
    native_nonce=96'ha0a1a2a3a4a5a6a700000000+96'(idx);
    native_reservation_id=(64'(idx)+64'd1);
  endtask
  task automatic reserve;
    assert(native_context_ready)else $fatal(1,"reservation readiness");
    bound_cipher_addr=desc_cipher_addr;bound_tag_addr=desc_tag_addr;bound_reservation_id=native_reservation_id;
    native_context_valid=1;tick();native_context_valid=0;
  endtask
  task automatic send;
    int starting_rejects;starting_rejects=reject_count;
    for(int i=0;i<522;i++)begin
      if(reject_count!=starting_rejects)break;
      in_data=source[i];in_valid=1;
      for(int j=0;!in_ready&&reject_count==starting_rejects&&j<10000;j++)tick();
      if(reject_count!=starting_rejects)break;
      assert(in_ready)else $fatal(1,"ingress timeout word %0d errors=%h",i,error_status);
      tick();in_valid=0;
    end
    in_valid=0;
  endtask
  task automatic dump(input int idx);
    int f;
    f=$fopen($sformatf("%s/pipeline_%0d.bin",output_dir,idx),"wb");
    assert(f!=0)else $fatal(1,"pipeline output file");
    foreach(cipher_bytes[i])$fwrite(f,"%c",cipher_bytes[i]);
    for(int i=0;i<16;i++)$fwrite(f,"%c",tag_bytes[i]);
    $fclose(f);
  endtask
  initial begin
    if(!$value$plusargs("FIXTURES=%s",fixtures))$fatal(1,"FIXTURES required");
    if(!$value$plusargs("OUTPUT=%s",output_dir))output_dir=fixtures;
    // Every public context handshake burns its increasing reservation ID,
    // including rejected descriptors. Only a new greater ID may recover.
    for(int kind=0;kind<4;kind++)begin
      reset_and_configure();load(0);
      case(kind)
        0:desc_cipher_addr='h10001;
        1:desc_tag_addr=desc_cipher_addr;
        2:native_context_generation=8;
        3:native_context_length=4088;
      endcase
      assert(native_context_ready)else $fatal(1,"invalid-context admission readiness");
      native_context_valid=1;tick();native_context_valid=0;tick(5);
      assert(reject_count==1&&native_context_ready&&aw_count==0&&output_count==0)else $fatal(1,"atomic invalid context kind%0d",kind);
      desc_cipher_addr='h10000;desc_tag_addr='h20000;native_context_generation=7;native_context_length=4096;
      reserve();tick(5);
      assert(reject_count==2&&native_context_ready&&aw_count==0&&output_count==0)else $fatal(1,"reused invalid-context reservation was not burned kind%0d",kind);
      native_reservation_id=2;reserve();send();
      for(int i=0;published==0&&i<100000;i++)tick();
      assert(published==1)else $fatal(1,"greater reservation failed after reject");
    end
    $display("PASS atomic wrapper rejects alignment/overlap/generation/length before child admission");
    for(int n=0;n<3;n++)begin
      reset_and_configure();load(n);initial_sequence=(64'd5+64'(n));
      // Initial sequence is snapshotted during configuration, not read live.
      session_update=1;tick();session_update=0;
      for(int i=0;!session_ready&&i<5000;i++)tick();assert(session_ready)else $fatal(1,"session refresh");
      reserve();native_key_generation=9;
      desc_cipher_addr='h30000;desc_tag_addr='h40000;native_reservation_id=999;
      native_nonce='1;send();
      for(int i=0;published==0&&i<100000;i++)tick();
      assert(published==1&&w_count==65&&!quarantined)else $fatal(1,"pipeline completion %d errors=%h",n,error_status);
      native_key_generation=7;dump(n);$display("PASS composed real K1/K2 native slot record %0d, 4112 exact standard bytes, 65 acknowledged writes",n);
    end
    for(int kind=0;kind<3;kind++)begin
      initial_sequence=5;reset_and_configure();load(0);
      case(kind)0:source[40]^=1;1:source[520]^=1;2:source[1]^=1;endcase
      reserve();send();
      for(int i=0;reject_count==0&&i<50000;i++)tick();
      tick(100);
      assert(reject_count!=0&&output_count==0&&aw_count==0&&w_count==0&&published==0)else $fatal(1,"tampered source escaped kind%d",kind);
      $display("PASS composed tampered input kind %0d: zero native output and zero DDR writes",kind);
    end
    // Exercise lifecycle boundaries through the synthesized wrapper, with
    // the real authenticated native record fully buffered before AW.
    for(int event_kind=0;event_kind<2;event_kind++)begin
      for(int phase=0;phase<3;phase++)begin
        initial_sequence=5;reset_and_configure();load(0);reserve();
        hold_aw=(phase==0);hold_w=(phase==1);hold_b=(phase==2);send();
        for(int i=0;i<100000;i++)begin
          if((phase==0&&m_awvalid)||(phase==1&&m_wvalid)||(phase==2&&m_bready))break;
          tick();
        end
        assert((phase==0&&m_awvalid)||(phase==1&&m_wvalid)||(phase==2&&m_bready))else $fatal(1,"lifecycle stall timeout");
        if(event_kind==0)session_revoke=1;else session_update=1;
        tick();session_update=0;tick(100);
        assert(!lifecycle_cleanup_done&&!completion&&published==0&&!native_context_ready)else $fatal(1,"wrapper cleanup/publication before AXI drain");
        if(phase==0)assert(m_awvalid&&aw_count==0)else $fatal(1,"wrapper withdrew stalled AW");
        if(phase==1)assert(m_wvalid&&w_count==0)else $fatal(1,"wrapper withdrew stalled W");
        hold_aw=0;hold_w=0;hold_b=0;
        for(int i=0;!quarantined&&i<10000;i++)tick();
        assert(quarantined&&aw_count==1&&w_count==1&&b_count==1&&published==0&&!native_context_ready)else $fatal(1,"wrapper lifecycle quarantine");
        session_revoke=1;
        for(int i=0;!lifecycle_cleanup_done&&i<10000;i++)tick();
        assert(lifecycle_cleanup_done)else $fatal(1,"aggregate cleanup timeout");
        for(int j=0;j<514;j++)assert(pipeline.writer.private_words[j]==0)else $fatal(1,"wrapper private cleanup");
        session_revoke=0;native_context_valid=1;tick(5);native_context_valid=0;
        assert(!native_context_ready&&published==0&&aw_count==1)else $fatal(1,"quarantined wrapper reused descriptor");
        $display("PASS composed lifecycle event=%0d AW/W/B phase=%0d drains then scrubs/quarantines",event_kind,phase);
      end
    end
    for(int bad_response=0;bad_response<2;bad_response++)begin
      initial_sequence=5;reset_and_configure();load(0);reserve();
      if(bad_response==0)m_bresp=2;else m_bid=1;send();
      for(int i=0;!quarantined&&i<100000;i++)tick();
      assert(quarantined&&published==0&&aw_count==1&&b_count==1&&!native_context_ready)else $fatal(1,"composed response failure escaped");
      $display("PASS composed bad response kind=%0d suppresses publication and next context",bad_response);
    end
    initial_sequence=5;reset_and_configure();load(0);reserve();send();
    for(int i=0;b_count<64&&i<100000;i++)tick();
    assert(b_count==64)else $fatal(1,"final response setup");hold_b=1;
    for(int i=0;!m_bready&&i<10000;i++)tick();
    assert(m_bready)else $fatal(1,"final response stall");hold_b=0;
    for(int i=0;b_count<65&&i<10000;i++)tick();
    assert(b_count==65)else $fatal(1,"final B timeout");session_revoke=1;tick(100);
    assert(quarantined&&published==0&&lifecycle_cleanup_done&&!native_context_ready)else $fatal(1,"composed pending publication revoke");
    $display("PASS composed final-B publication race remains unpublished and quarantined");
    initial_sequence=5;reset_and_configure();load(0);reserve();send();
    for(int i=0;published==0&&i<100000;i++)tick();
    assert(published==1&&!quarantined&&aw_count==65)else $fatal(1,"composed reset recovery");
    $display("PASS composed fresh qualified reset recovery");
    $display("PASS tb_cxltee_gpu_native_pipeline");$finish;
  end
  initial begin #20000000;$fatal(1,"pipeline global timeout");end
endmodule
