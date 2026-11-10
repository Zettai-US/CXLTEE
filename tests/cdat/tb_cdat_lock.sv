`timescale 1ns/1ps
module cdat_case #(parameter logic [63:0] CAPACITY=64'h800000000)(output bit done);
import cafu_common_pkg::*;
logic clk=0; always #5 clk=~clk;
logic rst_n=0, reload=0, go=0, abort_doe=0;
logic ready,busy,error;
cafu_cfg_req_64bit_t doe_req='0;
cafu_cfg_ack_64bit_t doe_ack;
cafu_csr0_cfg_pkg::cafu_csr0_cfg_cr_req_t cfg_req='0;
cafu_csr0_cfg_pkg::cafu_csr0_cfg_cr_ack_t cfg_ack;
logic [31:0] table_words[0:23];
int index;
cafu_csr0_cfg #(.HDM_SIZE_BYTES(CAPACITY)) cfg(
.gated_clk(clk),
.rtl_clk(clk),
.cxl_or_conv_rst_n(rst_n),
.pwr_rst_n(rst_n),
.rst_n(rst_n),
.load_AFU_ATOMIC_TEST_ENGINE_FORCE_DISABLE('0),
.load_AFU_ATOMIC_TEST_ENGINE_INITIATE('0),
.load_CDAT_0(reload),
.load_CDAT_1(reload),
.load_CXL_MB_CMD('0),
.load_CXL_MB_CTRL('0),
.load_DEVICE_ERROR_LOG3('0),
.load_DEVICE_EVENT_COUNT('0),
.load_DOE_CTLREG('0),
.load_DOE_RDMAILREG('0),
.load_DOE_STSREG('0),
.load_DOE_WRMAILREG('0),
.load_DVSEC_FBCTRL2_STATUS2('0),
.load_DVSEC_FBCTRL_STATUS('0),
.lock_HDM_DEC_BASEHIGH('0),
.lock_HDM_DEC_BASELOW('0),
.lock_HDM_DEC_CTRL('0),
.lock_HDM_DEC_DPAHIGH('0),
.lock_HDM_DEC_DPALOW('0),
.lock_HDM_DEC_SIZEHIGH('0),
.lock_HDM_DEC_SIZELOW('0),
.new_AFU_ATOMIC_TEST_ENGINE_FORCE_DISABLE('0),
.new_AFU_ATOMIC_TEST_ENGINE_INITIATE('0),
.new_AFU_ATOMIC_TEST_ENGINE_STATUS('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_0('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_1('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_2('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_3('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_4('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_5('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_6('0),
.new_AFU_ATOMIC_TEST_READ_DATA_VALUE_7('0),
.new_CDAT_0(CAFU_TYPE2_CDAT_0),
.new_CDAT_1(cafu_type2_cdat_header1(CAPACITY)),
.new_CONFIG_CXL_ERRORS('0),
.new_CONFIG_DEVICE_INJECTION('0),
.new_CXL_DEV_CAP_EVENT_STATUS('0),
.new_CXL_DVSEC_TEST_CNF_BASE_HIGH('0),
.new_CXL_DVSEC_TEST_CNF_BASE_LOW('0),
.new_CXL_MB_BK_CMD_STATUS('0),
.new_CXL_MB_CMD('0),
.new_CXL_MB_CTRL('0),
.new_CXL_MB_STATUS('0),
.new_CXL_MEM_DEV_STATUS('0),
.new_DEVICE_AFU_LATENCY_MODE('0),
.new_DEVICE_AFU_STATUS1('0),
.new_DEVICE_AFU_STATUS2('0),
.new_DEVICE_AXI2CPI_STATUS_1('0),
.new_DEVICE_AXI2CPI_STATUS_2('0),
.new_DEVICE_ERROR_INJECTION('0),
.new_DEVICE_ERROR_LOG1('0),
.new_DEVICE_ERROR_LOG2('0),
.new_DEVICE_ERROR_LOG3('0),
.new_DEVICE_ERROR_LOG4('0),
.new_DEVICE_ERROR_LOG5('0),
.new_DEVICE_EVENT_COUNT('0),
.new_DEVMEM_DBECNT('0),
.new_DEVMEM_POISONCNT('0),
.new_DEVMEM_SBECNT('0),
.new_DOE_CTLREG('0),
.new_DOE_RDMAILREG('0),
.new_DOE_STSREG('0),
.new_DOE_WRMAILREG('0),
.new_DVSEC_FBCTRL2_STATUS2('0),
.new_DVSEC_FBCTRL_STATUS('0),
.new_HDM_DEC_CTRL('0),
.new_MC_STATUS('0),
.CXL_DVSEC_TEST_CAP2_cache_size_device('0),
.CXL_DVSEC_TEST_CAP2_cache_size_unit('0),
.HDM_DEC_CTRL_target_dev_type('0),
.POR_CXL_DEV_CAP_ARRAY_0_dtype_3_0('0),
.POR_DVSEC_FBCAP_HDR2_cache_capable('0),
.POR_DVSEC_FBCAP_HDR2_cache_wb_and_inv_capable('0),
.POR_DVSEC_FBCAP_HDR2_cxl_reset_capable('0),
.POR_DVSEC_FBCAP_HDR2_cxl_reset_mem_clr_capable('0),
.POR_DVSEC_FBCAP_HDR2_cxl_reset_timeout('0),
.POR_DVSEC_FBCAP_HDR2_hdm_count('0),
.POR_DVSEC_FBCAP_HDR2_mem_capable('0),
.POR_DVSEC_FBCAP_HDR2_mem_hwinit_mode('0),
.POR_DVSEC_FBCAP_HDR2_pm_init_comp_capable('0),
.POR_DVSEC_FBLOCK_cache_size('0),
.POR_DVSEC_FBLOCK_cache_size_unit('0),
.POR_DVSEC_FBRANGE1SZHIGH_memory_size(CAPACITY[63:32]),
.POR_DVSEC_FBRANGE1SZLOW_desired_interleave('0),
.POR_DVSEC_FBRANGE1SZLOW_media_type('0),
.POR_DVSEC_FBRANGE1SZLOW_mem_active('0),
.POR_DVSEC_FBRANGE1SZLOW_mem_valid('0),
.POR_DVSEC_FBRANGE1SZLOW_memory_active_timeout('0),
.POR_DVSEC_FBRANGE1SZLOW_memory_class('0),
.POR_DVSEC_FBRANGE1SZLOW_memory_size_low(CAPACITY[31:28]),
.POR_DVSEC_HDR1_dvsec_revision('0),
.POR_DVSEC_HDR1_dvsec_vendor_id('0),
.support_cache_dirty_evict('0),
.support_cache_read_current('0),
.support_cache_read_down('0),
.support_cache_read_shared('0),
.support_cache_write_itom('0),
.support_cache_write_wow_inv('0),
.support_cache_write_wow_invf('0),
.req(cfg_req),
.ack(cfg_ack));
cafu_csr_doe doe(.clk(clk),.rst(!rst_n),.cxl_dev_type(CAFU_TYPE_2_DEV),
.doe_poisoned_wr_err(1'b0),.treg_req_doe(doe_req),.treg_ack_doe(doe_ack),
.doe_abort(abort_doe),.doe_go(go),.doe_ready(ready),.doe_busy(busy),.doe_error(error),
.cdat_0(cfg.CDAT_0),
.cdat_1(cfg.CDAT_1),
.cdat_2(cfg.CDAT_2),
.cdat_3(cfg.CDAT_3),
.dsmas_0(cfg.DSMAS_0),
.dsmas_1(cfg.DSMAS_1),
.dsmas_2(cfg.DSMAS_2),
.dsmas_3(cfg.DSMAS_3),
.dsmas_4(cfg.DSMAS_4),
.dsmas_5(cfg.DSMAS_5),
.dslbis_0(cfg.DSLBIS_0),
.dslbis_1(cfg.DSLBIS_1),
.dslbis_2(cfg.DSLBIS_2),
.dslbis_3(cfg.DSLBIS_3),
.dslbis_4(cfg.DSLBIS_4),
.dslbis_5(cfg.DSLBIS_5),
.dsis_0(cfg.DSIS_0),
.dsis_1(cfg.DSIS_1),
.dsemts_0(cfg.DSEMTS_0),
.dsemts_1(cfg.DSEMTS_1),
.dsemts_2(cfg.DSEMTS_2),
.dsemts_3(cfg.DSEMTS_3),
.dsemts_4(cfg.DSEMTS_4),
.dsemts_5(cfg.DSEMTS_5));
task automatic access_doe(input bit wr,input logic[11:0] addr,input logic[31:0] data,output logic[31:0] result);
 @(negedge clk); doe_req='0;doe_req.valid=1;doe_req.opcode=wr?CFGWR:CFGRD;
 doe_req.addr.cfg.offset=addr;doe_req.be=addr[2]?8'hf0:8'h0f;
 doe_req.data={data,data};
 // DOE read data occupies the addressed dword lane.
 #1;
 if(wr) assert(doe_ack.write_valid) else $fatal(1,"DOE write ack");
 else assert(doe_ack.read_valid) else $fatal(1,"DOE read ack");
 result=doe_ack.data[31:0];
 @(negedge clk);
 doe_req='0;repeat(2) @(negedge clk);
endtask
task automatic wr(input logic[11:0] addr,input logic[31:0] data);
 logic [31:0] ignored;access_doe(1,addr,data,ignored);
endtask
task automatic rd(output logic[31:0] data);
 access_doe(0,12'hf54,0,data);
endtask
task automatic entry(input int handle,input int count,input int next_handle);
 logic [31:0] v,again;
 wr(12'hf50,32'h00021e98);wr(12'hf50,3);wr(12'hf50,handle<<16);
 @(negedge clk);go=1;@(negedge clk);go=0;
 repeat(3) @(negedge clk);
 assert(ready && !error) else $fatal(1,"DOE not ready");
 for(int i=0;i<count;i++) begin
  rd(v);
  // A slow consumer can reread without popping; mailbox must be stable.
  repeat(3) @(negedge clk);rd(again);
  assert(v==again) else $fatal(1,"Mailbox changed without acknowledgement");
  if(i==0) assert(v==32'h00021e98) else $fatal(1,"Response header %x",v);
  if(i==1) assert(v==count) else $fatal(1,"Response length %x",v);
  if(i==2) assert(v[31:16]==next_handle) else $fatal(1,"Next handle %x",v);
  if(i>=3) begin table_words[index]=v;index++;end
  wr(12'hf54,0);
 end
 assert(!ready && !busy && !error) else $fatal(1,"Mailbox not idle");
endtask
task automatic read_table;
 logic[7:0] checksum;
 index=0;entry(0,7,1);entry(1,9,4);entry(4,5,5);entry(5,9,65535);
 assert(index==18 && table_words[0]==72) else $fatal(1,"CDAT length");
 checksum=0;
 for(int i=0;i<18;i++) for(int b=0;b<4;b++) checksum+=table_words[i][8*b+:8];
 assert(checksum==0) else $fatal(1,"CDAT checksum %x",checksum);
 assert({table_words[9],table_words[8]}==CAPACITY) else $fatal(1,"DSMAS capacity");
 assert({table_words[17],table_words[16]}==CAPACITY) else $fatal(1,"DSEMTS capacity");
 assert({table_words[7],table_words[6]}==0 && {table_words[15],table_words[14]}==0) else $fatal(1,"Base/offset");
 assert(table_words[4]==32'h00180000 && table_words[12]==32'h00180004 && table_words[13]==32'h100) else $fatal(1,"Type or attributes");
 assert({cfg.DVSEC_FBRANGE1SZHIGH.memory_size,cfg.DVSEC_FBRANGE1SZLOW.memory_size_low,28'b0}==CAPACITY) else $fatal(1,"DVSEC mismatch");
 assert(cfg.DVSEC_FBLOCK.config_lock==0 && cfg.DVSEC_FBCTRL_STATUS.mem_enable==0) else $fatal(1,"Enable/lock reset changed");
endtask
task automatic cfg_write(input bit memory_space,input logic[47:0] addr,input logic[31:0] data);
 @(negedge clk);cfg_req='0;cfg_req.valid=1;
 cfg_req.opcode=memory_space?ed_rtlgen_pkg_v12::MWR:ed_rtlgen_pkg_v12::CFGWR;
 cfg_req.addr.mem.offset=addr;cfg_req.be=8'h0f;cfg_req.data={32'b0,data};
 repeat(3) @(negedge clk);cfg_req='0;repeat(3) @(negedge clk);
endtask
task automatic test_lock;
 // MMIO cannot lock PCI config. Actual config writes retain sticky lock semantics.
 cfg_write(1,48'hf14,1);
 assert(!cfg.DVSEC_FBLOCK.config_lock) else $fatal(1,"MMIO locked config");
 cfg_write(0,48'hf0c,7);
 assert(cfg.DVSEC_FBCTRL_STATUS.mem_enable) else $fatal(1,"Unlocked enable failed");
 cfg_write(0,48'hf0c,3);
 assert(!cfg.DVSEC_FBCTRL_STATUS.mem_enable) else $fatal(1,"Unlocked disable failed");
 cfg_write(0,48'hf14,1);
 assert(cfg.DVSEC_FBLOCK.config_lock) else $fatal(1,"Lock set failed");
 cfg_write(0,48'hf0c,7);cfg_write(0,48'hf14,0);
 assert(cfg.DVSEC_FBLOCK.config_lock && !cfg.DVSEC_FBCTRL_STATUS.mem_enable) else $fatal(1,"Lock bypass");
 rst_n=0;repeat(3) @(negedge clk);rst_n=1;repeat(3) @(negedge clk);
 read_table();
endtask
initial begin
 repeat(4) @(negedge clk);rst_n=1;repeat(4) @(negedge clk);
 read_table();
 // Removed performance handle must be rejected, then recover via DOE abort.
 wr(12'hf50,32'h00021e98);wr(12'hf50,3);wr(12'hf50,32'h00020000);
 repeat(4) @(negedge clk);assert(error && !ready) else $fatal(1,"Removed DSLBIS handle accepted");
 abort_doe=1;repeat(3) @(negedge clk);abort_doe=0;repeat(3) @(negedge clk);
 reload=1;@(negedge clk);reload=0;repeat(3) @(negedge clk);read_table();
 wr(12'hf50,32'h00021e98);wr(12'hf50,3);
 abort_doe=1;repeat(3) @(negedge clk);abort_doe=0;repeat(3) @(negedge clk);read_table();
 rst_n=0;repeat(3) @(negedge clk);rst_n=1;repeat(3) @(negedge clk);read_table();
 test_lock();
 $display("CDAT_LOCK_PASS capacity=%h checksum=%h",CAPACITY,table_words[1][15:8]);done=1;
end
endmodule
module tb_cdat_lock;
 wire[3:0] done;
 cdat_case #(.CAPACITY(64'h10000000)) c0(done[0]);
 cdat_case #(.CAPACITY(64'h400000000)) c1(done[1]);
 cdat_case #(.CAPACITY(64'h800000000)) c2(done[2]);
 cdat_case #(.CAPACITY(64'h1000000000)) c3(done[3]);
 initial begin wait(&done); $display("ALL_CDAT_LOCK_TESTS_PASS");$finish;end
 initial begin #1000000;$fatal(1,"Timeout");end
endmodule
