`timescale 1ns/1ps
// Public synthetic payloads; backend READY/B/R are direct models, not hardware proof.
// Actual vendor request frontends are exercised in the separate actual-MC bench.
module tb_native_router_local_custody;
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


 integer wa=0,we=0,ra[2],re[2],bc=0,rc[2];
 integer mode=0,portno=0,phase=0,kind=0;
 logic [1:0] backend_ready=0;
 logic [1:0] aw_ready_mask=3,w_ready_mask=3;
 assign m_awready=backend_ready&aw_ready_mask;
 assign m_wready=backend_ready&w_ready_mask;
 assign m_arready=backend_ready;
 always @(posedge clk)begin
  if(rst_n)begin
   if(s_awvalid&&s_awready)wa<=wa+1;
   if(s_bvalid&&s_bready)bc<=bc+1;
   for(integer c=0;c<2;c++)begin
    if(r_arvalid[c]&&r_arready[c])ra[c]<=ra[c]+1;
    if(m_awvalid[c]&&m_awready[c]&&m_wready[c])we<=we+1;
    if(m_arvalid[c]&&m_arready[c])re[c]<=re[c]+1;
    if(r_rvalid[c]&&r_rready[c]&&r_rlast[c])rc[c]<=rc[c]+1;
   end
  end
 end
 task automatic tick(input integer n=1);
  for(integer i=0;i<n;i++)@(negedge clk);
 endtask
 task automatic write_offer(input integer ch=0);
  s_awid=8'h53;s_awaddr=52'h1400+52'(ch*64);s_awlen=0;s_awsize=6;s_awburst=1;
  s_wdata={16{32'h1234abcd}};s_wstrb=64'h000000000000ffff;s_wlast=1;s_awvalid=1;s_wvalid=1;
 endtask
 task automatic read_offer(input integer ch=0);
  r_arid[ch]=8'h62;r_araddr[ch]=52'h1800+52'(ch*64);r_arlen[ch]=3;r_arsize[ch]=6;r_arburst[ch]=1;
  r_arprot[ch]=5;r_arqos[ch]=9;r_arcache[ch]=10;r_arlock[ch]=2;r_arregion[ch]=7;r_aruser[ch]=1;
  r_arvalid[ch]=1;
 endtask
 task automatic mutate_inputs;
  s_awvalid=0;s_wvalid=0;s_awid=0;s_awaddr=0;s_awlen=10'h3ff;s_awsize=0;s_awburst=0;
  s_wdata='1;s_wstrb='1;s_wlast=0;r_arvalid=0;
  r_arid=0;r_araddr=0;r_arlen=0;r_arsize=0;r_arburst=0;
  r_arprot=0;r_arqos=0;r_arcache=0;r_arlock=0;r_arregion=0;r_aruser=0;
 endtask
 task automatic check_write(input integer ch=0,input bit malformed=0);
  if(!m_awvalid[ch]||!m_wvalid[ch]||m_awvalid[1-ch]||m_arvalid[ch]||
    {m_awid[ch],m_awaddr[ch],m_awlen[ch],m_awsize[ch],m_awburst[ch],m_wdata[ch],m_wstrb[ch],m_wlast[ch]}!==
    {8'h53,52'h1400+52'(ch*64),malformed?10'd2:10'd0,3'd6,2'd1,{16{32'h1234abcd}},64'hffff,1'b1})
   $fatal(1,"NATIVE_ROUTER_CAPTURE_WRITE_PAYLOAD");
 endtask
 task automatic check_read(input integer ch=0);
  if(!m_arvalid[ch]||m_awvalid[ch]||
    {m_arid[ch],m_araddr[ch],m_arlen[ch],m_arsize[ch],m_arburst[ch],m_arprot[ch],m_arqos[ch],m_arcache[ch],m_arlock[ch],m_arregion[ch],m_aruser[ch]}!==
    {8'h62,52'h1800+52'(ch*64),10'd3,3'd6,2'd1,3'd5,4'd9,4'd10,2'd2,4'd7,1'b1})
   $fatal(1,"NATIVE_ROUTER_CAPTURE_READ_PAYLOAD");
 endtask
 task automatic response_b(input integer ch=0,input bit fault=0);
  m_bid[ch]=fault?8'hd3:8'h53;m_bresp[ch]=fault?2'b10:0;m_bvalid[ch]=1;
 endtask
 task automatic response_r(input integer ch=0,input bit fault=0);
  m_rid[ch]=fault?8'he2:8'h62;m_rdata[ch]={16{32'h76543210}};m_rresp[ch]=fault?2'b10:0;
  m_rlast[ch]=0;m_ruser[ch]=1;m_rvalid[ch]=1;
 endtask
 task automatic inject_fault(input integer k=0,input integer ch=0);
  if(k==0)response_b(ch,1);else if(k==1)response_r(ch,1);
  else if(k==2)response_b(1-ch,1);else response_r(1-ch,1);
 endtask
 task automatic fresh_blocked;
  write_offer(1-portno);read_offer(1-portno);#1;
  if(s_awready||s_wready||(|r_arready))$fatal(1,"NATIVE_POSTFAULT_FRESH_SLOT_BLOCKED");
  s_awvalid=0;s_wvalid=0;r_arvalid=0;
 endtask
 task automatic normal;
  // AW-only and W-only cannot acquire local custody.
  write_offer(portno);s_wvalid=0;#1;if(s_awready||s_wready)$fatal(1,"NATIVE_COUPLED_LOCAL_ACCEPTANCE");
  tick();s_awvalid=0;s_wvalid=1;#1;if(s_awready||s_wready)$fatal(1,"NATIVE_COUPLED_LOCAL_ACCEPTANCE");
  tick();write_offer(portno);read_offer(portno);read_offer(1-portno);#1;
  if(!s_awready||!s_wready||r_arready!=3||m_awvalid!=0||m_arvalid!=0)
   $fatal(1,"NATIVE_ROUTER_LOCAL_CUSTODY_REQUIRED");
  tick();mutate_inputs();#1;
  if(wa!=1||ra[0]!=1||ra[1]!=1||we!=0||re[0]!=0||re[1]!=0||m_awvalid!=0||m_arvalid!=0||!busy)
   $fatal(1,"NATIVE_ROUTER_NONFALLTHROUGH_COUNTS");
  tick();repeat(5)begin
   check_write(portno);check_read(1-portno);
   // A second read while the retained first request is pending cannot be
   // advertised; this checker detects bypass of actual local slot ownership.
   if(r_arready!=0)$fatal(1,"NATIVE_READ_QUEUE_ACCOUNTING");
   if(we!=0||re[0]!=0||re[1]!=0||s_bvalid||r_rvalid!=0||!busy)$fatal(1,"NATIVE_ROUTER_NO_EARLY_RESPONSE");tick();
  end
  backend_ready=3;tick();
  if(we!=1||re[1-portno]!=1||re[portno]!=0)$fatal(1,"NATIVE_ROUTER_PHYSICAL_ENQUEUE_COUNTS");
  tick();check_read(portno);tick();
  if(re[portno]!=1)$fatal(1,"NATIVE_ROUTER_READ_WRITE_FAIRNESS");
  response_b(portno);response_r(portno);response_r(1-portno);tick();
  repeat(3)begin
   if(!s_bvalid||r_rvalid!=3||s_bid!=8'h53||s_bresp!=0||r_rdata[portno]!=m_rdata[portno]||!busy)
    $fatal(1,"NATIVE_ROUTER_REAL_RESPONSE_STABILITY");
   if(s_awready||r_arready!=0)$fatal(1,"NATIVE_READ_QUEUE_ACCOUNTING");tick();
  end
  s_bready=1;r_rready=3;tick();s_bready=0;m_bvalid=0;
  if(bc!=1||rc[0]!=0||rc[1]!=0||r_arready!=0||!busy)$fatal(1,"NATIVE_ROUTER_RLAST_CUSTODY");
  m_rlast=3;tick();r_rready=0;m_rvalid=0;tick();
  if(busy||protocol_error||wa!=we||ra[0]!=re[0]||ra[1]!=re[1]||rc[0]!=1||rc[1]!=1)
   $fatal(1,"NATIVE_ROUTER_CUSTODY_FINAL_COUNTS");
  // A write-only enqueue leaves the next collision favoring read. Capture
  // and long stalls cannot toggle preference before the physical grant.
  write_offer(portno);tick();mutate_inputs();tick(2);
  response_b(portno);s_bready=1;tick();m_bvalid=0;s_bready=0;tick();
  backend_ready=0;write_offer(portno);read_offer(portno);tick();mutate_inputs();tick();
  repeat(4)begin check_read(portno);tick();end
  backend_ready=3;tick();tick();check_write(portno);tick();
  response_b(portno);response_r(portno);m_rlast[portno]=1;s_bready=1;r_rready[portno]=1;tick();
  m_bvalid=0;m_rvalid=0;s_bready=0;r_rready=0;tick();
  if(busy||protocol_error||wa!=3||we!=3||bc!=3)$fatal(1,"NATIVE_ROUTER_REPEAT_FAIRNESS");
 endtask
 task automatic fault_matrix;
  // phase 0: accepted alongside fault, before registered presentation;
  // phase 1: presented and stalled; phase 2: same-edge physical enqueue;
  // phase 3: physically active; phase 4: genuine response completing.
  write_offer(portno);read_offer(portno);
  if(phase==0)inject_fault(kind,portno);
  tick();mutate_inputs();
  if(phase!=0)begin
   tick();check_write(portno);
   if(phase==1)inject_fault(kind,portno);
   else begin
    backend_ready=3;
    if(phase==2)inject_fault(kind,portno);
    tick();
    if(phase>=3)begin
     tick();tick();
     if(we!=1||re[portno]!=1)$fatal(1,"NATIVE_ROUTER_MATRIX_ENQUEUE");
     if(phase==4)begin s_bready=1;r_rready[portno]=1;m_rlast[portno]=1;end
     inject_fault(kind,portno);
     if(phase==4&&kind==1)m_rlast[portno]=1;
    end
   end
  end
  tick();
  s_bready=0;r_rready=0;
  if(!protocol_error||!busy)$fatal(1,"NATIVE_ROUTER_IMMEDIATE_STICKY_FAULT");
  fresh_blocked();
  if(phase==0)begin
   // The quarantine existed before arbitration; only that response class is
   // held. Independent prefault custody can still be presented and drained.
   if(kind==0&&m_awvalid[portno])$fatal(1,"NATIVE_ROUTER_PREPRESENT_B_QUARANTINE");
   if(kind==1&&m_arvalid[portno])$fatal(1,"NATIVE_ROUTER_PREPRESENT_R_QUARANTINE");
  end else if(phase==1)begin
   repeat(4)begin check_write(portno);tick();end
  end
  backend_ready=3;tick(6);
  if(kind==0&&phase==0)begin
   if(we!=0||re[portno]!=1)$fatal(1,"NATIVE_ROUTER_PENDING_WRITE_HELD");
  end else if(we!=1)$fatal(1,"NATIVE_PREFAULT_WRITE_OFFER_DRAIN");
  if(kind==1&&phase<=2)begin
   if(re[portno]!=0)$fatal(1,"NATIVE_ROUTER_PENDING_READ_HELD");
  end else if(re[portno]!=1)$fatal(1,"NATIVE_PREFAULT_READ_OFFER_DRAIN");
  // Early matching-looking B/R never becomes an owner after enqueue.
  if(kind==0&&phase<=2&&(s_bvalid||m_bready[portno]))$fatal(1,"NATIVE_ROUTER_EARLY_B_QUARANTINE");
  if(kind==1&&phase<=2&&(r_rvalid[portno]||m_rready[portno]))$fatal(1,"UNOWNED_READ_RESPONSE_REUSED");
  if(kind==2&&m_bready[1-portno])$fatal(1,"NATIVE_ROUTER_WRONG_PORT_B");
  if(kind==3&&(r_rvalid[1-portno]||m_rready[1-portno]))$fatal(1,"NATIVE_ROUTER_WRONG_PORT_R");
  // Supply genuine responses to independently safe physically enqueued owners.
  if(!(kind==0&&phase<=2)&&!(phase==4&&kind==0))response_b(portno);
  if(!(kind==1&&phase<=2)&&!(phase==4&&kind==1))response_r(portno);
  tick();
  if(!(kind==0&&phase<=2)&&!(phase==4&&kind==0)&&!s_bvalid)$fatal(1,"NATIVE_ROUTER_SAFE_B_DRAIN");
  if(!(kind==1&&phase<=2)&&!(phase==4&&kind==1)&&!r_rvalid[portno])$fatal(1,"NATIVE_ROUTER_SAFE_R_DRAIN");
  s_bready=1;r_rready[portno]=1;m_rlast[portno]=1;tick();
  if(!(kind==0&&phase<=2)&&bc!=1)$fatal(1,"NATIVE_ROUTER_B_COMPLETION_COUNT");
  if(!(kind==1&&phase<=2)&&rc[portno]!=1)$fatal(1,"NATIVE_ROUTER_R_COMPLETION_COUNT");
  m_bvalid=0;m_rvalid=0;s_bready=0;r_rready=0;tick();
  if(!protocol_error||!busy)$fatal(1,"NATIVE_ROUTER_FAULT_PERSISTENCE");
 endtask
 task automatic read_fault_matrix;
  read_offer(portno);
  if(phase==0)inject_fault(kind,portno);
  tick();mutate_inputs();
  if(phase!=0)begin
   tick();check_read(portno);
   if(phase==1)inject_fault(kind,portno);
   else begin
    backend_ready=3;if(phase==2)inject_fault(kind,portno);tick();
    if(re[portno]!=1)$fatal(1,"NATIVE_ROUTER_MATRIX_READ_ENQUEUE");
    if(phase>=3)begin
     if(phase==4)begin r_rready[portno]=1;end
     inject_fault(kind,portno);if(phase==4&&kind==1)m_rlast[portno]=1;
    end
   end
  end
  tick();r_rready=0;
  if(!protocol_error||!busy)$fatal(1,"NATIVE_ROUTER_READ_IMMEDIATE_FAULT");fresh_blocked();
  if(phase==0&&kind==1&&m_arvalid[portno])$fatal(1,"NATIVE_ROUTER_PREPRESENT_R_QUARANTINE");
  if(phase==1)repeat(4)begin check_read(portno);tick();end
  backend_ready=3;tick(5);
  if(phase==0&&kind==1)begin
   if(re[portno]!=0)$fatal(1,"NATIVE_ROUTER_PENDING_READ_HELD");
  end else if(re[portno]!=1)$fatal(1,"NATIVE_PREFAULT_READ_OFFER_DRAIN");
  if(kind==1&&phase<=2)begin
   if(r_rvalid[portno]||m_rready[portno])$fatal(1,"UNOWNED_READ_RESPONSE_REUSED");
  end else if(!(phase==4&&kind==1))begin
   response_r(portno);tick();
   if(!r_rvalid[portno]||r_rdata[portno]!=m_rdata[portno]||r_rresp[portno]!=m_rresp[portno]||r_rid[portno]!=m_rid[portno])
    $fatal(1,"NATIVE_ROUTER_READ_REAL_STATUS_FORWARD");
   r_rready[portno]=1;tick();
   if(rc[portno]!=0||r_arready[portno])$fatal(1,"NATIVE_ROUTER_RLAST_CUSTODY");
   m_rlast[portno]=1;tick();r_rready=0;
  end
  if(!(kind==1&&phase<=2)&&rc[portno]!=1)$fatal(1,"NATIVE_ROUTER_READ_COMPLETION_COUNT");
  if((kind==0&&m_bready[portno])||(kind==2&&m_bready[1-portno])||
     (kind==3&&(m_rready[1-portno]||r_rvalid[1-portno])))$fatal(1,"NATIVE_ROUTER_READ_WRONG_PORT_QUARANTINE");
  m_rvalid=0;m_bvalid=0;tick();
  if(!busy||!protocol_error)$fatal(1,"NATIVE_ROUTER_READ_FAULT_PERSISTENCE");
 endtask
 initial begin
  ra[0]=0;ra[1]=0;re[0]=0;re[1]=0;rc[0]=0;rc[1]=0;
  m_bid=0;m_bresp=0;m_bvalid=0;m_rid=0;m_rdata=0;m_rresp=0;m_rlast=0;m_ruser=0;m_rvalid=0;
  if($value$plusargs("MODE=%d",mode))begin end
  if($value$plusargs("PORT=%d",portno))begin end
  tick(3);rst_n=1;tick();
  if(mode==0)normal();
  else if(mode<=20)begin phase=(mode-1)/4;kind=(mode-1)%4;fault_matrix();end
  else if(mode==21)begin
   write_offer(portno);s_awlen=2;tick();mutate_inputs();tick();
   if(!protocol_error)$fatal(1,"NATIVE_ROUTER_MALFORMED_STICKY");
   check_write(portno,1);backend_ready=3;tick();response_b(portno);s_bready=1;tick();
   if(bc!=1)$fatal(1,"NATIVE_ROUTER_MALFORMED_REAL_B");
  end else if(mode==22)begin
   write_offer(portno);tick();mutate_inputs();tick();
   backend_ready=3;w_ready_mask[portno]=0;tick();
   if(!protocol_error||we!=0)$fatal(1,"NATIVE_ROUTER_SHARED_READY_MISMATCH");
   repeat(3)begin check_write(portno);tick();end
   w_ready_mask=3;tick();response_b(portno);s_bready=1;tick();
   if(we!=1||bc!=1)$fatal(1,"NATIVE_ROUTER_READY_MISMATCH_DRAIN");
  end else if(mode>=23&&mode<=42)begin phase=(mode-23)/4;kind=(mode-23)%4;read_fault_matrix();end
  else $fatal(1,"CUSTODY_UNKNOWN_MODE");
  $display("NATIVE_ROUTER_LOCAL_CUSTODY_PASS mode=%0d port=%0d localW=%0d enqueueW=%0d localR=%0d/%0d enqueueR=%0d/%0d",mode,portno,wa,we,ra[0],ra[1],re[0],re[1]);$finish;
 end
 initial begin #20000;$fatal(1,"CUSTODY_TIMEOUT");end
endmodule
