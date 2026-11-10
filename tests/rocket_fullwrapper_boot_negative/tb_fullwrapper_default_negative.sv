`timescale 1ns/1ps
// SIM-ONLY actual DigitalTop/full rv64_cxl_top; no force, preload or direct CSR stimulus.
module tb_fullwrapper_default_negative;
 logic clk=0; always #5 clk=~clk;
 logic rst_n=0;
 integer cycle=0, retired=0, boot_fetches=0, stage1_fetches=0;
 integer enter_writes=0, fail_writes=0, reject_age=0;
 logic root_return_seen=0, provisioning_seen=0, fail_pc_seen=0, wfi_seen=0;
 logic [2:0] last_state=0;
 logic [39:0] root_return_pc, provisioning_pc, fail_pc, wfi_pc, runtime_pc;
 initial begin
  if (!$value$plusargs("root_return_pc=%h",root_return_pc) ||
      !$value$plusargs("provisioning_pc=%h",provisioning_pc) ||
      !$value$plusargs("fail_pc=%h",fail_pc) ||
      !$value$plusargs("wfi_pc=%h",wfi_pc) ||
      !$value$plusargs("runtime_pc=%h",runtime_pc))
   $fatal(1,"ELF_BOUND_MARKERS_REQUIRED");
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
  .sdm_avmm_readdata('0),
  .sdm_avmm_readdatavalid('0),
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
   if(dut.sdm_avmm_write || dut.sdm_avmm_read) $fatal(1,"SDM_FORBIDDEN root loader rejects before peer access");
   if(dut.rocket_ar_valid && dut.rocket_ar_ready) begin
    if(dut.ar_is_boot) boot_fetches<=boot_fetches+1;
    if(dut.ar_is_stage1) stage1_fetches<=stage1_fetches+1;
    $display("MEMORY_AR cycle=%0d address=%h prot=%h",cycle,dut.rocket_ar_addr,dut.rocket_ar_prot);
   end
   if(`CORE._csr_io_trace_0_valid && !`CORE._csr_io_trace_0_exception) begin
    retired<=retired+1;
    case(`CORE._csr_io_trace_0_iaddr)
     root_return_pc: begin root_return_seen<=1; $display("DEFAULT_ROOT_RETURN_MINUS_ONE cycle=%0d",cycle); end
     provisioning_pc: begin provisioning_seen<=1; $display("ROOT_PROVISIONING_FAILURE_6 cycle=%0d",cycle); end
     fail_pc: begin fail_pc_seen<=1; $display("STAGE1_FAIL_STOP_EXECUTED cycle=%0d",cycle); end
     wfi_pc: wfi_seen<=1;
     runtime_pc: $fatal(1,"RUNTIME_PROFILE_UNREACHABLE root must reject first");
    endcase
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
     if(!root_return_seen || !provisioning_seen || !fail_pc_seen || !wfi_seen) $fatal(1,"DEFAULT_ROOT_FAILURE_PATH_REQUIRED");
     if(enter_writes!=1 || fail_writes!=1 || dut.secure_boot_error!=1) $fatal(1,"EXACT_FAILURE_COMMIT_REQUIRED");
     $display("FULLWRAPPER_DEFAULT_REJECTION_PASS cycles=%0d retired=%0d boot_fetches=%0d stage1_fetches=%0d state=%0d error=%0d zeroize=%b native_cfg=0 cxl_publication=0 sdm=0",cycle,retired,boot_fetches,stage1_fetches,dut.secure_boot_state,dut.secure_boot_error,dut.security_zeroize);
     $finish;
    end
   end
  end
  // Failing requirement deadline; never a success condition.
  if(cycle==800000) begin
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
