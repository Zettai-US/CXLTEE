`timescale 1ns/1ps
// Native coupled-write router for the board's two 64-byte striped MC ports.
// Local slots retain each coupled AW/W and each channel AR at upstream READY.
// Registered presentation owns the selected MC offer through physical enqueue.
// The actual vendor frontend enqueues at most one request per port per cycle.
// Locks preserve a selected offer under stalls; round-robin resolves collisions.
// One native write owns B globally. Quiesced hard reset is the only flush.
module cxltee_native_two_channel_mc(
 input logic clk,
 input logic rst_n,
 input logic [7:0] s_awid,
 input logic [51:0] s_awaddr,
 input logic [9:0] s_awlen,
 input logic [2:0] s_awsize,
 input logic [1:0] s_awburst,
 input logic s_awvalid,
 output logic s_awready,
 input logic [511:0] s_wdata,
 input logic [63:0] s_wstrb,
 input logic s_wlast,
 input logic s_wvalid,
 output logic s_wready,
 output logic [7:0] s_bid,
 output logic [1:0] s_bresp,
 output logic s_bvalid,
 input logic s_bready,
 input logic [1:0] [7:0] r_arid,
 input logic [1:0] [51:0] r_araddr,
 input logic [1:0] [9:0] r_arlen,
 input logic [1:0] [2:0] r_arsize,
 input logic [1:0] [1:0] r_arburst,
 input logic [1:0] [2:0] r_arprot,
 input logic [1:0] [3:0] r_arqos,
 input logic [1:0] [3:0] r_arcache,
 input logic [1:0] [1:0] r_arlock,
 input logic [1:0] [3:0] r_arregion,
 input logic [1:0] r_aruser,
 input logic [1:0] r_arvalid,
 output logic [1:0] r_arready,
 output logic [1:0] [7:0] r_rid,
 output logic [1:0] [511:0] r_rdata,
 output logic [1:0] [1:0] r_rresp,
 output logic [1:0] r_rlast,
 output logic [1:0] r_ruser,
 output logic [1:0] r_rvalid,
 input logic [1:0] r_rready,
 output logic [1:0] [7:0] m_awid,
 output logic [1:0] [51:0] m_awaddr,
 output logic [1:0] [9:0] m_awlen,
 output logic [1:0] [2:0] m_awsize,
 output logic [1:0] [1:0] m_awburst,
 output logic [1:0] m_awvalid,
 input logic [1:0] m_awready,
 output logic [1:0] [511:0] m_wdata,
 output logic [1:0] [63:0] m_wstrb,
 output logic [1:0] m_wlast,
 output logic [1:0] m_wvalid,
 input logic [1:0] m_wready,
 input logic [1:0] [7:0] m_bid,
 input logic [1:0] [1:0] m_bresp,
 input logic [1:0] m_bvalid,
 output logic [1:0] m_bready,
 output logic [1:0] [7:0] m_arid,
 output logic [1:0] [51:0] m_araddr,
 output logic [1:0] [9:0] m_arlen,
 output logic [1:0] [2:0] m_arsize,
 output logic [1:0] [1:0] m_arburst,
 output logic [1:0] [2:0] m_arprot,
 output logic [1:0] [3:0] m_arqos,
 output logic [1:0] [3:0] m_arcache,
 output logic [1:0] [1:0] m_arlock,
 output logic [1:0] [3:0] m_arregion,
 output logic [1:0] m_aruser,
 output logic [1:0] m_arvalid,
 input logic [1:0] m_arready,
 input logic [1:0] [7:0] m_rid,
 input logic [1:0] [511:0] m_rdata,
 input logic [1:0] [1:0] m_rresp,
 input logic [1:0] m_rlast,
 input logic [1:0] m_ruser,
 input logic [1:0] m_rvalid,
 output logic [1:0] m_rready,
 output logic busy,
 output logic protocol_error
);

 logic write_active, write_channel, write_offer_owned;
 logic [7:0] write_id;
 logic [1:0] read_active, offer_locked, locked_write, prefer_write;
 logic [1:0] b_quarantined, r_quarantined, read_offer_owned;
 logic [1:0][7:0] read_id;
 logic [1:0] choose_write, choose_read, write_waiting, read_waiting, request_fire;
 wire requested_channel=s_awaddr[6];

 // Independent sticky owners keep the request-shape cone and each physical
 // response channel local. Public fault visibility remains on the detecting edge.
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic write_protocol_error_q;
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic [1:0] channel_protocol_error_q;
 // Aggregate the exact next sticky fault state on the same detecting edge.
 // The private channel/shape owners remain intact. No fault/revoke/public
 // signal gains a cycle, and already presented obligations still drain.
 wire write_protocol_error_event=
  s_awvalid&&s_wvalid&&!write_offer_owned&&!write_active&&
  (s_awlen!=0||s_awsize!=6||s_awburst!=1||!s_wlast);
 wire [1:0] channel_protocol_error_event;
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic protocol_error_aggregate_q;
 assign protocol_error=protocol_error_aggregate_q;
 always_ff @(posedge clk or negedge rst_n)begin
  if(!rst_n)protocol_error_aggregate_q<=0;
  else protocol_error_aggregate_q<=write_protocol_error_q||(|channel_protocol_error_q)||
        write_protocol_error_event||(|channel_protocol_error_event);
 end
 always_ff @(posedge clk or negedge rst_n)begin
  if(!rst_n)write_protocol_error_q<=0;
  else if(write_protocol_error_event)write_protocol_error_q<=1;
 end
 for(genvar ec=0;ec<2;ec++)begin: local_protocol_error
  assign channel_protocol_error_event[ec]=
   (m_bvalid[ec]&&
    (!write_active||write_channel!=1'(ec)||m_bid[ec]!=write_id||m_bresp[ec]!=0))||
   (m_rvalid[ec]&&
    (!read_active[ec]||m_rid[ec]!=read_id[ec]||m_rresp[ec]!=0))||
   (choose_write[ec]&&(m_awready[ec]!=m_wready[ec]));
  always_ff @(posedge clk or negedge rst_n)begin
   if(!rst_n)channel_protocol_error_q[ec]<=0;
   else if(channel_protocol_error_event[ec])channel_protocol_error_q[ec]<=1;
  end
 end

 typedef struct packed {
  logic [7:0] id; logic [51:0] addr; logic [9:0] len;
  logic [2:0] size; logic [1:0] burst;
  logic [511:0] data; logic [63:0] strb; logic last;
 } write_record_t;
 write_record_t write_q;
 logic [1:0][7:0] rq_id;
 logic [1:0][51:0] rq_addr;
 logic [1:0][9:0] rq_len;
 logic [1:0][2:0] rq_size, rq_prot;
 logic [1:0][1:0] rq_burst, rq_lock;
 logic [1:0][3:0] rq_qos, rq_cache, rq_region;
 logic [1:0] rq_user;
 // Slots are non-fall-through. Capacity remains occupied through real B/RLAST;
 // pending custody does not make an unsolicited response physically eligible.
 // No byte-address transformation: the unchanged vendor frontend removes bit6.
 for(genvar c=0;c<2;c++)begin: channel_payload
  assign m_awid[c]=write_q.id;
  assign m_awaddr[c]=write_q.addr;
  assign m_awlen[c]=write_q.len;
  assign m_awsize[c]=write_q.size;
  assign m_awburst[c]=write_q.burst;
  assign m_wdata[c]=write_q.data;
  assign m_wstrb[c]=write_q.strb;
  assign m_wlast[c]=write_q.last;
  assign m_arid[c]=rq_id[c];
  assign m_araddr[c]=rq_addr[c];
  assign m_arlen[c]=rq_len[c];
  assign m_arsize[c]=rq_size[c];
  assign m_arburst[c]=rq_burst[c];
  assign m_arprot[c]=rq_prot[c];
  assign m_arqos[c]=rq_qos[c];
  assign m_arcache[c]=rq_cache[c];
  assign m_arlock[c]=rq_lock[c];
  assign m_arregion[c]=rq_region[c];
  assign m_aruser[c]=rq_user[c];
  assign r_rid[c]=m_rid[c];
  assign r_rdata[c]=m_rdata[c];
  assign r_rresp[c]=m_rresp[c];
  assign r_rlast[c]=m_rlast[c];
  assign r_ruser[c]=m_ruser[c];
  assign r_rvalid[c]=rst_n&&read_active[c]&&!r_quarantined[c]&&m_rvalid[c];
  assign m_rready[c]=rst_n&&read_active[c]&&!r_quarantined[c]&&r_rready[c];
 end

 // Upstream acceptance depends only on local capacity, sticky fault and the
 // coupled input contract. In particular no MC READY participates in this cone.
 assign s_awready=rst_n&&!protocol_error&&!write_offer_owned&&!write_active&&s_awvalid&&s_wvalid;
 assign s_wready=s_awready;
 assign r_arready={2{rst_n&&!protocol_error}}&~read_offer_owned&~read_active;
 always_comb begin
  choose_write='0;choose_read='0;write_waiting='0;read_waiting='0;
  request_fire='0;m_awvalid='0;m_wvalid='0;m_arvalid='0;
  for(integer c=0;c<2;c++)begin
   write_waiting[c]=write_offer_owned&&(write_channel==1'(c))&&!b_quarantined[c];
   read_waiting[c]=read_offer_owned[c]&&!r_quarantined[c];
   // Once presented, a later fault/quarantine cannot withdraw VALID or payload.
   choose_write[c]=rst_n&&offer_locked[c]&&locked_write[c];
   choose_read[c]=rst_n&&offer_locked[c]&&!locked_write[c];
   m_awvalid[c]=choose_write[c];m_wvalid[c]=choose_write[c];m_arvalid[c]=choose_read[c];
   request_fire[c]=(choose_write[c]&&m_awready[c]&&m_wready[c])||
                   (choose_read[c]&&m_arready[c]);
  end
 end

 // Only prior physical enqueue authorizes a response. A same-edge first
 // enqueue cannot claim an earlier B/R. Permanent per-response-port quarantine
 // holds uncertain obligations; safe pre-fault pending work still drains.
 assign s_bid=m_bid[write_channel];
 assign s_bresp=m_bresp[write_channel];
 assign s_bvalid=rst_n&&write_active&&!b_quarantined[write_channel]&&m_bvalid[write_channel];
 always_comb begin
  m_bready='0;
  if(rst_n&&write_active&&!b_quarantined[write_channel])m_bready[write_channel]=s_bready;
 end
 assign busy=rst_n&&(write_active||write_offer_owned||(|read_offer_owned)||(|read_active)||(|offer_locked)||
                   s_awvalid||s_wvalid||(|r_arvalid)||(|m_bvalid)||
                   (|m_rvalid)||(|b_quarantined)||(|r_quarantined)||protocol_error);

 always_ff @(posedge clk or negedge rst_n)begin
  if(!rst_n)begin
   write_active<=0;write_channel<=0;write_id<=0;write_offer_owned<=0;
   read_active<=0;read_id<=0;offer_locked<=0;locked_write<=0;
   prefer_write<='1;b_quarantined<=0;r_quarantined<=0;read_offer_owned<=0;
   write_q<='0;rq_id<=0;rq_addr<=0;rq_len<=0;rq_size<=0;rq_burst<=0;
   rq_prot<=0;rq_qos<=0;rq_cache<=0;rq_lock<=0;rq_region<=0;rq_user<=0;
  end else begin
   if(s_awvalid&&s_awready)begin
    write_offer_owned<=1;write_channel<=requested_channel;write_id<=s_awid;
    write_q<={s_awid,s_awaddr,s_awlen,s_awsize,s_awburst,s_wdata,s_wstrb,s_wlast};
       end
   if(s_bvalid&&s_bready)write_active<=0;
   for(integer c=0;c<2;c++)begin
    if(request_fire[c])begin
     offer_locked[c]<=0;
     // Fairness advances only at real physical enqueue, never local capture.
     prefer_write[c]<=choose_read[c];
     if(choose_write[c])begin write_offer_owned<=0;write_active<=1;end
     else begin read_offer_owned[c]<=0;read_active[c]<=1;end
    end else if(!offer_locked[c])begin
     if(write_waiting[c]||read_waiting[c])begin
      offer_locked[c]<=1;
      locked_write[c]<=write_waiting[c]&&(!read_waiting[c]||prefer_write[c]);
     end
    end
    if(r_arvalid[c]&&r_arready[c])begin
     read_offer_owned[c]<=1;read_id[c]<=r_arid[c];
     {rq_id[c],rq_addr[c],rq_len[c],rq_size[c],rq_burst[c],
      rq_prot[c],rq_qos[c],rq_cache[c],rq_lock[c],rq_region[c],rq_user[c]}<={r_arid[c],r_araddr[c],r_arlen[c],r_arsize[c],r_arburst[c],
                 r_arprot[c],r_arqos[c],r_arcache[c],r_arlock[c],r_arregion[c],r_aruser[c]};
    end
    if(r_rvalid[c]&&r_rready[c]&&r_rlast[c])read_active[c]<=0;
    if(m_bvalid[c])begin
     if(!write_active||write_channel!=1'(c))begin
      b_quarantined[c]<=1;
     end
         end
    if(m_rvalid[c])begin
     if(!read_active[c])begin
      r_quarantined[c]<=1;
     end
    end
       end
  end
 end

`ifndef SYNTHESIS
 for(genvar c=0;c<2;c++)begin: contracts
  assert property(@(posedge clk) disable iff(!rst_n)
   r_quarantined[c] |-> !m_rready[c]&&!r_rvalid[c])
   else $error("NATIVE_MC_UNOWNED_R_QUARANTINE");
  assert property(@(posedge clk) disable iff(!rst_n)
   b_quarantined[c] |-> !m_bready[c])
   else $error("NATIVE_MC_UNSOLICITED_B_QUARANTINE");
  assert property(@(posedge clk) disable iff(!rst_n)
   m_awvalid[c] |-> m_wvalid[c]&&!m_arvalid[c])
   else $error("NATIVE_MC_REQUEST_EXCLUSION");
  assert property(@(posedge clk) disable iff(!rst_n)
   m_awvalid[c]&&!(m_awready[c]&&m_wready[c]) |=> m_awvalid[c]&&
    $stable({m_awid[c],m_awaddr[c],m_awlen[c],m_awsize[c],m_awburst[c],
             m_wdata[c],m_wstrb[c],m_wlast[c]}))
   else $error("NATIVE_MC_STALLED_WRITE_STABLE");
  assert property(@(posedge clk) disable iff(!rst_n)
   m_arvalid[c]&&!m_arready[c] |=> m_arvalid[c]&&
    $stable({m_arid[c],m_araddr[c],m_arlen[c],m_arsize[c],m_arburst[c],
             m_arprot[c],m_arqos[c],m_arcache[c],m_arlock[c],m_arregion[c],m_aruser[c]}))
   else $error("NATIVE_MC_STALLED_READ_STABLE");
 end
 assert property(@(posedge clk) disable iff(!rst_n) s_awready==s_wready)
  else $error("NATIVE_MC_COUPLED_READY");
`endif
endmodule
