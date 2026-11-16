// Two physical ingress ports share one trusted scalar native crypto context.
// Only checked encrypted lines enter bounded storage; no raw DDR forwarding.
module cxltee_native_striped_hdm_endpoint #(
 parameter logic [63:0] HDM_BASE=0, HDM_BYTES=64'h400000000
)(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic [1:0] ingress_write_pending,input logic transport_busy,
 input logic cfg_write,cfg_read,input logic [11:0] cfg_address,
 input logic [31:0] cfg_writedata,input logic [3:0] cfg_byteenable,
 output logic cfg_ready,output logic [31:0] cfg_readdata,
 input logic [1:0][7:0] s_awid,input logic [1:0][51:0] s_awaddr,input logic [1:0][9:0] s_awlen,
 input logic [1:0][2:0] s_awsize,input logic [1:0][1:0] s_awburst,input logic [1:0] s_awvalid,output logic [1:0] s_awready,
 input logic [1:0][511:0] s_wdata,input logic [1:0][63:0] s_wstrb,input logic [1:0] s_wlast,s_wvalid,output logic [1:0] s_wready,
 output logic [1:0][7:0] s_bid,output logic [1:0][1:0] s_bresp,output logic [1:0] s_bvalid,input logic [1:0] s_bready,
 output logic [7:0] m_awid,output logic [51:0] m_awaddr,output logic [9:0] m_awlen,
 output logic [2:0] m_awsize,output logic [1:0] m_awburst,output logic m_awvalid,input logic m_awready,
 output logic [511:0] m_wdata,output logic [63:0] m_wstrb,output logic m_wlast,m_wvalid,input logic m_wready,
 input logic [7:0] m_bid,input logic [1:0] m_bresp,input logic m_bvalid,output logic m_bready,
 output logic authority_valid,publication_valid,output logic [63:0] publication_reservation_id,
 output logic busy,cleanup_done,quarantined,output logic [7:0] error_status,output logic k1_authenticated,
 output logic [31:0] public_progress
); // Bounded encrypted storage only. Every write (including scrub) uses one
 // arbitration point so this remains a single-write-port RAM candidate.
 (* ramstyle = "M20K" *) logic [511:0] encrypted_lines [0:67];
 logic [67:0] received;
 logic [6:0] unique_count, scrub_index, replay_index;
 logic bound,aborted,scrubbing,scrubbed,turn;
 logic [51:0] context_addr,base_addr;
 logic context_active,scalar_authority,scalar_busy,scalar_cleanup;
 logic scalar_publication,scalar_authenticated;
 logic [63:0] scalar_publication_id;
 logic [7:0] scalar_error;
 typedef enum logic [1:0] {P_IDLE,P_DATA,P_RESPONSE,P_FINAL} port_state_t;
 port_state_t port_state [0:1];
 logic [1:0][7:0] saved_id;
 logic [1:0][6:0] saved_index;
 logic [1:0][9:0] beats_left;
 logic [1:0] port_bad;
 logic [1:0][1:0] response;
 logic [1:0][51:0] offset;
 logic [1:0] aw_bad,w_bad;
 logic selected,have_data,aw_failure,w_failure,abort_now;
 // Compile M: the failure pulses are registered before entering the abort
 // chain (the admission strobe -> w_bad -> abort -> producer cone). A bad
 // beat is still rejected from storage instantly (store_line keeps the raw
 // check); the abort itself lags one cycle and the record drains to error —
 // the established tolerance. Authority/revoke terms stay raw (instant
 // suppression unchanged).
 logic aw_failure_q,w_failure_q;
 // Drain/scrub audit for the one-cycle abort lag these registers introduce:
 // a bad beat is never stored (store_line keeps the raw w_bad check, so the
 // offending beat is rejected in the cycle it arrives), and store_line is
 // already low in the next cycle because abort_now sees the registered pulse,
 // so no line is stored inside the lag window at all. Every accepted AW still
 // owns a B, and the port that took the bad beat is answered with 2'b10 in the
 // same cycle, so already stored lines drain to error responses rather than to
 // a publication. Anything stored earlier is covered by the bounded scrub:
 // replay is skipped on abort (R_IDLE retires to R_DONE) and the scrub zeroes
 // all 68 private lines before bound/admission can reopen.
 logic store_line;
 logic collector_busy;
 typedef enum logic [2:0] {R_IDLE,R_AW,R_W,R_B,R_DONE} replay_state_t;
 replay_state_t replay_state;
 logic [7:0] replay_bid;
 logic [1:0] replay_bresp;
 logic replay_awready,replay_wready,replay_bvalid;
 logic reset_n;
 // Declare the complete replay bus before any instance connection.
 logic [511:0] replay_ram_q;
 wire [511:0] replay_read_data = replay_ram_q;
 reset_sync striped_reset(.clk(hdm_clk),.rst_n_async(cfg_rst_n&&hdm_rst_n),.rst_n_sync(reset_n));

 always_comb begin
  for(integer p=0;p<2;p=p+1)begin
   offset[p]=s_awaddr[p]-base_addr;
   // Subtraction only indexes storage after ordered range/alignment checks.
   aw_bad[p]=!bound||!context_active||!scalar_authority||!admission_enable||aborted||
    s_awlen[p]!=0||s_awsize[p]!=6||s_awburst[p]!=1||1'(s_awaddr[p]>>6)!=1'(p)||
    s_awaddr[p]<base_addr||offset[p]>=52'd4352||(s_awaddr[p]&52'd63)!=0;
   if(!aw_bad[p])aw_bad[p]=received[7'(offset[p]>>6)];
   s_awready[p]=reset_n&&port_state[p]==P_IDLE&&
    ((bound&&context_active&&!aborted&&scalar_authority&&admission_enable&&unique_count<68&&!scrubbing)||ingress_write_pending[p]);
   s_bid[p]=saved_id[p];s_bresp[p]=response[p];s_bvalid[p]=reset_n&&port_state[p]==P_RESPONSE;
   w_bad[p]=port_bad[p]||s_wstrb[p]!=64'hffffffffffffffff||s_wlast[p]!=(beats_left[p]==0);
   if(!port_bad[p])w_bad[p]=w_bad[p]||received[saved_index[p]];
  end
  have_data=(port_state[0]==P_DATA)||(port_state[1]==P_DATA);
  // Only accepted AWs participate. Prefer available data, then apply the
  // rotating turn when both ports have data; an absent W never blocks its peer.
  selected=(port_state[turn]==P_DATA&&s_wvalid[turn])?turn:
           (port_state[!turn]==P_DATA&&s_wvalid[!turn])?!turn:
           (port_state[turn]==P_DATA)?turn:!turn;
  s_wready=0;
  if(reset_n&&have_data)s_wready[selected]=1;
  aw_failure=|(s_awvalid&s_awready&aw_bad);
  w_failure=have_data&&s_wvalid[selected]&&s_wready[selected]&&w_bad[selected];
  abort_now=aborted||(bound&&(!scalar_authority||external_revoke))||aw_failure_q||w_failure_q;
  store_line=have_data&&s_wvalid[selected]&&s_wready[selected]&&beats_left[selected]==0&&!w_bad[selected]&&!abort_now;
 end
 always_ff @(posedge hdm_clk)begin
  if(!reset_n)begin
   aw_failure_q<=0;w_failure_q<=0;
  end else begin
   aw_failure_q<=aw_failure;w_failure_q<=w_failure;
  end
 end
 // Exact-cycle local IDLE copies. The complete P_IDLE/P_RESPONSE exits
 // establish idle_q[p] == (port_state[p] == P_IDLE) after reset; accepted
 // AWs, responses and P_FINAL/replay ownership keep their original priority.
 // This is a state encoding copy, not a delayed busy/close indication.
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic [1:0] collector_idle_q;
 always_ff @(posedge hdm_clk or negedge reset_n) begin
  if(!reset_n) collector_idle_q<=2'b11;
  else for(integer p=0;p<2;p=p+1)
   collector_idle_q[p]<=
    ((port_state[p]==P_IDLE)&&!(s_awvalid[p]&&s_awready[p]))||
    ((port_state[p]==P_RESPONSE)&&s_bready[p]);
 end
 assign collector_busy=bound||scrubbing||!(&collector_idle_q)||(|ingress_write_pending);
 assign authority_valid=scalar_authority;
 assign publication_valid=scalar_publication&&!abort_now;
 assign publication_reservation_id=scalar_publication_id;
 assign k1_authenticated=scalar_authenticated;
 assign error_status=scalar_error;
 // Diagnostic state only: no address, payload, key, nonce or identity field.
 assign public_progress={scalar_error,scalar_authenticated,bound,aborted,scrubbing,
                         unique_count,replay_state,port_state[0],port_state[1],6'b0};
 assign busy=collector_busy||scalar_busy||transport_busy;
 assign cleanup_done=!collector_busy&&!transport_busy&&scalar_cleanup;

 // A record error aborts only the bound record. Installed authority/lifecycle
 // revocation still comes from the protected scalar controller, unchanged.
 cxltee_native_hdm_endpoint #(.HDM_BASE(HDM_BASE),.HDM_BYTES(HDM_BYTES)) scalar(
 .cfg_clk,.cfg_rst_n,.hdm_clk,.hdm_rst_n,.external_revoke,
 // Replay inherits the already admitted trusted context; closing external
 // admission alone cannot strand accepted encrypted data mid-replay.
 .admission_enable(admission_enable||context_active),
 .transport_busy(transport_busy||collector_busy),.ingress_record_abort(bound&&abort_now),
 .ingress_context_active(context_active),.ingress_context_addr(context_addr),
 // Only an internally accepted replay AW counts here. External gate custody
 // is transport_busy, and must never send scalar FINISH back to WAIT_AW.
 .ingress_write_pending(replay_state==R_W),
 .cfg_write,.cfg_read,.cfg_address,.cfg_writedata,.cfg_byteenable,.cfg_ready,.cfg_readdata,
 .s_awid(8'b0),.s_awaddr(base_addr+52'(replay_index)*52'd64),.s_awlen(10'b0),.s_awsize(3'd6),.s_awburst(2'd1),
 .s_awvalid(replay_state==R_AW&&!abort_now),.s_awready(replay_awready),
 .s_wdata(replay_read_data),.s_wstrb(64'hffffffffffffffff),.s_wlast(1'b1),.s_wvalid(replay_state==R_W),.s_wready(replay_wready),
 .s_bid(replay_bid),.s_bresp(replay_bresp),.s_bvalid(replay_bvalid),.s_bready(replay_state==R_B),
 .m_awid,.m_awaddr,.m_awlen,.m_awsize,.m_awburst,.m_awvalid,.m_awready,.m_wdata,.m_wstrb,.m_wlast,.m_wvalid,.m_wready,.m_bid,.m_bresp,.m_bvalid,.m_bready,
 .authority_valid(scalar_authority),.publication_valid(scalar_publication),.publication_reservation_id(scalar_publication_id),
 .busy(scalar_busy),.cleanup_done(scalar_cleanup),.quarantined,.error_status(scalar_error),.k1_authenticated(scalar_authenticated));

 // A valid replay W follows an edge without RAM store or scrub. The
 // reset-closed controller invariant establishes this for arbitrary external
 // traffic; valid WDATA therefore needs no read-through forwarding state.
 // The RAM still has defined synchronous OLD_DATA semantics; no collision
 // mode is waived. Raw abort/store/scrub controls and interface cycles stay.
 always_ff @(posedge hdm_clk) begin
  if(!reset_n || (replay_state!=R_AW && replay_state!=R_W))
   replay_ram_q<=0;
  else
   replay_ram_q<=encrypted_lines[replay_index];
 end

 // No reset fanout to all 34 Kibits of encrypted storage. Quiesced reset
 // starts the same bounded scrub used after success/abort, before admission.
 always_ff @(posedge hdm_clk)begin
  if(reset_n)begin
   if(store_line)encrypted_lines[saved_index[selected]]<=s_wdata[selected];
   else if(scrubbing)encrypted_lines[scrub_index]<=0;
  end
 end
 always_ff @(posedge hdm_clk or negedge reset_n)begin
  if(!reset_n)begin
   received<=0;unique_count<=0;scrub_index<=0;replay_index<=0;bound<=0;aborted<=0;scrubbing<=1;scrubbed<=0;turn<=0;base_addr<=0;
   replay_state<=R_IDLE;saved_id<=0;saved_index<=0;beats_left<=0;port_bad<=0;response<=0;
   for(integer p=0;p<2;p=p+1)port_state[p]<=P_IDLE;
  end else begin
   if(context_active&&!bound&&!scrubbing)begin
    bound<=1;base_addr<=context_addr;received<=0;unique_count<=0;aborted<=0;scrubbed<=0;replay_state<=R_IDLE;
   end
   if(bound&&abort_now)aborted<=1;
   for(integer p=0;p<2;p=p+1)begin
    if(s_awvalid[p]&&s_awready[p])begin
     saved_id[p]<=s_awid[p];saved_index[p]<=aw_bad[p]?7'd0:7'(offset[p]>>6);
     beats_left[p]<=s_awlen[p];port_bad[p]<=aw_bad[p]||abort_now;port_state[p]<=P_DATA;
    end
    // Registered B payload never changes while VALID is presented, including
    // revocation of an already successful collection acknowledgement.
    if(s_bvalid[p]&&s_bready[p])port_state[p]<=P_IDLE;
    if(port_state[p]==P_FINAL&&aborted&&!context_active&&replay_state==R_DONE)begin
     response[p]<=2'b10;port_state[p]<=P_RESPONSE;
    end
   end
   if(have_data&&s_wvalid[selected]&&s_wready[selected])begin
    turn<=!selected;
    if(w_bad[selected]||abort_now)port_bad[selected]<=1;
    if(beats_left[selected]!=0)beats_left[selected]<=beats_left[selected]-1'b1;
    else begin
     if(store_line)begin
      received[saved_index[selected]]<=1;unique_count<=unique_count+1'b1;
      if(unique_count==67)begin port_state[selected]<=P_FINAL;replay_state<=R_AW;replay_index<=0;end
      else begin response[selected]<=0;port_state[selected]<=P_RESPONSE;end
     end else begin response[selected]<=2'b10;port_state[selected]<=P_RESPONSE;end
    end
   end
   case(replay_state)
    R_IDLE:if(bound&&abort_now)replay_state<=R_DONE;
    R_AW:if(abort_now)replay_state<=R_DONE;else if(replay_awready)replay_state<=R_W;
    R_W:if(replay_wready)replay_state<=R_B;
    R_B:if(replay_bvalid)begin
     if(replay_bresp!=0||abort_now)begin aborted<=1;replay_state<=R_DONE;end
     else if(replay_index==67)begin
      replay_state<=R_DONE;
      for(integer p=0;p<2;p=p+1)if(port_state[p]==P_FINAL)begin response[p]<=replay_bresp;port_state[p]<=P_RESPONSE;end
     end else begin replay_index<=replay_index+1'b1;replay_state<=R_AW;end
    end
    default:begin end
   endcase
   // Abort never invents gate obligations. Drain only actual pending bits or
   // accepted per-port AW/W/B ownership, then scrub every private cache line.
   if(bound&&!context_active&&replay_state==R_DONE&&!scrubbed&&!scrubbing&&
      port_state[0]!=P_DATA&&port_state[1]!=P_DATA&&!(|ingress_write_pending))begin scrubbing<=1;scrub_index<=0;end
   if(scrubbing)begin
    if(scrub_index==67)begin scrubbing<=0;scrubbed<=1;received<=0;unique_count<=0;end
    else scrub_index<=scrub_index+1'b1;
   end
   if(bound&&scrubbed&&!context_active&&port_state[0]==P_IDLE&&port_state[1]==P_IDLE&&!(|ingress_write_pending))begin
    bound<=0;aborted<=0;replay_state<=R_IDLE;
   end
  end
 end
endmodule
