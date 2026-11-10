`timescale 1ns/1ps
// UNIT_ONLY: synthetic trusted-firmware AXI outputs, idle CPU pin stub. Root
// commit and GPU auth are explicit UNIT models; no CPU, crypto or PMP proof.
// Every trust/boot/root/lock/native status is derived by actual wrapper RTL.
module tb_fullwrapper_runtime_lock;
 logic clk=0;always #5 clk=~clk;
 logic drive=0;string phase="IDLE";integer phase_start=0;
 logic rst_n=0,scrub_close=0,epoch=0,private_scrub=0,reload=0,stop_new=0;
 logic kim_ready=0,crypto_error=0;logic[18:0][63:0]kim_data=0;
 logic[31:0]avdata=0;logic avvalid=0,avwait=0;wire avread;wire[3:0]avaddr;
 logic aw=0,w=0,bready=0,ar=0,rready=0;
 logic[34:0]a=0,ra=0;logic[63:0]data=0;logic[7:0]strb=0;
 logic paw=0,pw=0,pb=0,par=0,pr=0;logic[34:0]pa=0,pra=0;
 logic[511:0]pdata=0;logic[511:0]captured=0;
 integer cycles=0,mmio_writes=0,private_writes=0,private_denies=0;
 integer raw_edges=0,lock_edges=0;logic prev_raw=0,prev_lock=0;
 localparam logic[511:0] IMAGE={8{64'h0123456789abcdef}};
 rv64_cxl_top #(.NATIVE_MMIO_ENABLE(1'b1)) dut(
  .sys_clk(clk),.sys_rst_n(rst_n),.cxl_clk(clk),.cxl_rst_n(rst_n),
  .m_axi_awready(1'b1),.m_axi_wready(1'b1),.m_axi_bvalid('0),.m_axi_bid('0),.m_axi_bresp('0),
  .m_axi_arready(1'b1),.m_axi_rvalid('0),.m_axi_rid('0),.m_axi_rdata('0),.m_axi_rresp('0),.m_axi_rlast('0),
  .native_cfg_ready(1'b1),.native_cfg_readdata('0),.secure_session_transport_ready(1'b1),.secure_session_crypto_ready(1'b1),
  .jtag_tck('0),.jtag_tms(1'b1),.jtag_tdi('0),.uart_rx(1'b1),
  .sdm_avmm_read(avread),.sdm_avmm_address(avaddr),.sdm_avmm_readdata(avdata),.sdm_avmm_readdatavalid(avvalid),.sdm_avmm_waitrequest(avwait),
  .attest_host_address('0),.attest_host_write('0),.attest_host_read('0),.attest_host_writedata('0),.attest_host_byteenable('0),
  .kim_msg_ready(kim_ready),.kim_msg_data(kim_data),.crypto_error(crypto_error),
  .security_scrub_request(scrub_close),.security_scrub_epoch(epoch),.teardown_epoch(epoch),.fw_quiesce_request('0),
  .rocket_stop_new_axi(stop_new),.rocket_local_reset_request('0),.private_scrub_request(private_scrub),.restart_release_request('0),
  .pre_reset_fault('0),.post_reset_fault('0),.runtime_reload_enable(reload));
 always_comb begin
 force dut.rocket_mmio_aw_valid=aw;force dut.rocket_mmio_aw_addr=a;force dut.rocket_mmio_aw_id=(drive?4'h3:0);
 force dut.rocket_mmio_aw_len=(drive?8'd0:0);force dut.rocket_mmio_aw_size=(drive?3'd2:0);force dut.rocket_mmio_aw_burst=(drive?2'd1:0);
 force dut.rocket_mmio_w_valid=w;force dut.rocket_mmio_w_data=data;force dut.rocket_mmio_w_strb=strb;force dut.rocket_mmio_w_last=(drive?1'b1:0);force dut.rocket_mmio_b_ready=bready;
 force dut.rocket_mmio_ar_size=(drive?3'd2:0);force dut.rocket_mmio_ar_len=(drive?8'd0:0);force dut.rocket_mmio_ar_burst=(drive?2'd1:0);
 force dut.rocket_mmio_ar_valid=ar;force dut.rocket_mmio_ar_addr=ra;force dut.rocket_mmio_ar_id=(drive?4'h4:0);force dut.rocket_mmio_r_ready=rready;
 force dut.rocket_aw_valid=paw;force dut.rocket_aw_addr=pa;force dut.rocket_aw_id=(drive?12'h123:0);force dut.rocket_aw_len=(drive?8'd0:0);force dut.rocket_aw_size=(drive?3'd6:0);force dut.rocket_aw_burst=(drive?2'd1:0);
 force dut.rocket_w_valid=pw;force dut.rocket_w_data=pdata;force dut.rocket_w_strb=(drive?64'hffffffffffffffff:0);force dut.rocket_w_last=(drive?1'b1:0);force dut.rocket_b_ready=pb;
 force dut.rocket_ar_valid=par;force dut.rocket_ar_addr=pra;force dut.rocket_ar_id=(drive?12'h456:0);force dut.rocket_ar_len=(drive?8'd0:0);force dut.rocket_ar_size=(drive?3'd6:0);force dut.rocket_ar_burst=(drive?2'd1:0);force dut.rocket_ar_prot=(drive?3'b001:0);force dut.rocket_r_ready=pr;
 end
 always @(posedge clk)begin
 cycles<=cycles+1;
 if(rst_n&&phase!="IDLE"&&cycles-phase_start>512)$fatal(1,"UNIT_AXI_PHASE_WATCHDOG phase=%s cycle=%0d mmio_addr=%h private_addr=%h state=%0d raw=%b lock=%b AW=%b/%b W=%b/%b B=%b/%b AR=%b/%b R=%b/%b WLAST=%b size=%0d",phase,cycles,a,pa,dut.secure_boot_state,dut.secure_runtime_exec_enable,dut.runtime_write_lock_active,dut.rocket_aw_valid,dut.rocket_aw_ready,dut.rocket_w_valid,dut.rocket_w_ready,dut.rocket_b_valid,dut.rocket_b_ready,dut.rocket_ar_valid,dut.rocket_ar_ready,dut.rocket_r_valid,dut.rocket_r_ready,dut.rocket_w_last,dut.rocket_aw_size);
 if(rst_n)begin
 if(dut.secure_boot_wr_en&&dut.mmio_reg_addr[11:8]!=0)$fatal(1,"BOOT_CSR_HIGH_ALIAS_FORBIDDEN offset=%h state=%0d root=%b",dut.mmio_reg_addr,dut.secure_boot_state,dut.trusted_root_evidence_live);
 if(dut.m_axi_awvalid||dut.m_axi_wvalid||dut.m_axi_arvalid)$fatal(1,"EXTERNAL_REQUEST_FORBIDDEN");
 if(!dut.runtime_exec_admitted&&(dut.native_mmio_admitted||dut.native_cfg_write||dut.native_cfg_read))$fatal(1,"NATIVE_REQUIRES_COMBINED_LOCK_ADMISSION");
 if(dut.native_cfg_write||dut.native_cfg_read)$fatal(1,"UNIT_NEVER_ISSUES_NATIVE_COMMANDS");
 if(dut.secure_runtime_exec_enable&&!prev_raw)begin raw_edges<=raw_edges+1;$display("NATURAL_RAW_GRANT cycle=%0d raw=%b lock=%b combined=%b native=%b",cycles,dut.secure_runtime_exec_enable,dut.runtime_write_lock_active,dut.runtime_exec_admitted,dut.native_mmio_admitted);end
 if(dut.runtime_write_lock_active&&!prev_lock)begin lock_edges<=lock_edges+1;$display("RUNTIME_LOCK_EDGE cycle=%0d raw=%b lock=%b combined=%b",cycles,dut.secure_runtime_exec_enable,dut.runtime_write_lock_active,dut.runtime_exec_admitted);end
 prev_raw<=dut.secure_runtime_exec_enable;prev_lock<=dut.runtime_write_lock_active;
 end
 end
 task automatic mmio(input logic[11:0]offset,input logic[31:0]value);
 $display("UNIT_MMIO_START cycle=%0d offset=%h value=%h",cycles,offset,value);
 phase="MMIO_AW";phase_start=cycles;
 @(negedge clk);a=35'h47fff0000+35'(offset);aw=1;
 do @(posedge clk);while(!dut.rocket_mmio_aw_ready);
 phase="MMIO_W";phase_start=cycles;
 @(negedge clk);aw=0;w=1;strb=offset[2]?8'hf0:8'h0f;data=offset[2]?{value,32'b0}:{32'b0,value};
 do @(posedge clk);while(!dut.rocket_mmio_w_ready);
 phase="MMIO_B";phase_start=cycles;
 @(negedge clk);w=0;bready=1;
 do @(posedge clk);while(!dut.rocket_mmio_b_valid);
 if(dut.rocket_mmio_b_resp!=0)$fatal(1,"MMIO_WRITE_RESPONSE_REQUIRED offset=%h",offset);
 @(negedge clk);bready=0;mmio_writes++;phase="IDLE";
 repeat(3)@(negedge clk);
 $display("UNIT_MMIO_DONE offset=%h state=%0d root=%b evidence=%b iopmp=%b cfgerr=%b keyerr=%b fatal=%b",offset,dut.secure_boot_state,dut.trusted_root_evidence_live,dut.runtime_evidence_current,dut.u_cxltee_trust_control.iopmp_locked,dut.u_cxltee_trust_control.u_boundary.iopmp_config_error,dut.u_cxltee_trust_control.u_boundary.key_rotation_error,dut.u_cxltee_trust_control.u_boundary.fatal_security_error);
 if(dut.secure_boot_state==5)$fatal(1,"UNIT_EARLY_POLICY_FAILURE offset=%h err=%0d cfgerr=%b keyerr=%b cfgindex=%d entry_enable=%b read=%b write=%b base0=%h limit0=%h mask0=%h",offset,dut.secure_boot_error,dut.u_cxltee_trust_control.u_boundary.iopmp_config_error,dut.u_cxltee_trust_control.u_boundary.key_rotation_error,dut.u_cxltee_trust_control.iopmp_cfg_index,dut.u_cxltee_trust_control.u_boundary.u_iopmp.entry_enable,dut.u_cxltee_trust_control.u_boundary.u_iopmp.entry_allow_read,dut.u_cxltee_trust_control.u_boundary.u_iopmp.entry_allow_write,dut.u_cxltee_trust_control.u_boundary.u_iopmp.entry_base[0],dut.u_cxltee_trust_control.u_boundary.u_iopmp.entry_limit[0],dut.u_cxltee_trust_control.u_boundary.u_iopmp.entry_source_mask[0]);
 endtask
 task automatic mmio_read32(input logic[11:0]offset,input logic[31:0]expected);
 phase="MMIO_AR";phase_start=cycles;
 @(negedge clk);ra=35'h47fff0000+35'(offset);ar=1;
 do @(posedge clk);while(!dut.rocket_mmio_ar_ready);
 phase="MMIO_R";phase_start=cycles;
 @(negedge clk);ar=0;rready=1;
 do @(posedge clk);while(!dut.rocket_mmio_r_valid);
 if(dut.rocket_mmio_r_resp!=0||!dut.rocket_mmio_r_last||(offset[2]?dut.rocket_mmio_r_data[63:32]:dut.rocket_mmio_r_data[31:0])!==expected)$fatal(1,"BOOT_READ_HIGH_ALIAS_FORBIDDEN offset=%h got=%h expected=%h state=%0d root=%b",offset,dut.rocket_mmio_r_data,expected,dut.secure_boot_state,dut.trusted_root_evidence_live);
 @(negedge clk);rready=0;phase="IDLE";repeat(3)@(negedge clk);
 $display("MMIO_READ_EXACT offset=%h value=%h",offset,expected);
 endtask
 task automatic private_write(input logic[511:0]value,input logic[1:0]response);
 $display("UNIT_PRIVATE_WRITE_START cycle=%0d response=%0d",cycles,response);
 phase="PRIVATE_AW";phase_start=cycles;
 @(negedge clk);pa=35'h80040000;paw=1;
 do @(posedge clk);while(!dut.rocket_aw_ready);
 $display("UNIT_PRIVATE_AW_ACCEPT cycle=%0d",cycles);
 phase="PRIVATE_W";phase_start=cycles;
 @(negedge clk);paw=0;pw=1;pdata=value;
 do @(posedge clk);while(!dut.rocket_w_ready);
 $display("UNIT_PRIVATE_W_ACCEPT cycle=%0d",cycles);
 phase="PRIVATE_B";phase_start=cycles;
 @(negedge clk);pw=0;pb=1;
 do @(posedge clk);while(!dut.rocket_b_valid);
 if(dut.rocket_b_resp!==response||dut.rocket_b_id!=12'h123)$fatal(1,"PRIVATE_WRITE_RESPONSE_REQUIRED got=%b expected=%b",dut.rocket_b_resp,response);
 private_writes++;if(response!=0)private_denies++;
 @(negedge clk);pb=0;phase="IDLE";repeat(3)@(negedge clk);
 endtask
 task automatic private_read(input logic[511:0]expected);
 $display("UNIT_PRIVATE_READ_START cycle=%0d",cycles);
 phase="PRIVATE_AR";phase_start=cycles;
 @(negedge clk);pra=35'h80040000;par=1;
 do @(posedge clk);while(!dut.rocket_ar_ready);
 $display("UNIT_PRIVATE_AR_ACCEPT cycle=%0d",cycles);
 phase="PRIVATE_R";phase_start=cycles;
 @(negedge clk);par=0;pr=1;
 do @(posedge clk);while(!dut.rocket_r_valid);
 captured=dut.rocket_r_data;
 if(dut.rocket_r_resp!=0||!dut.rocket_r_last||dut.rocket_r_id!=12'h456||captured!==expected)$fatal(1,"PRIVATE_RX_DATA_CUSTODY_REQUIRED resp=%h actual=%h",dut.rocket_r_resp,captured);
 @(negedge clk);pr=0;phase="IDLE";repeat(3)@(negedge clk);
 endtask
 initial begin
 repeat(8)@(negedge clk);drive=1;rst_n=1;repeat(8)@(negedge clk);
 if(dut.secure_runtime_exec_enable||dut.runtime_write_lock_active||dut.runtime_exec_admitted||dut.native_mmio_admitted)$fatal(1,"COLD_GATES_REQUIRED");
 mmio(12'h084,1);
 for(integer i=0;i<12;i++)mmio(12'h300+12'(4*i),32'h10203040+32'(i));
 mmio(12'h330,7);mmio(12'h338,0);mmio(12'h334,1);
 if(!dut.trusted_root_evidence_live||dut.u_cxltee_trust_control.u_sdm_root_gate.evidence_source_hard)$fatal(1,"UNIT_SOFTWARE_ROOT_BRANCH_REQUIRED");
 mmio(12'h084,2);
 if(dut.secure_boot_state!=2||dut.runtime_write_lock_active)$fatal(1,"IMAGE_STAGING_VERIFY_PHASE_REQUIRED");
 private_write(IMAGE,0);private_read(IMAGE);
 if($test$plusargs("alias_only"))begin
  if(!dut.trusted_root_evidence_live||dut.secure_boot_state!=2)$fatal(1,"ALIAS_TEST_NATURAL_ROOT_VERIFY_REQUIRED");
  mmio_read32(12'h080,2);
  if(!$test$plusargs("alias_read_only"))begin
   mmio(12'h184,7);
   if(dut.secure_boot_state!=2||!dut.u_cxltee_trust_control.iopmp_cfg_entry_enable||!dut.u_cxltee_trust_control.iopmp_cfg_allow_read||!dut.u_cxltee_trust_control.iopmp_cfg_allow_write)$fatal(1,"IOPMP_CONTROL_WITHOUT_BOOT_COMMAND_REQUIRED");
   for(integer page=2;page<16;page++)if(page!=8&&page!=9)mmio((12'(page)<<8)|12'h084,32'h7f);
  end
  for(integer page=1;page<16;page++)if(page!=8&&page!=9)begin mmio_read32((12'(page)<<8)|12'h080,0);mmio_read32((12'(page)<<8)|12'h088,0);end
  mmio_read32(12'h080,2);
  $display("FULLWRAPPER_BOOT_DECODE_PASS UNIT_ONLY root=1 VERIFY=2 real084=ENTER_BEGIN high184_iopmp_only=1 all_upper_page_aliases_except_native800_900=1 no_CPU_crypto_PMP");$finish;
 end
 for(integer i=0;i<4;i++)begin
 mmio(12'h180,32'(i));mmio(12'h184,i==0?7:0);
 mmio(12'h188,i==0?32'h00010000:0);mmio(12'h18c,0);
 mmio(12'h190,i==0?32'h0003ffff:0);mmio(12'h194,0);mmio(12'h198,i==0?6:0);mmio(12'h19c,1);
 end
 mmio(12'h19c,2);
 for(integer i=0;i<12;i++)mmio(12'h100+12'(4*i),32'h50607080+32'(i));
 mmio(12'h130,7);mmio(12'h134,7);mmio(12'h084,3);
 if(dut.secure_boot_state!=3||!dut.secure_runtime_exec_enable)$fatal(1,"NATURAL_POLICY_LOCKED_REQUIRED state=%0d error=%0d",dut.secure_boot_state,dut.secure_boot_error);
 mmio(12'h054,42);mmio(12'h058,0);mmio(12'h138,42);mmio(12'h13c,0);mmio(12'h140,3);
 if(!dut.trusted_attestation_authorized)$fatal(1,"UNIT_GPU_AUTHORIZATION_COMMIT_REQUIRED");
 $display("LOCK_FRONTIER UNIT_ONLY raw=%b lock=%b combined=%b native=%b root=%b attest=%b mmio=%0d private=%0d",dut.secure_runtime_exec_enable,dut.runtime_write_lock_active,dut.runtime_exec_admitted,dut.native_mmio_admitted,dut.trusted_root_evidence_live,dut.trusted_attestation_authorized,mmio_writes,private_writes);
 if(!dut.runtime_write_lock_active||!dut.runtime_exec_admitted||!dut.native_mmio_admitted)$fatal(1,"COLD_LOCK_REQUIRED raw natural grant did not set write lock/admission");
 private_write(~IMAGE,2);private_read(IMAGE);
 // Security scrub revokes native admission before completion. Verified
 // runtime execution may remain enabled to handle teardown; old GPU
 // authorization must not reopen native admission or unlock RX writes.
 @(negedge clk);scrub_close=1;epoch=1;#1;
 if(dut.native_mmio_admitted)$fatal(1,"IMMEDIATE_SCRUB_NATIVE_CLOSURE_REQUIRED");
 repeat(8)@(negedge clk);scrub_close=0;repeat(8)@(negedge clk);
 if(dut.native_mmio_admitted||dut.trusted_attestation_authorized||!dut.runtime_write_lock_active)$fatal(1,"STALE_AUTH_CLOSURE_REQUIRED");
 private_write(~IMAGE,2);private_read(IMAGE);
 // Reload request without firmware/local-reset/epoch authorization must deny.
 reload=1;repeat(8)@(negedge clk);
 $display("RELOAD_DENIAL_FRONTIER state=%0d raw=%b lock=%b combined=%b native=%b reload_authorized=%b local_reset=%b quiesced=%b",dut.secure_boot_state,dut.secure_runtime_exec_enable,dut.runtime_write_lock_active,dut.runtime_exec_admitted,dut.native_mmio_admitted,dut.runtime_reload_request_raw,!dut.rocket_local_rst_n,dut.firmware_quiesced_ack);
 if(!dut.runtime_write_lock_active||dut.runtime_reload_request_raw||dut.runtime_reload_unlocked||dut.native_mmio_admitted)$fatal(1,"UNAUTHORIZED_RELOAD_DENIED_REQUIRED");
 private_write(~IMAGE,2);private_read(IMAGE);
 private_scrub=1;repeat(8)@(negedge clk);
 if(!dut.runtime_write_lock_active||dut.runtime_reload_request_raw||dut.runtime_reload_unlocked||dut.native_mmio_admitted)$fatal(1,"STALE_PROOF_RELOAD_DENIED_REQUIRED");
 private_scrub=0;reload=0;
 if(raw_edges!=1||lock_edges!=1||private_writes!=4||private_denies!=3)$fatal(1,"EXACT_LOCK_WRITE_TOTALS_REQUIRED");
 $display("FULLWRAPPER_RUNTIME_LOCK_PASS UNIT_ONLY no_CPU_crypto_PMP raw_edges=1 lock_edges=1 initial_write=OK postlock_denies=3 unchanged_RX=1 scrub_stale_reload_closed=1");$finish;
 end
 initial begin#1000000;
 $display("UNIT_WATCHDOG_DIAG cycle=%0d mmio=%0d private=%0d accept=%b raw=%b lock=%b combined=%b state=%0d error=%0d PAW=%b/%b addr=%h route=%b PW=%b/%b PB=%b/%b adapterW=%0d narrowAW=%b/%b addr=%h narrowW=%b/%b narrowB=%b/%b",cycles,mmio_writes,private_writes,dut.rocket_accept_enable,dut.secure_runtime_exec_enable,dut.runtime_write_lock_active,dut.runtime_exec_admitted,dut.secure_boot_state,dut.secure_boot_error,dut.rocket_aw_valid,dut.rocket_aw_ready,dut.rocket_aw_addr,dut.private_write_route,dut.rocket_w_valid,dut.rocket_w_ready,dut.rocket_b_valid,dut.rocket_b_ready,dut.u_private_cacheline_adapter.write_state,dut.private_aw_valid,dut.private_aw_ready_target,dut.private_aw_addr,dut.private_w_valid,dut.private_w_ready_target,dut.private_b_valid_target,dut.private_b_ready);
 $fatal(1,"WATCHDOG_UNIT_LOCK_COMPLETION_REQUIRED");end
endmodule
