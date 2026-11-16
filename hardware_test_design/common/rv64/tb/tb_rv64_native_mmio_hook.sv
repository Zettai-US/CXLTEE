module tb_rv64_native_mmio_hook;
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0,admission_enable=1,accept_enable=1;
 logic awvalid=0,awready,wvalid=0,wready,bvalid,bready=0,arvalid=0,arready,rvalid,rready=0;
 logic [34:0] awaddr=0,araddr=0;logic [3:0] awid=0,arid=0,bid,rid;
 logic [7:0] awlen=0,arlen=0;logic [2:0] awsize=2,arsize=2;logic [1:0] awburst=1,arburst=1;
 logic [63:0] wdata=0,rdata;logic [7:0] wstrb=0;logic wlast=1,rlast;logic [1:0] bresp,rresp;
 logic cfg_write,cfg_read,cfg_ready,claim_aw,claim_ar,busy;logic [11:0] cfg_address;logic [31:0] cfg_writedata,cfg_readdata;logic [3:0] cfg_byteenable;
 integer writes=0,reads=0,revokes=0,commits=0,refreshes=0;
 logic slot_ready=0,context_live=0,transport_ready=0,lease_ready=0;
 logic [31:0] command_word=0;
 logic command_keys=0,command_commit,command_revoke,command_refresh;
 cxltee_session_command_decode command_dut(.command_word,.keys_ready(command_keys),
  .commit_ready(transport_ready),.lease_ready,
  .commit(command_commit),.revoke(command_revoke),.refresh(command_refresh));
 rv64_cxl_top #(.NATIVE_MMIO_ENABLE(1)) dut(
  .sys_clk(clk),.sys_rst_n(rst_n),.cxl_clk(clk),.cxl_rst_n(rst_n),
  .secure_session_transport_ready(transport_ready),
  .secure_session_lease_transport_ready(lease_ready),
  .secure_session_crypto_ready(slot_ready),.secure_session_context_live(context_live),
  .native_cfg_write(cfg_write),.native_cfg_read(cfg_read),.native_cfg_address(cfg_address),
  .native_cfg_writedata(cfg_writedata),.native_cfg_byteenable(cfg_byteenable),
  .native_cfg_ready(cfg_ready),.native_cfg_readdata(cfg_readdata));
 cxltee_native_board_control control(
  .cfg_clk(clk),.cfg_rst_n(rst_n),.hdm_clk(clk),.hdm_rst_n(rst_n),.lifecycle_revoke(1'b0),
  .cfg_write,.cfg_read,.cfg_address,.cfg_writedata,.cfg_byteenable,.cfg_ready,.cfg_readdata,
  .context_ready(1'b0),.endpoint_busy(1'b0),.endpoint_cleanup_done(1'b1),.endpoint_quarantined(1'b0),
  .result_valid(1'b0),.result_success(1'b0),.result_id(64'b0),.result_error(8'b0));
 assign awready=dut.rocket_mmio_aw_ready;assign wready=dut.rocket_mmio_w_ready;
 assign bvalid=dut.rocket_mmio_b_valid;assign bid=dut.rocket_mmio_b_id;assign bresp=dut.rocket_mmio_b_resp;
 assign arready=dut.rocket_mmio_ar_ready;assign rvalid=dut.rocket_mmio_r_valid;
 assign rid=dut.rocket_mmio_r_id;assign rresp=dut.rocket_mmio_r_resp;assign rlast=dut.rocket_mmio_r_last;assign rdata=dut.rocket_mmio_r_data;
 logic runtime_ok=1,evidence_ok=1,root_ok=1,gpu_ok=1,closing=0,restarting=0;
 always @(posedge clk)begin
  if(cfg_write)writes<=writes+1;if(cfg_read)reads<=reads+1;
  if(dut.secure_session_revoke)revokes<=revokes+1;
  if(dut.secure_session_commit)commits<=commits+1;
  if(dut.secure_session_lease_refresh)refreshes<=refreshes+1;
  if((dut.trust_wr_en||dut.trust_rd_en)&&dut.mmio_reg_addr>=12'h800&&dut.mmio_reg_addr<12'ha00)$fatal(1,"native forwarded to trust controller");
 end
 always_comb begin
  force dut.rocket_mmio_aw_valid=awvalid;force dut.rocket_mmio_aw_addr=awaddr;force dut.rocket_mmio_aw_id=awid;
  force dut.rocket_mmio_aw_len=awlen;force dut.rocket_mmio_aw_size=awsize;force dut.rocket_mmio_aw_burst=awburst;
  force dut.rocket_mmio_w_valid=wvalid;force dut.rocket_mmio_w_data=wdata;force dut.rocket_mmio_w_strb=wstrb;force dut.rocket_mmio_w_last=wlast;
  force dut.rocket_mmio_b_ready=bready;force dut.rocket_mmio_ar_valid=arvalid;force dut.rocket_mmio_ar_addr=araddr;
  force dut.rocket_mmio_ar_id=arid;force dut.rocket_mmio_ar_len=arlen;force dut.rocket_mmio_ar_size=arsize;force dut.rocket_mmio_ar_burst=arburst;force dut.rocket_mmio_r_ready=rready;
  force dut.runtime_exec_admitted=runtime_ok;
  // Coherent modeled Stage1 evidence epoch; retain real evidence assertions.
  // These are public test proof states, not measured firmware boot evidence.
  force dut.u_cxltee_trust_control.u_evidence.measurement_locked=runtime_ok;
  force dut.u_cxltee_trust_control.u_evidence.debug_locked=runtime_ok;
  force dut.u_cxltee_trust_control.u_evidence.runtime_measurement_valid=evidence_ok;
  force dut.trusted_root_evidence_live=root_ok;force dut.trusted_attestation_authorized=gpu_ok;
  force dut.security_scrub_close=closing;force dut.restart_restricted_active=restarting;
  force dut.rocket_accept_enable=accept_enable;
 end
 task automatic tick; @(posedge clk); #1; endtask
 task automatic write_address(input logic[34:0] a,input logic[7:0] len=0,input logic[2:0] size=2,input logic[1:0] burst=1);
  @(negedge clk);awaddr=a;awlen=len;awsize=size;awburst=burst;awid=4'ha;awvalid=1;
  #1;if(!awready)$fatal(1,"native address not accepted a=%h claim=%b nready=%b busy=%b idle=%b state=%d accept=%b selects=%b%b%b/%b%b%b",a,dut.native_claim_aw,dut.native_awready,dut.native_mmio_busy,dut.local_mmio_idle,dut.mmio_state,dut.rocket_accept_enable,dut.stage1_write_selected,dut.runtime_write_selected,dut.workspace_write_selected,dut.stage1_read_selected,dut.runtime_read_selected,dut.workspace_read_selected);tick();awvalid=0;
 endtask
 task automatic beat(input logic[63:0] d,input logic[7:0] s,input logic last=1);
  @(negedge clk);wdata=d;wstrb=s;wlast=last;wvalid=1;#1;
  if(!wready)$fatal(1,"write drain not ready");tick();wvalid=0;
 endtask
 task automatic response(input logic[1:0] expected);
  repeat(5)begin if(bvalid)break;tick();end
  if(!bvalid||bresp!=expected||bid!=10)$fatal(1,"write response/id mismatch got %b exp %b id %h admitted=%b runtime=%b evidence=%b root=%b gpu=%b close=%b restart=%b scrub=%b",bresp,expected,bid,dut.native_mmio_admitted,dut.runtime_exec_admitted,dut.runtime_evidence_current,dut.trusted_root_evidence_live,dut.trusted_attestation_authorized,dut.security_scrub_close,dut.restart_restricted_active,dut.private_scrub_request);
  repeat(3)begin tick();if(!bvalid||bresp!=expected||bid!=10)$fatal(1,"unstable B response");end
  bready=1;tick();bready=0;
 endtask
 task automatic rd(input logic[34:0] a,input logic[31:0] expected,input logic[1:0] status=0,input logic[7:0] len=0,input logic[2:0] size=2,input logic[1:0] burst=1);
  @(negedge clk);araddr=a;arlen=len;arsize=size;arburst=burst;arid=7;arvalid=1;
  #1;if(!arready)$fatal(1,"read address not accepted");tick();arvalid=0;
  for(integer j=0;j<=int'(len);j++)begin
   repeat(5)begin if(rvalid)break;tick();end
   if(!rvalid||rid!=7||rresp!=status||rlast!=(j==int'(len))||rdata!=(status!=0?64'b0:(a[2]?{expected,32'b0}:{32'b0,expected})))$fatal(1,"read lane/response mismatch");
   repeat(3)begin tick();if(!rvalid||rid!=7||rresp!=status||rlast!=(j==int'(len))||rdata!=(status!=0?64'b0:(a[2]?{expected,32'b0}:{32'b0,expected})))$fatal(1,"unstable R response");end
   rready=1;tick();rready=0;
  end
 endtask
 initial begin
  repeat(4)tick();rst_n=1;repeat(8)tick();
  $display("modeled evidence locked=%b%b valid=%b err=%b req=%b epoch=%b/%b/%b ack=%b cur=%b",dut.u_cxltee_trust_control.u_evidence.measurement_locked,dut.u_cxltee_trust_control.u_evidence.debug_locked,dut.u_cxltee_trust_control.u_evidence.runtime_measurement_valid,dut.u_cxltee_trust_control.u_evidence.evidence_error,dut.u_cxltee_trust_control.u_evidence.scrub_request,dut.u_cxltee_trust_control.u_evidence.measurement_epoch,dut.u_cxltee_trust_control.u_evidence.debug_epoch,dut.u_cxltee_trust_control.u_evidence.scrub_epoch,dut.u_cxltee_trust_control.u_evidence.scrub_ack_epoch,dut.u_cxltee_trust_control.u_evidence.runtime_evidence_current);
  write_address(35'h47fff0808);beat(64'h01234567,15);response(0);
  write_address(35'h47fff080c);beat(64'h89abcdef00000000,240);response(0);
  if(control.stage[2]!=32'h01234567||control.stage[3]!=32'h89abcdef)$fatal(1,"actual wrapper/controller staging missing");
  rd(35'h47fff0808,0);rd(35'h47fff080c,0);
  write_address(35'h47fff1808);beat(1,15);response(2);
  write_address(35'h47fff0808,2);beat(1,15,0);beat(2,15,0);beat(3,15);response(2);
  rd(35'h47fff1808,0,2);
  for(integer gate=0;gate<6;gate++)begin
   case(gate)0:runtime_ok=0;1:evidence_ok=0;2:root_ok=0;3:gpu_ok=0;4:closing=1;5:restarting=1;endcase
   write_address(35'h47fff0808);beat(5,15);response(2);
   runtime_ok=1;evidence_ok=1;root_ok=1;gpu_ok=1;closing=0;restarting=0;
  end
  if(writes!=2)$fatal(1,"actual admission expression allowed forbidden write");
  // Legacy TEE path still reaches its original CSR, with lane selection.
  write_address(35'h47fff0030);beat(64'hdeadbeef,15);response(0);rd(35'h47fff0030,32'hdeadbeef);
  // A high-nibble alias of the legacy CSR must error and leave it unchanged.
  write_address(35'h47fff1030);beat(64'hfeedbeef,15);response(2);rd(35'h47fff0030,32'hdeadbeef);
  // Status distinguishes raw native slot readiness from destination receipt.
  rd(35'h47fff0070,32'h20);
  slot_ready=1;rd(35'h47fff0070,32'h24);
  context_live=1;rd(35'h47fff0070,32'h64);
  slot_ready=0;context_live=0;
  // A busy transport must never prevent a security revoke command.
  write_address(35'h47fff006c);beat(64'h0000000200000000,240);response(0);
  if(revokes!=1)$fatal(1,"busy transport suppressed security revoke");
  // The wrapper exposes control readiness separately, even without keys.
  lease_ready=1;rd(35'h47fff0070,32'ha0);
  // Test the same decoder instantiated by the actual wrapper, without
  // fabricating key-vault validity or suppressing any trust assertion.
  command_keys=1;command_word=4;#1;
  if({command_refresh,command_revoke,command_commit}!=3'b100)
   $fatal(1,"busy data writer suppressed available lease control");
  command_word=1;#1;
  if({command_refresh,command_revoke,command_commit}!=0)
   $fatal(1,"lease readiness incorrectly authorized context commit");
  lease_ready=0;command_word=4;#1;
  if(command_refresh)$fatal(1,"busy control CDC accepted lease refresh");
  transport_ready=1;command_word=1;#1;
  if({command_refresh,command_revoke,command_commit}!=3'b001)
   $fatal(1,"idle data/control transport rejected commit");
  lease_ready=1;command_word=7;#1;
  if({command_refresh,command_revoke,command_commit}!=3'b010)
   $fatal(1,"revoke lost priority over lease/commit");
  command_keys=0;command_word=4;#1;
  if(command_refresh)$fatal(1,"unkeyed session accepted lease refresh");
  write_address(35'h47fff006c);beat(64'h0000000400000000,240);response(0);
  if(refreshes||commits)$fatal(1,"actual unkeyed wrapper emitted lease or commit");
  transport_ready=0;lease_ready=0;command_word=0;
  closing=1;write_address(35'h47fff0800);beat(2,15);response(0);
  rd(35'h47fff0808,0);closing=0;
  $display("RV64_NATIVE_MMIO_HOOK_PASS actual wrapper decoder controller admission legacy alias secret_readback");$finish;
 end
 initial begin #30000;$fatal(1,"test watchdog");end
endmodule
