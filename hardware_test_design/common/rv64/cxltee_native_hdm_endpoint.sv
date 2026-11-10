// Scalar native crypto endpoint. Downstream writes use the MC coupled single-beat
// capture contract via u_native_mc_write_adapter, not independent AXI AW/W.
// Protected CSR pins represent trusted firmware MMIO ownership in this profile.
module cxltee_native_hdm_endpoint #(
 parameter logic [63:0] HDM_BASE=0, HDM_BYTES=64'h400000000
)(
 input logic cfg_clk,cfg_rst_n,hdm_clk,hdm_rst_n,external_revoke,admission_enable,
 input logic ingress_write_pending, transport_busy, ingress_record_abort,
 output logic ingress_context_active,output logic [51:0] ingress_context_addr,
 input logic cfg_write,cfg_read,input logic [11:0] cfg_address,
 input logic [31:0] cfg_writedata,input logic [3:0] cfg_byteenable,
 output logic cfg_ready,output logic [31:0] cfg_readdata,
 input logic [7:0] s_awid,input logic [51:0] s_awaddr,input logic [9:0] s_awlen,
 input logic [2:0] s_awsize,input logic [1:0] s_awburst,input logic s_awvalid,output logic s_awready,
 input logic [511:0] s_wdata,input logic [63:0] s_wstrb,input logic s_wlast,s_wvalid,output logic s_wready,
 output logic [7:0] s_bid,output logic [1:0] s_bresp,output logic s_bvalid,input logic s_bready,
 output logic [7:0] m_awid,output logic [51:0] m_awaddr,output logic [9:0] m_awlen,
 output logic [2:0] m_awsize,output logic [1:0] m_awburst,output logic m_awvalid,input logic m_awready,
 output logic [511:0] m_wdata,output logic [63:0] m_wstrb,output logic m_wlast,m_wvalid,input logic m_wready,
 input logic [7:0] m_bid,input logic [1:0] m_bresp,input logic m_bvalid,output logic m_bready,
 output logic authority_valid,publication_valid,output logic [63:0] publication_reservation_id,
 output logic busy,cleanup_done,quarantined,output logic [7:0] error_status,output logic k1_authenticated
);
 logic cv,cr,installed,csr_revoke,cfg_secrets_scrubbed,datapath_cleanup;logic [63:0] gen,rid,sid,ia,ca,ta;
 logic [1023:0] header;logic [255:0] k1,k2;logic [95:0] nonce;
 logic result_valid,result_success;logic [63:0] result_id;
 logic publication_pending;
 logic active,failed,ever_published,local_quarantine,producer_abort_seen;
 logic pcr,pir,pov,por,pdone;logic [63:0] pod;logic [7:0] pe;
 logic wdr,wsr,wcompletion,wreject,wquarantine,wcleanup;logic [63:0] completion_id;
 logic mc_write_busy;
 logic [7:0] writer_awid,writer_bid;
 logic [51:0] writer_awaddr;
 logic [2:0] writer_awsize;
 logic [1:0] writer_awburst,writer_bresp;
 logic writer_awvalid,writer_awready,writer_wvalid,writer_wready,writer_wlast,writer_bvalid,writer_bready;
 logic [511:0] writer_wdata;logic [63:0] writer_wstrb;
 logic [7:0] awlen8;logic [9:0] output_words;
 logic [511:0] line_local;logic [2:0] lane;logic [6:0] line_count;
 logic [9:0] drain_count,expected_beats;logic shape_bad;
 typedef enum logic [2:0] {WAIT_AW,WAIT_W,STREAM,RESPONSE,FINAL_WAIT,FINISH} state_t;
 state_t state;
 logic reset_n;
 reset_sync endpoint_reset(.clk(hdm_clk),.rst_n_async(cfg_rst_n&&hdm_rst_n),.rst_n_sync(reset_n));
 // Reservation generation capture. The control block owns the 64-bit
 // generation and commits it from the cfg mailbox through that block's own
 // dual-clock request/acknowledge, so this domain receives a register value
 // and never a live cfg bus. The value is nevertheless re-captured here into a
 // dedicated hdm register which alone reaches the crypto consumers: a routed
 // multi-bit bus must not be a compare operand at 400MHz, and this capture
 // point (together with the writer's own qualified capture) is what makes the
 // registered generation compares safe — no consumer can sample or hold
 // mixed-bit state, and a mid-record change still reaches the lifecycle check
 // one cycle later, so the abort event cannot be lost.
 (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
 logic [63:0] generation_captured_q;
 always_ff @(posedge hdm_clk or negedge reset_n)
  if(!reset_n)generation_captured_q<=0;
  else generation_captured_q<=gen;
 wire revoke=csr_revoke||external_revoke;
 wire abort_record=revoke||failed||ingress_record_abort;
 // Trusted reservation visibility for the external encrypted-input collector.
 assign ingress_context_active=active;
 assign ingress_context_addr=ia[51:0];
 wire admit_context=cv&&pcr&&wdr&&admission_enable&&!revoke&&!active&&!ingress_write_pending&&!transport_busy&&state==WAIT_AW&&!local_quarantine;
 assign cr=pcr&&wdr&&admission_enable&&!revoke&&!active&&!ingress_write_pending&&!transport_busy&&state==WAIT_AW&&!local_quarantine;
 assign authority_valid=reset_n&&installed&&!revoke;
 assign publication_valid=publication_pending&&reset_n&&!revoke&&!failed&&!ingress_record_abort;
 assign busy=active||transport_busy||ingress_write_pending||state!=WAIT_AW||mc_write_busy;
 assign datapath_cleanup=!active&&!transport_busy&&!ingress_write_pending&&state==WAIT_AW&&wcleanup&&pcr&&!mc_write_busy;
 assign cleanup_done=datapath_cleanup&&cfg_secrets_scrubbed;
 assign quarantined=wquarantine||local_quarantine;
 cxltee_native_board_control #(.HDM_BASE(HDM_BASE),.HDM_BYTES(HDM_BYTES)) control(
 .cfg_clk,.cfg_rst_n,.hdm_clk,.hdm_rst_n,.lifecycle_revoke(external_revoke),.cfg_write,.cfg_read,.cfg_address,.cfg_writedata,.cfg_byteenable,.cfg_ready,.cfg_readdata,
 .context_valid(cv),.context_ready(cr),.installed,.revoke(csr_revoke),.cfg_secrets_scrubbed,.generation(gen),.reservation_id(rid),.session_id(sid),
 .input_addr(ia),.cipher_addr(ca),.tag_addr(ta),.expected_header(header),.k1_key(k1),.k2_key(k2),.native_nonce(nonce),
 .endpoint_busy(busy),.endpoint_cleanup_done(datapath_cleanup),.endpoint_quarantined(quarantined),
 .result_valid,.result_success,.result_id,.result_error(error_status));
 cxltee_cxltc001_native_producer #(.PARENT_GEN_CAPTURE_SAME_EDGE(1'b1)) producer(.clk(hdm_clk),.rst_n(reset_n),.revoke(abort_record&&!producer_abort_seen),
 .context_valid(admit_context),.context_ready(pcr),.active_generation(generation_captured_q),.descriptor_generation(gen),.reservation_id(rid),
 .expected_header(header),.k1_key(k1),.k2_key(k2),.native_nonce(nonce),
 // in_valid carries no abort term: the producer's registered live/abort_now
 // suppression stops consumption one to two cycles later and its skid plus
 // raw[] scrub cover the word accepted in that window, which keeps the long
 // collector abort cone out of the producer accept path (approved <=2 cycle
 // accept lag).
 .in_valid(state==STREAM),.in_ready(pir),.in_data(line_local[lane*64+:64]),
 .out_valid(pov),.out_ready(por),.out_data(pod),.done(pdone),.error_status(pe),.k1_authenticated);
 cxltee_gpu_native_slot_writer #(.ADDR_WIDTH(52),.ID_WIDTH(8)) writer(
 .clk(hdm_clk),.rst_n(reset_n),.session_valid(installed),.revoke(revoke),.active_generation(generation_captured_q[31:0]),
 .desc_valid(admit_context),.desc_ready(wdr),.desc_cipher_addr(ca[51:0]),.desc_tag_addr(ta[51:0]),
 .desc_generation(gen[31:0]),.desc_reservation_id(rid),.desc_length(16'd4096),
 .s_valid(pov),.s_ready(wsr),.s_data(pod),.s_last(output_words==513),.record_abort(failed||ingress_record_abort),
 .m_awid(writer_awid),.m_awaddr(writer_awaddr),.m_awlen(awlen8),.m_awsize(writer_awsize),.m_awburst(writer_awburst),.m_awvalid(writer_awvalid),.m_awready(writer_awready),
 .m_wdata(writer_wdata),.m_wstrb(writer_wstrb),.m_wlast(writer_wlast),.m_wvalid(writer_wvalid),.m_wready(writer_wready),.m_bid(writer_bid),.m_bresp(writer_bresp),.m_bvalid(writer_bvalid),.m_bready(writer_bready),
 .completion(wcompletion),.completion_reservation_id(completion_id),.rejected(wreject),.quarantined(wquarantine),.cleanup_done(wcleanup));
 // The writer retains an obligation from its first AW presentation through
 // real B completion. The adapter also explicitly extends busy/cleanup so
 // neither independently accepted half can disappear on lifecycle closure.
 cxltee_native_mc_write_adapter u_native_mc_write_adapter(
 .clk(hdm_clk),.rst_n(reset_n),.busy(mc_write_busy),
 .s_awid(writer_awid),.s_awaddr(writer_awaddr),.s_awlen({2'b0,awlen8}),
 .s_awsize(writer_awsize),.s_awburst(writer_awburst),.s_awvalid(writer_awvalid),.s_awready(writer_awready),
 .s_wdata(writer_wdata),.s_wstrb(writer_wstrb),.s_wlast(writer_wlast),.s_wvalid(writer_wvalid),.s_wready(writer_wready),
 .s_bid(writer_bid),.s_bresp(writer_bresp),.s_bvalid(writer_bvalid),.s_bready(writer_bready),
 .m_awid,.m_awaddr,.m_awlen,.m_awsize,.m_awburst,.m_awvalid,.m_awready,
 .m_wdata,.m_wstrb,.m_wlast,.m_wvalid,.m_wready,.m_bid,.m_bresp,.m_bvalid,.m_bready);
 assign por=wsr;
 // A gate-owned AW predates closure and remains an AXI obligation. Accept
 // that explicit pending obligation into the error drain path, even after
 // local authority closes; it never reopens native record admission.
 assign s_awready=state==WAIT_AW&&((active&&!abort_record&&admission_enable)||ingress_write_pending);
 assign s_wready=state==WAIT_W;
 assign s_bvalid=state==RESPONSE;
 // B payload is registered on entry and remains stable until BREADY.
 // Private encrypted-input line_local: data is consumed only while STREAM.
 // Capture the accepted final beat locally; rejection/state/response/publication
 // ownership stays in the original controller. Non-STREAM cycles clear the bank.
 always_ff @(posedge hdm_clk or negedge reset_n) begin
  if(!reset_n)line_local<=0;
  else if(state==WAIT_W && s_wvalid && s_wready && drain_count==expected_beats)
   line_local<=s_wdata;
  else if(state!=STREAM)line_local<=0;
 end
 always_ff @(posedge hdm_clk or negedge reset_n)begin
 if(!reset_n)begin
 state<=WAIT_AW;producer_abort_seen<=0;active<=0;failed<=0;ever_published<=0;local_quarantine<=0;lane<=0;line_count<=0;
 drain_count<=0;expected_beats<=0;shape_bad<=0;s_bid<=0;s_bresp<=0;output_words<=0;
 publication_pending<=0;publication_reservation_id<=0;result_valid<=0;result_success<=0;result_id<=0;error_status<=0;
 end else begin
 publication_pending<=0;result_valid<=0;
 if(abort_record)producer_abort_seen<=1;
 if(revoke&&ever_published)local_quarantine<=1;
 if(admit_context)begin producer_abort_seen<=0;active<=1;failed<=0;error_status<=0;state<=WAIT_AW;line_count<=0;output_words<=0;end
 if(pov&&por)output_words<=output_words+1'b1;
 if(active&&(revoke||ingress_record_abort))begin failed<=1;error_status<=revoke?8'h08:8'h02;end
 if(active&&((pdone&&pe!=0)||wreject))begin failed<=1;error_status<=(pdone&&pe!=0)?pe:8'h10;end
 case(state)
 WAIT_AW:begin
  if(s_awvalid&&s_awready)begin
   s_bid<=s_awid;expected_beats<=s_awlen;drain_count<=0;
   shape_bad<=!active||abort_record||!admission_enable||s_awlen!=0||s_awsize!=6||s_awburst!=1||s_awaddr!=(ia[51:0]+52'(line_count)*52'd64);
   state<=WAIT_W;
  end else if(active&&abort_record&&!ingress_write_pending)state<=FINISH;
 end
 WAIT_W:if(s_wvalid&&s_wready)begin
  if(shape_bad||s_wstrb!=64'hffffffffffffffff||s_wlast!=(drain_count==expected_beats)||abort_record)begin
   failed<=1;if(!revoke)error_status<=8'h02;
  end
  if(drain_count==expected_beats)begin
   if(shape_bad||s_wstrb!=64'hffffffffffffffff||!s_wlast||abort_record)begin s_bresp<=2'b10;state<=RESPONSE;end
   else begin lane<=0;state<=STREAM;end
  end else drain_count<=drain_count+1'b1;
 end
 STREAM:begin
  if(abort_record)begin s_bresp<=2'b10;state<=RESPONSE;end
  else if(pir)begin
   if(lane==7)begin if(line_count==67)state<=FINAL_WAIT;else begin s_bresp<=0;state<=RESPONSE;end end
   else lane<=lane+1'b1;
  end
 end
 RESPONSE:if(s_bready)begin
  if(failed||line_count==67)state<=FINISH;
  else begin line_count<=line_count+1'b1;state<=WAIT_AW;end
 end
 FINAL_WAIT:begin
  if(wcompletion&&!abort_record)begin
   publication_pending<=1;publication_reservation_id<=completion_id;ever_published<=1;s_bresp<=0;state<=RESPONSE;
  end else if(abort_record)begin if(wcleanup)begin s_bresp<=2'b10;state<=RESPONSE;end end
 end
 FINISH:if(ingress_write_pending)begin
  // An upstream AW can arrive while crypto storage is still scrubbing.
  // Retain the failed context and service that accepted obligation too.
  failed<=1;if(error_status==0)error_status<=8'h02;
  if(ever_published)local_quarantine<=1;
  state<=WAIT_AW;
 end else if(wcleanup&&pcr)begin
  active<=0;if(active)begin result_valid<=1;result_success<=!failed;result_id<=rid;end
  state<=WAIT_AW;
 end
 default:state<=FINISH;
 endcase
 end
 end
endmodule
