`timescale 1ns/1ps
// SIM-ONLY actual DigitalTop/full rv64_cxl_top; no force, preload or direct CSR stimulus.
module tb_fullwrapper_sdm_verify;
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0;
 integer cycle=0, retired=0, boot_fetches=0, stage1_fetches=0;
 integer enter_writes=0, fail_writes=0, reject_age=0;
 logic root_return_seen=0, provisioning_seen=0, fail_pc_seen=0, wfi_seen=0;
 logic [2:0] last_state=0;
 logic [3:0] sdm_address;
 logic sdm_read, sdm_write, sdm_valid=0;
 logic [31:0] sdm_writedata, sdm_readdata=0;
 logic packet_open=0, response_pending=0;
 logic [31:0] command_header=0, response_header=0;
 integer sdm_commands=0;
 logic saw_root_entry=0;
 logic [63:0] boot_diagnostic;
 // External model rejects every correctly framed command with SDM error 0x85.
 // It never supplies certificates, measurements, nonces, or an admission grant.
 always @(posedge clk) begin
  sdm_valid <= sdm_read;
  if (sdm_read) begin
   case(sdm_address)
    4'h2: sdm_readdata <= 32'd16;
    4'h6: sdm_readdata <= response_pending ? 32'd7 : 32'd0;
    4'h5: begin sdm_readdata <= response_header; response_pending <= 0; end
    default: sdm_readdata <= 0;
   endcase
  end
  if(sdm_write) begin
   if(response_pending) $fatal(1,"SDM response not consumed");
   if(!packet_open) command_header <= sdm_writedata;
   if(sdm_address==1) begin
    response_header <= ((packet_open ? command_header : sdm_writedata) & 32'h0f000000) | 32'h85;
    response_pending <= 1; packet_open <= 0; sdm_commands <= sdm_commands+1;
   end else if(sdm_address==0) packet_open <= 1;
   else $fatal(1,"unexpected SDM write address");
  end
 end
 rv64_cxl_top #(.NATIVE_MMIO_ENABLE(1'b1)) dut(
  .sys_clk(clk),
  .sys_rst_n(rst_n),
  .cxl_clk(clk),
  .cxl_rst_n(rst_n),
  .m_axi_awready(1'b1),
  .m_axi_wready(1'b1),
  .m_axi_bvalid('0),
  .m_axi_bid('0),
  .m_axi_bresp('0),
  .m_axi_arready(1'b1),
  .m_axi_rvalid('0),
  .m_axi_rid('0),
  .m_axi_rdata('0),
  .m_axi_rresp('0),
  .m_axi_rlast('0),
  .native_cfg_ready('0),
  .native_cfg_readdata('0),
  .secure_session_transport_ready(1'b1),
  .secure_session_crypto_ready(1'b1),
  .jtag_tck('0),
  .jtag_tms(1'b1),
  .jtag_tdi('0),
  .uart_rx(1'b1),
  .sdm_avmm_address(sdm_address), .sdm_avmm_write(sdm_write),
  .sdm_avmm_read(sdm_read), .sdm_avmm_writedata(sdm_writedata),
  .sdm_avmm_readdata(sdm_readdata), .sdm_avmm_readdatavalid(sdm_valid),
  .boot_diagnostic_status(boot_diagnostic),
  .sdm_avmm_waitrequest('0),
  .attest_host_address('0),
  .attest_host_write('0),
  .attest_host_read('0),
  .attest_host_writedata('0),
  .attest_host_byteenable('0),
  .kim_msg_ready('0),
  .kim_msg_data('0),
  .security_scrub_request('0),
  .security_scrub_epoch('0),
  .teardown_epoch('0),
  .fw_quiesce_request('0),
  .rocket_stop_new_axi('0),
  .rocket_local_reset_request('0),
  .private_scrub_request('0),
  .restart_release_request('0),
  .pre_reset_fault('0),
  .post_reset_fault('0),
  .runtime_reload_enable('0)
 );
 `define CORE dut.u_digital_top.tile_prci_domain.element_reset_domain_rockettile.core
 always @(posedge clk) begin
  cycle <= cycle+1;
  if(rst_n) begin
   if(dut.bulk_data_enable || dut.control_plane_enable || dut.runtime_exec_admitted || dut.native_mmio_admitted || dut.trusted_policy_run || dut.trusted_root_evidence_live || dut.trusted_attestation_authorized || dut.keys_valid_out || dut.tee_key_ready)
    $fatal(1,"UNEXPECTED_ADMISSION default profile must stay closed");
   if(!dut.security_zeroize) $fatal(1,"ZEROIZE_REQUIRED");
   if(dut.native_cfg_write || dut.native_cfg_read) $fatal(1,"NATIVE_CFG_FORBIDDEN");
   if(dut.m_axi_awvalid || dut.m_axi_wvalid || dut.m_axi_arvalid) $fatal(1,"OUTPUT_PUBLICATION_FORBIDDEN CXL transaction");
   if(dut.debug_status_reg==32'h53010000) saw_root_entry<=1;
   if(dut.rocket_ar_valid && dut.rocket_ar_ready) begin
    if(dut.ar_is_boot) boot_fetches<=boot_fetches+1;
    if(dut.ar_is_stage1) stage1_fetches<=stage1_fetches+1;
    $display("MEMORY_AR cycle=%0d address=%h prot=%h",cycle,dut.rocket_ar_addr,dut.rocket_ar_prot);
   end
   if(`CORE._csr_io_trace_0_valid && !`CORE._csr_io_trace_0_exception) begin
    retired<=retired+1;

   end
   if(dut.secure_boot_wr_en) begin
    $display("BOOT_CSR_WRITE cycle=%0d address=%h value=%h state=%0d error=%0d",cycle,dut.mmio_reg_addr,dut.mmio_write_data32,dut.secure_boot_state,dut.secure_boot_error);
    if(dut.mmio_reg_addr!=12'h084) $fatal(1,"UNEXPECTED_BOOT_WRITE");
    if(dut.mmio_write_data32==1) enter_writes<=enter_writes+1;
    else if(dut.mmio_write_data32==127) fail_writes<=fail_writes+1;
    else $fatal(1,"UNEXPECTED_BOOT_COMMAND");
   end
   if(dut.secure_boot_state!=last_state) begin
    $display("BOOT_STATE cycle=%0d state=%0d error=%0d zeroize=%b bulk=%b control=%b runtime=%b",cycle,dut.secure_boot_state,dut.secure_boot_error,dut.security_zeroize,dut.bulk_data_enable,dut.control_plane_enable,dut.runtime_exec_admitted);
    last_state<=dut.secure_boot_state;
   end
   if(dut.secure_boot_state==5) begin
    reject_age<=reject_age+1;
    if(reject_age==128) begin
     if(retired==0 || boot_fetches==0 || stage1_fetches==0) $fatal(1,"CPU_EXECUTION_REQUIRED");
     if(!saw_root_entry || sdm_commands==0) $fatal(1,"ACTUAL_SDM_VERIFICATION_REQUIRED");
     if(dut.debug_status_reg!=32'hd2042994) $fatal(1,"EXPECTED_SDM_TRANSPORT_ERROR_85 got=%h",dut.debug_status_reg);
     if(boot_diagnostic!={32'hd2042994,16'h5331,8'h01,8'h85}) $fatal(1,"PUBLIC_BOOT_DIAGNOSTIC_MISMATCH got=%h",boot_diagnostic);
     if(enter_writes!=1 || fail_writes!=1 || dut.secure_boot_error!=1) $fatal(1,"EXACT_FAILURE_COMMIT_REQUIRED");
     $display("FULLWRAPPER_SDM_REJECTION_PASS cycles=%0d retired=%0d boot_fetches=%0d stage1_fetches=%0d state=%0d error=%0d zeroize=%b native_cfg=0 cxl_publication=0 sdm=ERROR_85",cycle,retired,boot_fetches,stage1_fetches,dut.secure_boot_state,dut.secure_boot_error,dut.security_zeroize);
     $finish;
    end
   end
  end
  // Failing requirement deadline; never a success condition.
  if($test$plusargs("suppress_cpu_boot") && cycle==20000)
   $fatal(1,"CPU_EXECUTION_REQUIRED reset-held negative control");
  if(cycle==1500000) begin
   if(retired==0) $fatal(1,"CPU_EXECUTION_REQUIRED no retirement at requirement deadline");
   $fatal(1,"DEFAULT_ROOT_REJECTION_REQUIRED state=%0d error=%0d retired=%0d",dut.secure_boot_state,dut.secure_boot_error,retired);
  end
 end
 initial begin
  // Negative-control mutation changes only SIM-owned external reset release.
  repeat(32) @(negedge clk);
  if(!$test$plusargs("suppress_cpu_boot")) rst_n=1;
 end
endmodule
