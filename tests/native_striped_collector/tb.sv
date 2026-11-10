// Collector protocol unit test only. This public behavioral scalar test double
// checks ordered replay and models 65 downstream completions; it does NOT
// implement/authenticate K1/K2 and is never included in production source lists.
module tb;
 logic clk=0; always #5 clk=~clk;
 logic rst=0, revoke=0, enable=1, transport_busy=0;
 logic [1:0] pending=0;
 logic cfg_write=0,cfg_read=0;logic [11:0] cfg_address=0;logic [31:0] cfg_writedata=1;logic [3:0] cfg_byteenable=15;
 wire cfg_ready;wire [31:0] cfg_readdata;
 logic [1:0][7:0] awid=0;logic [1:0][51:0] awaddr=0;logic [1:0][9:0] awlen=0;
 logic [1:0][2:0] awsize={3'd6,3'd6};logic [1:0][1:0] awburst={2'd1,2'd1};logic [1:0] awvalid=0;
 wire [1:0] awready;logic [1:0][511:0] wdata=0;logic [1:0][63:0] wstrb='1;
 logic [1:0] wlast=3,wvalid=0;wire [1:0] wready;wire [1:0][7:0] bid;wire [1:0][1:0] bresp;
 wire [1:0] bvalid;logic [1:0] bready=0;
 wire [7:0] mawid;wire [51:0] mawaddr;wire [9:0] mawlen;wire [2:0] mawsize;wire [1:0] mawburst;
 wire mawvalid;wire [511:0] mwdata;wire [63:0] mwstrb;wire mwlast,mwvalid,mbready;
 wire authority,publication,busy,cleanup,quarantine,authenticated;wire [63:0] reservation;wire [7:0] error_status;
 // Half-rate cluster enable, matching the board-level native divider:
// one cycle high, one cycle low, so cluster paths span two clk periods.
logic native_ce_phase=1'b1;
always @(posedge clk) native_ce_phase<=!native_ce_phase;
wire native_ce=native_ce_phase;
cxltee_native_striped_hdm_endpoint dut(
.native_ce(native_ce),
 .cfg_clk(clk),.cfg_rst_n(rst),.hdm_clk(clk),.hdm_rst_n(rst),.external_revoke(revoke),.admission_enable(enable),
 .ingress_write_pending(pending),.transport_busy,.cfg_write,.cfg_read,.cfg_address,.cfg_writedata,.cfg_byteenable,.cfg_ready,.cfg_readdata,
 .s_awid(awid),.s_awaddr(awaddr),.s_awlen(awlen),.s_awsize(awsize),.s_awburst(awburst),.s_awvalid(awvalid),.s_awready(awready),
 .s_wdata(wdata),.s_wstrb(wstrb),.s_wlast(wlast),.s_wvalid(wvalid),.s_wready(wready),.s_bid(bid),.s_bresp(bresp),.s_bvalid(bvalid),.s_bready(bready),
 .m_awid(mawid),.m_awaddr(mawaddr),.m_awlen(mawlen),.m_awsize(mawsize),.m_awburst(mawburst),.m_awvalid(mawvalid),.m_awready(1'b1),
 .m_wdata(mwdata),.m_wstrb(mwstrb),.m_wlast(mwlast),.m_wvalid(mwvalid),.m_wready(1'b1),.m_bid(8'b0),.m_bresp(2'b0),.m_bvalid(1'b0),.m_bready(mbready),
 .authority_valid(authority),.publication_valid(publication),.publication_reservation_id(reservation),.busy,.cleanup_done(cleanup),.quarantined(quarantine),.error_status,.k1_authenticated(authenticated));
 integer cycles=0,pubs=0,case_no=0,address_skew=0,accepted_w=0,final_port=0;
 integer response_delay[0:1];integer data_delay[0:1];
 always @(posedge clk)begin
  if(wvalid[0]&&wready[0]||wvalid[1]&&wready[1])begin
   accepted_w<=accepted_w+1;
   if(accepted_w==67)final_port<=wvalid[1]&&wready[1];
  end
  if(case_no<5||case_no==17||case_no==25||case_no==28||case_no==29||case_no==31)begin
   if(accepted_w==68&&bvalid[final_port]&&pubs==0&&!publication)$fatal(1,"FINAL_B_BEFORE_NATIVE_COMPLETION");
  end
 end
 // Publication is one CE period wide: count it once per enable-high cycle.
always @(posedge clk)begin cycles<=cycles+1;if(publication&&native_ce)pubs<=pubs+1;if(cycles>60000)$fatal(1,"COLLECTOR_TIMEOUT case=%0d",case_no);end
 task tick;begin @(posedge clk);#1;end endtask
 task start_context;begin
  @(negedge clk);cfg_write=1;tick();tick();@(negedge clk);cfg_write=0;
  repeat(3)tick();
 end endtask
 task automatic send(input integer port_no,input integer index,input integer expect_error,input integer hold_response);
  integer watchdog,beat,stall;logic fired;logic [7:0] saved_id;logic [1:0] saved_resp;
  begin
   @(negedge clk);awaddr[port_no]=52'h1000+52'(index)*64+52'(address_skew);awid[port_no]=8'(index+31);awvalid[port_no]=1;
   fired=0;while(!fired)begin @(posedge clk);fired=awready[port_no];#1;end
   @(negedge clk);awvalid[port_no]=0;repeat(data_delay[port_no])tick();@(negedge clk);wdata[port_no]=512'(index+1);wvalid[port_no]=1;
   for(beat=0;beat<=awlen[port_no];beat=beat+1)begin
    fired=0;while(!fired)begin @(posedge clk);fired=wready[port_no];#1;end
   end
   @(negedge clk);wvalid[port_no]=0;
   watchdog=0;while(!bvalid[port_no])begin tick();watchdog=watchdog+1;if(watchdog>3000)$fatal(1,"B_TIMEOUT index=%0d",index);end
   if(bid[port_no]!==8'(index+31)||bresp[port_no]!==2'(expect_error?2:0))$fatal(1,"BAD_B index=%0d id=%0d resp=%0d",index,bid[port_no],bresp[port_no]);
   saved_id=bid[port_no];saved_resp=bresp[port_no];
   repeat(response_delay[port_no])begin
    tick();
    // VALID is enable-dutycycled toward a full-rate observer; retention is
    // sampled on enable-high cycles, payload stability on every cycle.
    if(native_ce&&(!bvalid[port_no]||bid[port_no]!==saved_id||bresp[port_no]!==saved_resp))$fatal(1,"B_CHANGED_UNDER_STALL");
    if(bvalid[port_no]&&(bid[port_no]!==saved_id||bresp[port_no]!==saved_resp))$fatal(1,"B_CHANGED_UNDER_STALL");
   end
   if(hold_response)begin
    @(negedge clk);revoke=1;
    repeat(8)begin
    tick();
    if(native_ce&&(!bvalid[port_no]||bid[port_no]!==saved_id||bresp[port_no]!==saved_resp))$fatal(1,"B_CHANGED_ON_REVOKE");
    if(bvalid[port_no]&&(bid[port_no]!==saved_id||bresp[port_no]!==saved_resp))$fatal(1,"B_CHANGED_ON_REVOKE");
   end
   end
   @(negedge clk);bready[port_no]=1;tick();@(negedge clk);bready[port_no]=0;
  end
 endtask
 integer i;integer order[0:67];logic port1_done=0;
 initial begin
  response_delay[0]=0;response_delay[1]=0;data_delay[0]=0;data_delay[1]=0;
  if(!$value$plusargs("CASE=%d",case_no))case_no=0;
  repeat(3)tick();@(negedge clk);rst=1;repeat(400)tick();start_context();
  if(case_no==0)begin
   send(1,67,0,0);for(i=0;i<67;i=i+1)send(i%2,i,0,0);
  end else if(case_no==1)begin
   for(i=67;i>=0;i=i-1)send(i%2,i,0,0);
  end else if(case_no==2)begin
   fork
    begin for(integer a=0;a<68;a=a+2)send(0,a,0,0);end
    begin for(integer a=1;a<68;a=a+2)send(1,a,0,0);end
   join
  end else if(case_no==3)begin
   for(i=0;i<68;i=i+1)send(i%2,i,0,0);
  end else if(case_no==4)begin
   for(i=0;i<68;i=i+1)order[i]=(i*29)%68;
   for(i=0;i<68;i=i+1)send(order[i]%2,order[i],0,0);
  end else if(case_no==5)begin send(0,0,0,0);send(0,0,1,0);end
  else if(case_no==6)send(1,0,1,0);
  else if(case_no==7)send(0,68,1,0);
  else if(case_no==8)begin awlen[0]=1;send(0,0,1,0);end
  else if(case_no==9)begin awsize[0]=5;send(0,0,1,0);end
  else if(case_no==10)begin awburst[0]=0;send(0,0,1,0);end
  else if(case_no==11)begin wstrb[0]=1;send(0,0,1,0);end
  else if(case_no==12)begin wlast[0]=0;send(0,0,1,0);end
  else if(case_no==13)send(0,0,0,1);
  else if(case_no==14)begin send(0,0,0,0);@(negedge clk);revoke=1;end
  else if(case_no==15)begin address_skew=1;send(0,0,1,0);end
  else if(case_no==16)send(1,-1,1,0);
  else if(case_no==17)begin for(i=0;i<67;i=i+1)send(i%2,i,0,0);send(1,67,0,1);end
  else if(case_no==18)begin
   send(0,0,0,0);send(0,0,1,0);repeat(2000)tick();
   if(!cleanup)$fatal(1,"ABORT_NOT_CLEAN_FOR_REUSE");
   start_context();for(i=0;i<68;i=i+1)send(i%2,i,0,0);
  end
  else if(case_no==19)begin
   fork send(0,0,1,0);begin wait(awvalid[0]&&awready[0]);@(posedge clk);@(negedge clk);revoke=1;end join
  end
  else if(case_no>=20&&case_no<=23||case_no==25)begin
   for(i=0;i<67;i=i+1)send(i%2,i,0,0);
   fork
    send(1,67,case_no==25?0:1,0);
    begin
     if(case_no==20)wait(dut.replay_state==1&&dut.replay_index==5);
     if(case_no==21)wait(dut.replay_state==2&&dut.replay_index==5);
     if(case_no==22)wait(dut.replay_state==3&&dut.replay_index==5);
     if(case_no==23)wait(dut.scalar.finishing&&dut.scalar.delay_count==40);
     if(case_no==25)wait(dut.replay_state==1&&dut.replay_index==5);
     @(negedge clk);if(case_no==25)enable=0;else revoke=1;
    end
   join
  end
  else if(case_no==24)begin
   pending[1]=1;wstrb[0]=1;send(0,0,1,0);
   fork send(1,1,1,0);begin wait(awvalid[1]&&awready[1]);@(posedge clk);@(negedge clk);pending[1]=0;end join
  end
  else if(case_no==26)begin
   send(0,0,0,0);@(negedge clk);revoke=1;repeat(2000)tick();
   if(busy||!cleanup)$fatal(1,"RESET_NOT_QUIESCED");
   @(negedge clk);rst=0;revoke=0;repeat(3)tick();@(negedge clk);rst=1;repeat(400)tick();
   if(busy||!cleanup)$fatal(1,"RESET_SCRUB_NOT_COMPLETE");
  end
  else if(case_no==27)begin
   transport_busy=1;send(0,0,0,0);@(negedge clk);revoke=1;repeat(200)tick();
   if(!busy||cleanup)$fatal(1,"EXTERNAL_BUSY_DROPPED");
   @(negedge clk);revoke=0;start_context();if(dut.context_active)$fatal(1,"EXTERNAL_BUSY_ADMITTED_CONTEXT");
   transport_busy=0;
  end
  else if(case_no==28)begin
   response_delay[0]=50;
   fork
    begin for(integer a=0;a<68;a=a+2)send(0,a,0,0);end
    begin for(integer a=1;a<68;a=a+2)send(1,a,0,0);end
   join
  end
  else if(case_no==29)begin
   @(negedge clk);wvalid[0]=1;wdata[0]=1;repeat(5)begin tick();if(wready[0])$fatal(1,"W_ACCEPTED_WITHOUT_AW");end
   @(negedge clk);awaddr[0]=52'h1000;awid[0]=31;awvalid[0]=1;
   @(posedge clk);while(!awready[0])@(posedge clk);@(negedge clk);awvalid[0]=0;
   @(posedge clk);while(!wready[0])@(posedge clk);@(negedge clk);wvalid[0]=0;
   while(!bvalid[0])tick();if(bid[0]!=31||bresp[0]!=0)$fatal(1,"EARLY_W_RESPONSE");
   @(negedge clk);bready[0]=1;tick();@(negedge clk);bready[0]=0;
   for(i=1;i<68;i=i+1)send(i%2,i,0,0);
  end
  else if(case_no==30)begin
   data_delay[0]=20;
   fork
    send(0,0,1,0);
    begin wait(awvalid[0]&&awready[0]);@(posedge clk);@(negedge clk);revoke=1;
     repeat(15)begin tick();if(!busy||cleanup||bvalid[0])$fatal(1,"ACCEPTED_AW_CUSTODY_LOST");end
    end
   join
  end
  else if(case_no==31)begin
   // AW custody on one port must not block valid W/B on the other port.
   // W0 is intentionally withheld until the host has consumed B1.
   @(negedge clk);awaddr[0]=52'h1000;awid[0]=31;awvalid[0]=1;
   @(posedge clk);while(!awready[0])@(posedge clk);@(negedge clk);awvalid[0]=0;
   fork
    begin send(1,1,0,0);port1_done=1;end
    begin repeat(40)tick();if(!port1_done)$fatal(1,"COLLECTOR_AVAILABLE_PORT_STARVED");end
   join
   @(negedge clk);wvalid[0]=1;wdata[0]=1;
   @(posedge clk);while(!wready[0])@(posedge clk);@(negedge clk);wvalid[0]=0;
   while(!bvalid[0])tick();if(bresp[0]!=0||bid[0]!=31)$fatal(1,"DELAYED_PORT_RESPONSE");
   @(negedge clk);bready[0]=1;tick();@(negedge clk);bready[0]=0;
   for(i=2;i<68;i=i+1)send(i%2,i,0,0);
  end
  else $fatal(1,"UNKNOWN_CASE");
  if(case_no<5||case_no==17||case_no==18||case_no==25||case_no==28||case_no==29||case_no==31)begin
   repeat(8000)tick();if(pubs!=1)$fatal(1,"PUBLICATION_COUNT %0d",pubs);
  end else begin repeat(200)tick();if(pubs!=0)$fatal(1,"ERROR_PUBLISHED");end
  for(i=0;i<68;i=i+1)if(dut.encrypted_lines[i]!==512'b0)$fatal(1,"STORAGE_NOT_SCRUBBED index=%0d",i);
  if(case_no==25)begin start_context();repeat(3)tick();if(dut.context_active)$fatal(1,"ADMISSION_REOPENED_CONTEXT");end
  if(busy||!cleanup)$fatal(1,"NOT_CLEAN busy=%0b cleanup=%0b",busy,cleanup);
  $display("PASS collector case=%0d behavioral_scalar_only",case_no);$finish;
 end
endmodule
