`timescale 1ns/1ps
// Public synthetic payloads. Actual unmodified vendor request frontends;
// DDR and B/R response owners are explicit models, never hardware proof.
module tb_cxltee_native_two_channel_mc;
 import ddr_mc_top_common_pkg::*;
 logic clk=0;
 logic rst_n=0;
 logic [7:0] s_awid=0;
 logic [51:0] s_awaddr=0;
 logic [9:0] s_awlen=0;
 logic [2:0] s_awsize=0;
 logic [1:0] s_awburst=0;
 logic s_awvalid=0;
 logic s_awready;
 logic [511:0] s_wdata=0;
 logic [63:0] s_wstrb=0;
 logic s_wlast=0;
 logic s_wvalid=0;
 logic s_wready;
 logic [7:0] s_bid;
 logic [1:0] s_bresp;
 logic s_bvalid;
 logic s_bready=0;
 logic [1:0] [7:0] r_arid=0;
 logic [1:0] [51:0] r_araddr=0;
 logic [1:0] [9:0] r_arlen=0;
 logic [1:0] [2:0] r_arsize=0;
 logic [1:0] [1:0] r_arburst=0;
 logic [1:0] [2:0] r_arprot=0;
 logic [1:0] [3:0] r_arqos=0;
 logic [1:0] [3:0] r_arcache=0;
 logic [1:0] [1:0] r_arlock=0;
 logic [1:0] [3:0] r_arregion=0;
 logic [1:0] r_aruser=0;
 logic [1:0] r_arvalid=0;
 logic [1:0] r_arready;
 logic [1:0] [7:0] r_rid;
 logic [1:0] [511:0] r_rdata;
 logic [1:0] [1:0] r_rresp;
 logic [1:0] r_rlast;
 logic [1:0] r_ruser;
 logic [1:0] r_rvalid;
 logic [1:0] r_rready=0;
 logic [1:0] [7:0] m_awid;
 logic [1:0] [51:0] m_awaddr;
 logic [1:0] [9:0] m_awlen;
 logic [1:0] [2:0] m_awsize;
 logic [1:0] [1:0] m_awburst;
 logic [1:0] m_awvalid;
 logic [1:0] m_awready;
 logic [1:0] [511:0] m_wdata;
 logic [1:0] [63:0] m_wstrb;
 logic [1:0] m_wlast;
 logic [1:0] m_wvalid;
 logic [1:0] m_wready;
 logic [1:0] [7:0] m_bid;
 logic [1:0] [1:0] m_bresp;
 logic [1:0] m_bvalid;
 logic [1:0] m_bready;
 logic [1:0] [7:0] m_arid;
 logic [1:0] [51:0] m_araddr;
 logic [1:0] [9:0] m_arlen;
 logic [1:0] [2:0] m_arsize;
 logic [1:0] [1:0] m_arburst;
 logic [1:0] [2:0] m_arprot;
 logic [1:0] [3:0] m_arqos;
 logic [1:0] [3:0] m_arcache;
 logic [1:0] [1:0] m_arlock;
 logic [1:0] [3:0] m_arregion;
 logic [1:0] m_aruser;
 logic [1:0] m_arvalid;
 logic [1:0] m_arready;
 logic [1:0] [7:0] m_rid;
 logic [1:0] [511:0] m_rdata;
 logic [1:0] [1:0] m_rresp;
 logic [1:0] m_rlast;
 logic [1:0] m_ruser;
 logic [1:0] m_rvalid;
 logic [1:0] m_rready;
 logic busy;
 logic protocol_error;
 always #5 clk=~clk;
 cxltee_native_two_channel_mc dut(.*);
 logic [1:0] mem_ready=0, model_bvalid=0, model_rvalid=0, inject_bvalid=0;
 logic [1:0][7:0] model_bid=0;
 logic [1:0][1:0] model_bresp=0;
 logic [1:0][511:0] model_rdata=0;
 logic [1:0][7:0] model_rid=0;
 logic [1:0] model_rlast=0;
 logic [1:0] next_error=0,next_bad_id=0,next_r_error=0,next_r_bad_id=0;
 logic [1:0] inject_rvalid=0;
 logic [1:0][7:0] inject_rid=0;
 logic [1:0][511:0] inject_rdata=0;
 logic [1:0][1:0] model_rresp=0;
 integer fault_mode;
 integer bwait[2],rwait[2],bqueued[2],rqueued[2],bcompleted[2],rcompleted[2];
 integer waccepted=0,raccepted[2],supplied_b=0,supplied_r[2];
 integer write_goal=0,read_goal[2];
 logic [7:0] saved_wid;
 logic [51:0] saved_waddr;
 logic [511:0] saved_wdata;
 logic [63:0] saved_wstrb;
 logic [1:0][7:0] saved_rid;
 logic [1:0][51:0] saved_raddr;
 logic [1:0][9:0] saved_rlen;
 logic [1:0][2:0] saved_rsize,saved_rprot;
 logic [1:0][1:0] saved_rburst,saved_rlock;
 logic [1:0][3:0] saved_rqos,saved_rcache,saved_rregion;
 logic [1:0] saved_ruser;
 logic [511:0] memory[2][512];
 logic [1:0][511:0] captured_read;
 logic [1:0][7:0] captured_rid;
 integer read_beats[2];
 logic [1:0][9:0] next_read_len=0;
 logic check_forwarding=1;
 logic stop_stalls=0;
 logic [15:0] stall_lfsr=16'haced;
 logic expected_channel=0;
 assign m_bvalid=model_bvalid|inject_bvalid;
 assign m_bid=model_bid;
 assign m_bresp=model_bresp;
 assign m_rvalid=model_rvalid|inject_rvalid;
 for(genvar rc=0;rc<2;rc++)begin: read_model_mux
  assign m_rid[rc]=inject_rvalid[rc]?inject_rid[rc]:model_rid[rc];
  assign m_rdata[rc]=inject_rvalid[rc]?inject_rdata[rc]:model_rdata[rc];
  assign m_rresp[rc]=inject_rvalid[rc]?2'b00:model_rresp[rc];
  assign m_rlast[rc]=inject_rvalid[rc]?1'b1:model_rlast[rc];
  assign m_ruser[rc]=1'(rc);
 end
 for(genvar g=0;g<2;g++)begin: phys
  t_reqfifo_data req;
 wire [63:0] req_strb=req.byteenable;
 wire [511:0] req_data=req.writedata;
  mc_single_chan_ip2hdm_axi_req_chans mc(
   .ipclk(clk),.ipresetn(rst_n),.i_mem_cntrl_ready_post_ram_init_ipclk(mem_ready[g]),
   .i_cdc_reqfifo_full_ipclk(1'b0),.i_cdc_reqfifo_empty_ipclk(1'b1),
   .i_cdc_reqfifo_fill_level_ipclk(6'b0),.o_ip2reqfifo_new_req_ipclk(req),
   .ip2hdm_aximm_awid(m_awid[g]),
   .ip2hdm_aximm_awaddr(m_awaddr[g]),
   .ip2hdm_aximm_awlen(m_awlen[g]),
   .ip2hdm_aximm_awsize(m_awsize[g]),
   .ip2hdm_aximm_awburst(m_awburst[g]),
   .ip2hdm_aximm_awvalid(m_awvalid[g]),
   .hdm2ip_aximm_awready(m_awready[g]),
   .ip2hdm_aximm_wdata(m_wdata[g]),
   .ip2hdm_aximm_wstrb(m_wstrb[g]),
   .ip2hdm_aximm_wlast(m_wlast[g]),
   .ip2hdm_aximm_wvalid(m_wvalid[g]),
   .hdm2ip_aximm_wready(m_wready[g]),
   .ip2hdm_aximm_arid(m_arid[g]),
   .ip2hdm_aximm_araddr(m_araddr[g]),
   .ip2hdm_aximm_arlen(m_arlen[g]),
   .ip2hdm_aximm_arsize(m_arsize[g]),
   .ip2hdm_aximm_arburst(m_arburst[g]),
   .ip2hdm_aximm_arprot(m_arprot[g]),
   .ip2hdm_aximm_arqos(m_arqos[g]),
   .ip2hdm_aximm_arcache(m_arcache[g]),
   .ip2hdm_aximm_arlock(m_arlock[g]),
   .ip2hdm_aximm_arregion(m_arregion[g]),
   .ip2hdm_aximm_aruser(m_aruser[g]),
   .ip2hdm_aximm_arvalid(m_arvalid[g]),
   .hdm2ip_aximm_arready(m_arready[g]),
   .ip2hdm_aximm_awregion(4'b0),
   .ip2hdm_aximm_awuser(1'b0),
   .ip2hdm_aximm_awprot(3'b0),
   .ip2hdm_aximm_awqos(4'b0),
   .ip2hdm_aximm_awcache(4'b0),
   .ip2hdm_aximm_awlock(2'b0),
   .ip2hdm_aximm_wuser(1'b0));
  always @(posedge clk)begin
   if(!rst_n)begin
    bwait[g]<=0;rwait[g]<=0;bqueued[g]<=0;rqueued[g]<=0;
    bcompleted[g]<=0;rcompleted[g]<=0;raccepted[g]<=0;supplied_r[g]<=0;
    model_bvalid[g]<=0;model_rvalid[g]<=0;read_beats[g]<=0;
   end else begin
    if(r_arvalid[g]&&r_arready[g])begin
     raccepted[g]<=raccepted[g]+1;
     {saved_rid[g],saved_raddr[g],saved_rlen[g],saved_rsize[g],saved_rburst[g],saved_rprot[g],
      saved_rqos[g],saved_rcache[g],saved_rlock[g],saved_rregion[g],saved_ruser[g]}<=
     {r_arid[g],r_araddr[g],r_arlen[g],r_arsize[g],r_arburst[g],r_arprot[g],
      r_arqos[g],r_arcache[g],r_arlock[g],r_arregion[g],r_aruser[g]};
    end
    if(r_rvalid[g]&&r_rready[g]&&r_rlast[g])supplied_r[g]<=supplied_r[g]+1;
    // Local acceptance and actual MC queue are independent events. Every
    // physical enqueue must consume exactly one earlier accepted snapshot.
    if(req.read && rqueued[g]>=raccepted[g])$fatal(1,"NATIVE_READ_QUEUE_ACCOUNTING channel=%0d",g);
    if(req.write)begin
     if(bqueued[0]+bqueued[1]>=waccepted)$fatal(1,"NATIVE_WRITE_QUEUE_ACCOUNTING");
     if(g!=int'(saved_waddr[6]))$fatal(1,"NATIVE_CHANNEL_SELECTION");
     if(req.address!==46'(saved_waddr>>7)||req.wr_id!=={1'b1,saved_wid}||
        req.writedata!==saved_wdata||req.byteenable!==saved_wstrb||
        req.partial_write!==(saved_wstrb!='1))$fatal(1,"NATIVE_MC_CAPTURE_PAYLOAD");
     if(req.address>=512)$fatal(1,"MODEL_ROW_BOUNDS");
     for(integer byteidx=0;byteidx<64;byteidx++)if(req_strb[byteidx])
      memory[g][req.address[8:0]][8*byteidx+:8]<=req_data[8*byteidx+:8];
     bqueued[g]<=bqueued[g]+1;bwait[g]<=5+(bqueued[g]%4);
     model_bid[g]<=req.wr_id[7:0]^(next_bad_id[g]?8'h80:8'h00);
     model_bresp[g]<=next_error[g]?2'b10:2'b00;
    end
    if(req.read)begin
     if(req.address>=512)$fatal(1,"MODEL_READ_ROW_BOUNDS");
     if(req.address!==46'(saved_raddr[g]>>7)||req.rd_id!=={1'b0,saved_rid[g]})
      $fatal(1,"NATIVE_MC_READ_CAPTURE");
     rqueued[g]<=rqueued[g]+1;rwait[g]<=6;
     captured_read[g]<=memory[g][req.address[8:0]];captured_rid[g]<=req.rd_id[7:0]^(next_r_bad_id[g]?8'h80:8'h00);
     model_rresp[g]<=next_r_error[g]?2'b10:2'b00;
     read_beats[g]<=int'(saved_rlen[g])+1;
    end
    if(bwait[g]>1)bwait[g]<=bwait[g]-1;
    if(bwait[g]==1)begin bwait[g]<=0;model_bvalid[g]<=1;end
    if(model_bvalid[g]&&m_bready[g])begin
     model_bvalid[g]<=0;bcompleted[g]<=bcompleted[g]+1;
    end
    if(rwait[g]>1)rwait[g]<=rwait[g]-1;
    if(rwait[g]==1)begin
     rwait[g]<=0;model_rvalid[g]<=1;model_rdata[g]<=captured_read[g];
     model_rid[g]<=captured_rid[g];model_rlast[g]<=read_beats[g]==1;
    end
    if(model_rvalid[g]&&m_rready[g])begin
     if(model_rlast[g])begin model_rvalid[g]<=0;rcompleted[g]<=rcompleted[g]+1;end
     else begin
      read_beats[g]<=read_beats[g]-1;model_rlast[g]<=read_beats[g]==2;
      model_rdata[g]<=model_rdata[g]+512'd1;
     end
    end
    if(check_forwarding&&r_rvalid[g]&&
       (r_rdata[g]!==m_rdata[g]||r_rid[g]!==m_rid[g]||r_rresp[g]!==m_rresp[g]||
        r_rlast[g]!==m_rlast[g]||r_ruser[g]!==m_ruser[g]))$fatal(1,"NATIVE_REAL_R_FORWARDING");
    if(m_awvalid[g]&&m_arvalid[g])$fatal(1,"NATIVE_REQUEST_EXCLUSION");
    if(m_awvalid[g]!==m_wvalid[g])$fatal(1,"NATIVE_COUPLED_OUTPUT");
    if(m_arvalid[g]&&({m_arid[g],m_araddr[g],m_arlen[g],m_arsize[g],m_arburst[g],m_arprot[g],m_arqos[g],m_arcache[g],m_arlock[g],m_arregion[g],m_aruser[g]}!==
       {saved_rid[g],saved_raddr[g],saved_rlen[g],saved_rsize[g],saved_rburst[g],saved_rprot[g],saved_rqos[g],saved_rcache[g],saved_rlock[g],saved_rregion[g],saved_ruser[g]}))
     $fatal(1,"NATIVE_READ_METADATA");
   end
  end
 end
 always @(posedge clk)if(!rst_n)begin waccepted<=0;supplied_b<=0;end else begin
  if(s_awready!==s_wready)$fatal(1,"NATIVE_COUPLED_READY");
  if(s_awvalid&&s_awready)begin
   waccepted<=waccepted+1;expected_channel<=s_awaddr[6];
   saved_wid<=s_awid;saved_waddr<=s_awaddr;saved_wdata<=s_wdata;saved_wstrb<=s_wstrb;
  end
  if(s_bvalid&&s_bready)supplied_b<=supplied_b+1;
  if(s_bvalid&&(s_bid!==m_bid[expected_channel]||s_bresp!==m_bresp[expected_channel]))
   $fatal(1,"NATIVE_REAL_B_FORWARDING");
 end
 function automatic logic[511:0] pattern(input integer n);
  for(integer b=0;b<64;b++)pattern[8*b+:8]=8'(n*7+b);
 endfunction
 task automatic tick(input integer n=1);
  // A task-local loop counter keeps concurrent stimulus waits independent.
  for(integer cycle=0;cycle<n;cycle++)@(negedge clk);
 endtask
 task automatic totals;
  if(waccepted!=bqueued[0]+bqueued[1]||waccepted!=bcompleted[0]+bcompleted[1]||waccepted!=supplied_b)
   $fatal(1,"NATIVE_WRITE_TOTALS a=%0d q=%0d/%0d b=%0d",waccepted,bqueued[0],bqueued[1],supplied_b);
  for(integer ch=0;ch<2;ch++)if(raccepted[ch]!=rqueued[ch]||rqueued[ch]!=rcompleted[ch]||rcompleted[ch]!=supplied_r[ch])
   $fatal(1,"NATIVE_READ_TOTALS");
 endtask
 task automatic reset_quiesced;
  totals();if(s_awvalid||(|r_arvalid)||(|model_bvalid)||(|model_rvalid)||(|inject_bvalid)||(|inject_rvalid))$fatal(1,"MODEL_RESET_NOT_QUIESCED");
  rst_n=0;tick(3);rst_n=1;tick(4);
  if(busy||protocol_error||s_bvalid||(|r_rvalid))$fatal(1,"NATIVE_QUIESCED_RESET");
 endtask
 task automatic offer_write(input logic[51:0] addr,input integer n,input logic[63:0] strobe=64'hffffffffffffffff);
  write_goal=waccepted+1;
  s_awaddr=addr;s_awid=8'(n);s_awlen=0;s_awsize=6;s_awburst=1;
  s_wdata=pattern(n);s_wstrb=strobe;s_wlast=1;s_awvalid=1;s_wvalid=1;
 endtask
 task automatic accepted_write;
  integer count_before;
  while(waccepted<write_goal)tick();s_awvalid=0;s_wvalid=0;
 endtask
 task automatic complete_write;
  while(!s_bvalid)begin if(!busy)$fatal(1,"NATIVE_B_CUSTODY_BUSY");tick();end
  tick(4);
  if(!s_bvalid||s_awready||s_wready||!busy)$fatal(1,"NATIVE_B_BACKPRESSURE_CUSTODY");
  s_bready=1;tick();s_bready=0;tick();
 endtask
 task automatic offer_read(input integer ch,input logic[51:0] addr,input integer n,input integer len=0);
  read_goal[ch]=raccepted[ch]+1;
  r_araddr[ch]=addr;r_arid[ch]=8'(n);r_arlen[ch]=10'(len);r_arsize[ch]=6;r_arburst[ch]=1;
  r_arprot[ch]=5;r_arqos[ch]=9;r_arcache[ch]=10;r_arlock[ch]=2;r_arregion[ch]=7;r_aruser[ch]=1;r_arvalid[ch]=1;
 endtask
 task automatic accepted_read(input integer ch);
  integer count_before;
  while(raccepted[ch]<read_goal[ch])tick();r_arvalid[ch]=0;
 endtask
 task automatic complete_read(input integer ch,input logic[511:0] expected_data);
  while(!r_rvalid[ch])tick();
  repeat(5)begin
   if(!busy||r_rdata[ch]!==expected_data||m_rready[ch])$fatal(1,"NATIVE_R_BACKPRESSURE_CUSTODY");tick();
  end
  r_rready[ch]=1;while(!r_rlast[ch])tick();tick();r_rready[ch]=0;tick();
 endtask
 // Response fault scenarios are isolated processes selected before normal traffic.
 // Unowned-response cases deliberately end with uncertain custody held; they do
 // not reset or claim completion of an accepted read whose response is ambiguous.
 task automatic inject_unowned_read(input integer ch,input logic[7:0] id);
  inject_rvalid[ch]=1;inject_rid[ch]=id;inject_rdata[ch]=512'h123456789abcdef;
 endtask
 task automatic read_fault_scenario(input integer mode);
  integer ch,other,rbefore;
  ch=mode==1?1:0;other=1-ch;
  if(mode==0||mode==1)begin
   // Exact reviewed counterexample, on both channels; an unrelated accepted B
   // must still drain. The held AR may enqueue, but cannot own the earlier R.
   offer_write(52'h3000+52'(other*64),112+other);accepted_write();
   mem_ready[ch]=0;tick(4);offer_read(ch,52'h1000+52'(ch*64),66+ch);tick(3);
   if(!m_arvalid[ch]||raccepted[ch]!=1||rqueued[ch]!=0)$fatal(1,"READ_CUSTODY_EXPECTED_HELD_AR");
   inject_unowned_read(ch,8'(66+ch));r_rready[ch]=1;tick(2);
   if(!protocol_error||m_rready[ch])$fatal(1,"READ_CUSTODY_UNOWNED_FAULT_DETECTED");
   mem_ready[ch]=1;accepted_read(ch);
   while(rqueued[ch]==0)tick(); // physical enqueue, independent of local custody
   if(r_rvalid[ch]||m_rready[ch])$fatal(1,"UNOWNED_READ_RESPONSE_REUSED");
   complete_write();tick(8);
   if(raccepted[ch]!=1||rqueued[ch]!=1||rcompleted[ch]!=0||supplied_r[ch]!=0||
      !busy||!protocol_error||r_rvalid[ch]||m_rready[ch])$fatal(1,"UNOWNED_READ_RESPONSE_QUARANTINE");
   offer_read(other,52'h1000+52'(other*64),70);tick(4);
   if(m_arvalid[other]||r_arready[other]||raccepted[other]!=0)$fatal(1,"NATIVE_POSTFAULT_FRESH_READ_BLOCKED");
   $display("READ_RESPONSE_CUSTODY_PASS mode=%0d held_AR_accepted_earlier_R_quarantined genuine_B_drained",mode);
  end else if(mode==2)begin
   // A safe pre-fault AR behind a locked AW remains owned despite losing the
   // offer choice. Both its genuine R and the accepted B must drain after fault.
   mem_ready[0]=0;tick(4);offer_write(52'h3080,114);tick(2);
   offer_read(0,52'h1000,71);tick(2);inject_unowned_read(1,8'h72);tick(3);
   mem_ready[0]=1;accepted_write();
   rbefore=rqueued[0];
   for(integer n=0;n<8&&rqueued[0]==rbefore;n++)tick();
   if(rqueued[0]!=rbefore+1)$fatal(1,"NATIVE_PREFAULT_READ_OFFER_DRAIN");
   r_arvalid[0]=0;complete_write();complete_read(0,512'('1));totals();
   if(!protocol_error||!busy||m_rready[1]||r_rvalid[1])$fatal(1,"SAFE_READ_DRAIN_OTHER_R_QUARANTINE");
   rbefore=raccepted[0];offer_read(0,52'h1080,73);tick(4);
   if(m_arvalid[0]||r_arready[0]||raccepted[0]!=rbefore)$fatal(1,"NATIVE_POSTFAULT_FRESH_READ_BLOCKED");
   $display("READ_RESPONSE_CUSTODY_PASS mode=2 safe_prefault_AR_B_R_drained fresh_AR_blocked");
  end else if(mode==3||mode==4)begin
   // Once the MC accepted AR, genuine error/wrong-ID R remains owned. Preserve
   // every response field and backpressure, raise error, and drain through LAST.
   ch=mode==3?0:1;
   next_r_error[ch]=mode==3;next_r_bad_id[ch]=mode==4;
   offer_read(ch,52'h1000+52'(ch*64),74+ch,2);accepted_read(ch);
   while(!r_rvalid[ch])tick();
   if(r_rid[ch]!==(8'(74+ch)^(mode==4?8'h80:8'h00))||
      r_rresp[ch]!==(mode==3?2'b10:2'b00)||r_ruser[ch]!==1'(ch))$fatal(1,"NATIVE_REAL_R_FAULT_FORWARDING");
   tick(3);if(!protocol_error)$fatal(1,"NATIVE_R_FAULT_DETECTED");
   complete_read(ch,512'('1));totals();
   if(!busy||!protocol_error)$fatal(1,"NATIVE_R_FAULT_STICKY");
   next_r_error=0;next_r_bad_id=0;reset_quiesced();
   $display("READ_RESPONSE_CUSTODY_PASS mode=%0d genuine_owned_R_fault_drained_through_RLAST",mode);
  end else if(mode==5)begin
   offer_read(1,52'h1040,76,2);accepted_read(1);
   offer_write(52'h3100,115);accepted_write();inject_unowned_read(0,8'h77);tick(3);
   complete_write();complete_read(1,512'('1));totals();
   if(!busy||!protocol_error||m_rready[0]||r_rvalid[0])$fatal(1,"ACCEPTED_R_B_DRAIN_OTHER_R_QUARANTINE");
   $display("READ_RESPONSE_CUSTODY_PASS mode=5 genuine_accepted_B_R_drained_other_R_quarantined");
  end else if(mode==6)begin
   // A response present in the same cycle as the first MC AR acceptance had no
   // prior read owner either; matching the incoming ID cannot legitimize it.
   offer_read(0,52'h1000,78);inject_unowned_read(0,8'd78);r_rready[0]=1;
   accepted_read(0);
   if(r_rvalid[0]||m_rready[0])$fatal(1,"UNOWNED_READ_RESPONSE_REUSED");
   tick(8);
   if(r_rvalid[0]||m_rready[0])$fatal(1,"UNOWNED_READ_RESPONSE_REUSED");
   if(!busy||!protocol_error||raccepted[0]!=1||supplied_r[0]!=0)$fatal(1,"SAME_CYCLE_UNOWNED_R_QUARANTINE");
   $display("READ_RESPONSE_CUSTODY_PASS mode=6 same_cycle_unowned_R_quarantined");
  end else if(mode==7)begin
   // A pre-fault AR not yet exposed to its now-quarantined R channel stays held.
   // Its competing write can still enqueue and complete on the independent B path.
   mem_ready[0]=0;tick(4);offer_write(52'h3180,116);tick(2);
   offer_read(0,52'h1000,79);tick(2);inject_unowned_read(0,8'd79);tick(3);
   mem_ready[0]=1;accepted_write();complete_write();tick(8);
   if(m_arvalid[0]||r_arready[0]||raccepted[0]!=1||rqueued[0]!=0||m_rready[0]||r_rvalid[0]||!busy||!protocol_error)
    $fatal(1,"PREFAULT_QUARANTINED_AR_HELD");
   if(waccepted!=1||supplied_b!=1)$fatal(1,"GENUINE_B_DRAIN_R_CHANNEL_QUARANTINE");
   $display("READ_RESPONSE_CUSTODY_PASS mode=7 prefault_unexposed_AR_held genuine_B_drained");
  end else $fatal(1,"UNKNOWN_READ_FAULT_MODE");
  $finish;
 endtask
 integer before_w,before_r;
 initial begin
  for(integer ch=0;ch<2;ch++)for(integer row=0;row<512;row++)memory[ch][row]='1;
  tick(3);rst_n=1;mem_ready=3;tick(5);
  if($value$plusargs("READ_FAULT_MODE=%d",fault_mode))read_fault_scenario(fault_mode);
  // 64 contiguous ciphertext lines and a distinct partial 16-byte tag.
  for(integer line=0;line<65;line++)begin
   if(line==64)offer_write(52'h4000,line,64'hffff);
   else offer_write(52'h1000+52'(line*64),line);
   accepted_write();complete_write();
  end
  totals();
  for(integer line=0;line<64;line++)if(memory[line%2][32+line/2]!==pattern(line))$fatal(1,"NATIVE_ADDRESS_ALIAS");
  if(memory[0][128][127:0]!==128'(pattern(64))||memory[0][128][511:128]!==384'('1)||memory[1][128]!=='1)
   $fatal(1,"NATIVE_PARTIAL_TAG_GUARD");
  // Read-first retained offer: a late write cannot withdraw stalled AR.
  for(integer ch=0;ch<2;ch++)begin
   mem_ready[ch]=0;tick(4);offer_read(ch,52'h1000+52'(ch*64),80+ch);tick(2);
   offer_write(52'h1100+52'(ch*64),90+ch);
   repeat(5)begin
    if(!m_arvalid[ch]||m_awvalid[ch]||!busy)$fatal(1,"NATIVE_STALLED_AR_RETAINED");tick();
   end
   mem_ready[ch]=1;accepted_read(ch);accepted_write();
   complete_write();complete_read(ch,pattern(ch));
  end
  // Write-first retained offer: a late read cannot withdraw stalled AW.
  for(integer ch=0;ch<2;ch++)begin
   mem_ready[ch]=0;tick(4);offer_write(52'h1200+52'(ch*64),100+ch);tick(2);
   offer_read(ch,52'h1080+52'(ch*64),110+ch);
   repeat(5)begin
    if(!m_awvalid[ch]||m_arvalid[ch])$fatal(1,"NATIVE_STALLED_AW_RETAINED");tick();
   end
   mem_ready[ch]=1;accepted_write();accepted_read(ch);
   complete_write();complete_read(ch,pattern(2+ch));
  end
  // True simultaneous offers, both channels, no advertised-but-dropped AR.
  for(integer ch=0;ch<2;ch++)begin
   offer_write(52'h1300+52'(ch*64),120+ch);offer_read(ch,52'h1180+52'(ch*64),130+ch);
   before_w=waccepted;before_r=raccepted[ch];
   while(waccepted==before_w||raccepted[ch]==before_r)begin
    tick();if(waccepted>before_w)begin s_awvalid=0;s_wvalid=0;end
    if(raccepted[ch]>before_r)r_arvalid[ch]=0;
   end
   complete_write();complete_read(ch,pattern(6+ch));
  end
  // RLAST custody includes an entire multi-beat response and independent channel.
  offer_read(0,52'h1000,140,2);offer_read(1,52'h1040,141,0);
  fork accepted_read(0);accepted_read(1);join
  fork complete_read(0,pattern(0));complete_read(1,pattern(1));join
  // Persistent competing streams with independent deterministic random MC stalls.
  // All requests must make progress; IDs, queue accounting and payloads are checked.
  fork
   begin
    while(!stop_stalls)begin
     stall_lfsr={stall_lfsr[14:0],stall_lfsr[15]^stall_lfsr[13]^stall_lfsr[12]^stall_lfsr[10]};
     mem_ready=stall_lfsr[1:0];tick(3);
    end
    mem_ready=3;
   end
   begin
    fork
     begin
      for(integer n=0;n<12;n++)begin
       offer_write(52'h2000+52'(64*n),170+n);accepted_write();complete_write();
      end
     end
     begin
      for(integer n=0;n<8;n++)begin
       offer_read(0,52'h1000,190+n);accepted_read(0);complete_read(0,pattern(0));
      end
     end
     begin
      for(integer n=0;n<8;n++)begin
       offer_read(1,52'h1040,210+n);accepted_read(1);complete_read(1,pattern(1));
      end
     end
    join
    stop_stalls=1;
   end
  join
  totals();if(protocol_error||busy)$fatal(1,"NATIVE_UNEXPECTED_ERROR_OR_BUSY");
  reset_quiesced();
  // Real modeled errors and mismatched IDs must reach upstream unmodified.
  for(integer mode=0;mode<2;mode++)begin
   next_error=mode==0?2'b10:0;next_bad_id=mode==1?2'b01:0;
   offer_write(mode==0?52'h1440:52'h1400,150+mode);accepted_write();
   while(!s_bvalid)tick();
   if(s_bresp!==(mode==0?2'b10:2'b00)||s_bid!==(8'(150+mode)^(mode==1?8'h80:0)))
    $fatal(1,"NATIVE_REAL_B_FORWARDING");
   tick(3);if(!protocol_error)$fatal(1,"NATIVE_B_ERROR_DETECTION");
   complete_write();next_error=0;next_bad_id=0;
   if(!busy||!protocol_error)$fatal(1,"NATIVE_ERROR_QUARANTINE");reset_quiesced();
  end
  // A pre-fault write offer is already owned by the upstream adapter, even
  // while a locked read wins the physical port. It must drain on a safe port.
  mem_ready[0]=0;tick(4);offer_read(0,52'h1000,165);tick(2);
  before_w=waccepted;offer_write(52'h1600,166);tick(2);
  inject_bvalid[1]=1;tick(3);
  if(!protocol_error||m_bready[1])$fatal(1,"NATIVE_PREEXISTING_OFFER_QUARANTINE");
  mem_ready[0]=1;accepted_read(0);
  for(integer waitcycle=0;waitcycle<8&&bqueued[0]+bqueued[1]<waccepted;waitcycle++)tick();
  if(waccepted!=before_w+1||bqueued[0]+bqueued[1]!=waccepted)$fatal(1,"NATIVE_PREFAULT_WRITE_OFFER_DRAIN");
  s_awvalid=0;s_wvalid=0;complete_write();complete_read(0,pattern(0));
  before_w=waccepted;offer_write(52'h1680,167);tick(4);
  if(waccepted!=before_w||m_awvalid[0]||s_bvalid||m_bready[1])$fatal(1,"NATIVE_POSTFAULT_FRESH_WRITE_BLOCKED");
  s_awvalid=0;s_wvalid=0;inject_bvalid=0;reset_quiesced();
  // Unsolicited other-channel B is retained; genuine accepted B still drains.
  offer_write(52'h1500,160);accepted_write();inject_bvalid[1]=1;tick(3);
  if(!protocol_error||m_bready[1])$fatal(1,"NATIVE_WRONG_CHANNEL_B_QUARANTINE");
  complete_write();
  if(m_bready[1]||!busy||!protocol_error)$fatal(1,"NATIVE_WRONG_CHANNEL_B_DISCARDED");
  // The quarantined unsolicited B cannot become a future write's response.
  offer_write(52'h1540,161);tick(4);
  if(m_bready[1]||s_bvalid||s_awready||m_awvalid[1])$fatal(1,"NATIVE_UNSOLICITED_B_NOT_RETIRED");
  s_awvalid=0;s_wvalid=0;
  inject_bvalid=0;reset_quiesced();
  // If that preexisting write targets the unsolicited-B channel itself,
  // the already admitted read drains, while uncertain write custody is held.
  mem_ready[1]=0;tick(4);offer_read(1,52'h1040,168);tick(2);
  before_w=waccepted;offer_write(52'h16c0,169);tick(2);
  inject_bvalid[1]=1;tick(3);mem_ready[1]=1;accepted_read(1);tick(8);
  if(waccepted!=before_w+1||bqueued[1]!=0||m_awvalid[1]||s_awready||s_bvalid||m_bready[1]||!busy||!protocol_error)
   $fatal(1,"NATIVE_PREFAULT_QUARANTINED_WRITE_HELD");
  complete_read(1,pattern(1));
  if(waccepted!=bqueued[0]+bqueued[1]+1||supplied_b!=bcompleted[0]+bcompleted[1]||
     raccepted[1]!=rqueued[1]||rqueued[1]!=supplied_r[1])$fatal(1,"NATIVE_PENDING_QUARANTINE_ACCOUNTING");tick(6);
  if(m_bready[1]||s_bvalid||s_awready||!busy||!protocol_error)
   $fatal(1,"NATIVE_QUARANTINE_REQUIRES_QUIESCED_RESET");
  $display("NATIVE_TWO_CHANNEL_MC_PASS physical_rows ciphertext64 partial_tag stalls collisions B_R_backpressure errors quiesced_reset held_quarantine");$finish;
 end
 initial begin #200000;$fatal(1,"NATIVE_TWO_CHANNEL_WRITE_CAPTURE_OR_DRAIN_TIMEOUT");end
endmodule
