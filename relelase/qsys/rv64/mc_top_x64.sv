// mc_top_x64.sv
// Modified memory controller top for x64 non-ECC DDR4 (IA-780i board)
// Based on Intel CXL ED mc_top.sv but configured for x64 without ECC
//
// Key differences from original mc_top:
// - DQ_WIDTH = 64 (vs 72 for ECC)
// - DQS_WIDTH = 8 (vs 9 for ECC)
// - DBI_WIDTH = 8 (vs 9 for ECC)
// - Data width = 512 bits (vs 576 for ECC)
// - ECC encoding/decoding bypassed

`include "cxl_ed_defines.svh.iv"

module mc_top_x64
  import ed_mc_axi_if_pkg::*;
  import mc_ecc_pkg::*;
#(
   parameter MC_CHANNEL               = 2,

   // DDR4 Pin widths - x64 non-ECC configuration
   parameter MC_HA_DDR4_ADDR_WIDTH    = 17,
   parameter MC_HA_DDR4_BA_WIDTH      = 2,
   parameter MC_HA_DDR4_BG_WIDTH      = 2,
   parameter MC_HA_DDR4_CK_WIDTH      = 1,
   parameter MC_HA_DDR4_CKE_WIDTH     = 1,
   parameter MC_HA_DDR4_CS_WIDTH      = 1,
   parameter MC_HA_DDR4_ODT_WIDTH     = 1,
   parameter MC_HA_DDR4_DQ_WIDTH      = 64,   // x64 non-ECC
   parameter MC_HA_DDR4_DQS_WIDTH     = 8,    // 8 DQS pairs for x64
   parameter MC_HA_DDR4_DBI_WIDTH     = 8,    // 8 DBI/DM pins

   // EMIF AMM interface widths - 512-bit for x64
   parameter EMIF_AMM_ADDR_WIDTH      = 27,
   parameter EMIF_AMM_DATA_WIDTH      = 512,  // 64 * 8 = 512 bits (vs 576 for x72)
   parameter EMIF_AMM_BURST_WIDTH     = 7,
   parameter EMIF_AMM_BE_WIDTH        = 64,   // 64 bytes (vs 72 for ECC)

   parameter REG_ON_REQFIFO_INPUT_EN  = 0,
   parameter REG_ON_REQFIFO_OUTPUT_EN = 0,
   parameter REG_ON_RSPFIFO_OUTPUT_EN = 0,

   parameter MC_HA_DP_ADDR_WIDTH      = 46,
   parameter MC_HA_DP_DATA_WIDTH      = 512,
   parameter MC_ECC_EN                = 0,    // ECC disabled for x64
   parameter MC_ECC_ENC_LATENCY       = 0,
   parameter MC_ECC_DEC_LATENCY       = 1,
   parameter MC_RAM_INIT_W_ZERO_EN    = 1,
   parameter MEMSIZE_WIDTH            = 64,

   // Localparams
   localparam MC_MDATA_WIDTH          = 14,
   localparam MC_SR_STAT_WIDTH        = 5,
   localparam MC_HA_DP_SYMBOL_WIDTH   = 8,
   localparam MC_HA_DP_BE_WIDTH       = MC_HA_DP_DATA_WIDTH / MC_HA_DP_SYMBOL_WIDTH,
   localparam REQFIFO_DEPTH_WIDTH     = 6,
   localparam RSPFIFO_DEPTH_WIDTH     = 6,
   localparam RST_REG_NUM             = 2,

   parameter FULL_ADDR_MSB = 51,
   parameter FULL_ADDR_LSB =  6,
   parameter CHAN_ADDR_MSB = 51,
   parameter CHAN_ADDR_LSB =  6
)
(
   input logic                            eclk,
   input logic                            reset_n_eclk,

   output logic [MEMSIZE_WIDTH-1:0]       mc2ha_memsize,
   output logic [MC_SR_STAT_WIDTH-1:0]    mc_sr_status_eclk [MC_CHANNEL-1:0],
   output mc_ecc_pkg::mc_err_cnt_t [MC_CHANNEL-1:0] mc_err_cnt,

   // AXI4 interface from CXL IP
   input  ed_mc_axi_if_pkg::t_to_mc_axi4   [MC_CHANNEL-1:0] iafu2mc_to_mc_axi4,
   output ed_mc_axi_if_pkg::t_from_mc_axi4 [MC_CHANNEL-1:0] mc2iafu_from_mc_axi4,

   // DDR4 Interface
   input  logic [MC_CHANNEL-1:0]                          mem_refclk,
   output logic [MC_CHANNEL-1:0]                          mem_act_n,
   output logic [MC_CHANNEL-1:0]                          mem_reset_n,
   output logic [MC_CHANNEL-1:0]                          mem_par,
   input  logic [MC_CHANNEL-1:0]                          mem_oct_rzqin,
   input  logic [MC_CHANNEL-1:0]                          mem_alert_n,

   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_CK_WIDTH-1:0]   mem_ck,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_CK_WIDTH-1:0]   mem_ck_n,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_ADDR_WIDTH-1:0] mem_a,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_BA_WIDTH-1:0]   mem_ba,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_BG_WIDTH-1:0]   mem_bg,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_CKE_WIDTH-1:0]  mem_cke,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_CS_WIDTH-1:0]   mem_cs_n,
   output logic [MC_CHANNEL-1:0][MC_HA_DDR4_ODT_WIDTH-1:0]  mem_odt,

   inout wire [MC_CHANNEL-1:0][MC_HA_DDR4_DQS_WIDTH-1:0] mem_dqs,
   inout wire [MC_CHANNEL-1:0][MC_HA_DDR4_DQS_WIDTH-1:0] mem_dqs_n,
   inout wire [MC_CHANNEL-1:0][MC_HA_DDR4_DQ_WIDTH-1:0]  mem_dq,
   inout wire [MC_CHANNEL-1:0][MC_HA_DDR4_DBI_WIDTH-1:0] mem_dbi_n
);

   // ============================================================
   // Internal signals
   // ============================================================

   // Calibration bus
   logic [4095:0]         calbus_seq_param_tbl [MC_CHANNEL-1:0];
   logic [31:0]           calbus_rdata [MC_CHANNEL-1:0];
   logic [31:0]           calbus_wdata   [MC_CHANNEL-1:0];
   logic [19:0]           calbus_address [MC_CHANNEL-1:0];
   logic [MC_CHANNEL-1:0] calbus_read;
   logic [MC_CHANNEL-1:0] calbus_write;
   logic                  calbus_clk;

   // Memory size per channel
   logic [MEMSIZE_WIDTH-1:0] mc_chan_memsize [MC_CHANNEL-1:0];

   // EMIF AMM interface signals
   logic [MC_CHANNEL-1:0]             emif_amm_read;
   logic [MC_CHANNEL-1:0]             emif_amm_write;
   logic [EMIF_AMM_ADDR_WIDTH-1:0]    emif_amm_address    [MC_CHANNEL-1:0];
   logic [EMIF_AMM_DATA_WIDTH-1:0]    emif_amm_writedata  [MC_CHANNEL-1:0];
   logic [EMIF_AMM_BURST_WIDTH-1:0]   emif_amm_burstcount [MC_CHANNEL-1:0];
   logic [EMIF_AMM_BE_WIDTH-1:0]      emif_amm_byteenable [MC_CHANNEL-1:0];
   logic [MC_CHANNEL-1:0]             emif_amm_readdatavalid;
   logic [MC_CHANNEL-1:0]             emif_amm_ready;
   logic [EMIF_AMM_DATA_WIDTH-1:0]    emif_amm_readdata [MC_CHANNEL-1:0];

   // EMIF clocks and status
   logic [MC_CHANNEL-1:0] emif_usr_clk;
   logic [MC_CHANNEL-1:0] emif_usr_reset_n;
   logic [MC_CHANNEL-1:0] local_cal_success;
   logic [MC_CHANNEL-1:0] local_cal_fail;
   logic [MC_CHANNEL-1:0] local_reset_done;
   logic [MC_CHANNEL-1:0] pll_ref_clk_out;
   logic [MC_CHANNEL-1:0] pll_locked;

   // Channel adapter signals
   logic [MC_CHANNEL-1:0] iafu2mc_read_eclk;
   logic [MC_CHANNEL-1:0] iafu2mc_write_eclk;
   logic [MC_CHANNEL-1:0] iafu2mc_write_poison_eclk;
   logic [MC_CHANNEL-1:0] iafu2mc_write_ras_sbe_eclk;
   logic [MC_CHANNEL-1:0] iafu2mc_write_ras_dbe_eclk;
   logic [MC_CHANNEL-1:0] mc2iafu_ready_eclk;
   logic [MC_CHANNEL-1:0] mc2iafu_read_poison_eclk;
   logic [MC_CHANNEL-1:0] mc2iafu_readdatavalid_eclk;

   logic [MC_HA_DP_ADDR_WIDTH-1:0]    iafu2mc_address_eclk    [MC_CHANNEL-1:0];
   logic [MC_MDATA_WIDTH-1:0]         iafu2mc_req_mdata_eclk  [MC_CHANNEL-1:0];
   logic [MC_HA_DP_DATA_WIDTH-1:0]    iafu2mc_writedata_eclk  [MC_CHANNEL-1:0];
   logic [MC_HA_DP_BE_WIDTH-1:0]      iafu2mc_byteenable_eclk [MC_CHANNEL-1:0];
   logic [MC_HA_DP_DATA_WIDTH-1:0]    mc2iafu_readdata_eclk   [MC_CHANNEL-1:0];
   logic [MC_MDATA_WIDTH-1:0]         mc2iafu_rsp_mdata_eclk  [MC_CHANNEL-1:0];

   // Packed versions for axi2avmm bridge
   logic [MC_CHANNEL-1:0][MC_HA_DP_ADDR_WIDTH-1:0]   address_eclk;
   logic [MC_CHANNEL-1:0][MC_MDATA_WIDTH-1:0]        req_mdata_eclk;
   logic [MC_CHANNEL-1:0][MC_HA_DP_DATA_WIDTH-1:0]   writedata_eclk;
   logic [MC_CHANNEL-1:0][MC_HA_DP_BE_WIDTH-1:0]     byteenable_eclk;
   logic [MC_CHANNEL-1:0][MC_HA_DP_DATA_WIDTH-1:0]   readdata_eclk;
   logic [MC_CHANNEL-1:0][MC_MDATA_WIDTH-1:0]        rsp_mdata_eclk;

   // ECC dummy signals (disabled)
   logic [7:0] ecc_err_corrected_eclk [MC_CHANNEL-1:0];
   logic [7:0] ecc_err_detected_eclk  [MC_CHANNEL-1:0];
   logic [7:0] ecc_err_fatal_eclk     [MC_CHANNEL-1:0];
   logic [7:0] ecc_err_syn_e_eclk     [MC_CHANNEL-1:0];
   logic [MC_CHANNEL-1:0] ecc_err_valid_eclk;

   // Reset registers
   logic [RST_REG_NUM-1:0] emif_usr_reset_n_reg [MC_CHANNEL-1:0];

   // FIFO signals
   localparam REQFIFO_DATA_WIDTH = 640;
   localparam RSPFIFO_DATA_WIDTH = 560;

   logic [REQFIFO_DATA_WIDTH-1:0]   reqfifo_data_in_eclk    [MC_CHANNEL-1:0];
   logic [REQFIFO_DATA_WIDTH-1:0]   reqfifo_data_out_mclk   [MC_CHANNEL-1:0];
   logic [REQFIFO_DEPTH_WIDTH-1:0]  reqfifo_wrusedw_eclk    [MC_CHANNEL-1:0];
   logic [MC_CHANNEL-1:0]           reqfifo_wen_eclk;
   logic [MC_CHANNEL-1:0]           reqfifo_ren_mclk;
   logic [MC_CHANNEL-1:0]           reqfifo_empty_mclk;
   logic [MC_CHANNEL-1:0]           reqfifo_full_eclk;
   logic [MC_CHANNEL-1:0]           reqfifo_empty_eclk;
   logic [REQFIFO_DEPTH_WIDTH-1:0]  reqfifo_fill_level_eclk [MC_CHANNEL-1:0];

   logic [RSPFIFO_DATA_WIDTH-1:0]   rspfifo_data_in_mclk    [MC_CHANNEL-1:0];
   logic [RSPFIFO_DATA_WIDTH-1:0]   rspfifo_data_out_eclk   [MC_CHANNEL-1:0];
   logic [MC_CHANNEL-1:0]           rspfifo_wen_mclk;
   logic [MC_CHANNEL-1:0]           rspfifo_ren_eclk;
   logic [MC_CHANNEL-1:0]           rspfifo_full_mclk;
   logic [MC_CHANNEL-1:0]           rspfifo_full_eclk;
   logic [MC_CHANNEL-1:0]           rspfifo_empty_eclk;
   logic [RSPFIFO_DEPTH_WIDTH-1:0]  rspfifo_fill_level_eclk [MC_CHANNEL-1:0];

   // Internal RMW signals
   logic [7:0]                       mem_ecc_err_corrected_rmw_mclk [MC_CHANNEL-1:0];
   logic [7:0]                       mem_ecc_err_detected_rmw_mclk  [MC_CHANNEL-1:0];
   logic [7:0]                       mem_ecc_err_fatal_rmw_mclk     [MC_CHANNEL-1:0];
   logic [7:0]                       mem_ecc_err_syn_e_rmw_mclk     [MC_CHANNEL-1:0];
   logic [MC_HA_DP_DATA_WIDTH-1:0]   mem_readdata_rmw_mclk          [MC_CHANNEL-1:0];
   logic [MC_HA_DP_DATA_WIDTH-1:0]   mem_writedata_rmw_mclk         [MC_CHANNEL-1:0];
   logic [MC_HA_DP_BE_WIDTH-1:0]     mem_byteenable_rmw_mclk        [MC_CHANNEL-1:0];
   logic [EMIF_AMM_ADDR_WIDTH-1:0]   mem_address_rmw_mclk           [MC_CHANNEL-1:0];

   logic [MC_CHANNEL-1:0]            mem_read_poison_rmw_mclk;
   logic [MC_CHANNEL-1:0]            mem_readdatavalid_rmw_mclk;
   logic [MC_CHANNEL-1:0]            mem_ready_rmw_mclk;
   logic [MC_CHANNEL-1:0]            mem_write_ras_sbe_mclk;
   logic [MC_CHANNEL-1:0]            mem_write_ras_dbe_mclk;
   logic [MC_CHANNEL-1:0]            mem_read_rmw_mclk;
   logic [MC_CHANNEL-1:0]            mem_write_rmw_mclk;
   logic [MC_CHANNEL-1:0]            mem_write_poison_rmw_mclk;

   // ============================================================
   // Pack/unpack signals for AXI2AVMM bridge
   // ============================================================
   always_comb begin
      for (int mc = 0; mc < MC_CHANNEL; mc++) begin
         iafu2mc_address_eclk[mc]    = address_eclk[mc];
         iafu2mc_req_mdata_eclk[mc]  = req_mdata_eclk[mc];
         iafu2mc_writedata_eclk[mc]  = writedata_eclk[mc];
         iafu2mc_byteenable_eclk[mc] = byteenable_eclk[mc];

         readdata_eclk[mc]   = mc2iafu_readdata_eclk[mc];
         rsp_mdata_eclk[mc]  = mc2iafu_rsp_mdata_eclk[mc];
      end
   end

   // ============================================================
   // AXI4 to AVMM Bridge
   // ============================================================
`ifndef T1IP
  `ifdef OOORSP_MC_AXI2AVMM
   axi2avmm_bridge #(
      .NUM_MC_CHANS     ( MC_CHANNEL ),
      .REQ_MDATA_BW     ( MC_MDATA_WIDTH ),
      .DATA_BW          ( MC_HA_DP_DATA_WIDTH ),
      .DATA_BE_BW       ( MC_HA_DP_BE_WIDTH ),
      .FULL_ADDR_MSB    ( FULL_ADDR_MSB ),
      .FULL_ADDR_LSB    ( FULL_ADDR_LSB ),
      .CHAN_ADDR_MSB    ( CHAN_ADDR_MSB ),
      .CHAN_ADDR_LSB    ( CHAN_ADDR_LSB ),
      .REQFIFO_DEPTH_BW ( REQFIFO_DEPTH_WIDTH ),
      .ALTECC_INST_BW   ( 8 )  // 8 for x64 (vs 9 for x72)
   ) inst_axi2avmm_bridge (
      .ip_clk   ( eclk ),
      .ip_rst_n ( reset_n_eclk ),

      .i_to_mc_axi4   ( iafu2mc_to_mc_axi4   ),
      .o_from_mc_axi4 ( mc2iafu_from_mc_axi4 ),

      .o_avmm_read          ( iafu2mc_read_eclk ),
      .o_avmm_write         ( iafu2mc_write_eclk ),
      .o_avmm_write_poison  ( iafu2mc_write_poison_eclk ),
      .o_avmm_write_ras_sbe ( iafu2mc_write_ras_sbe_eclk ),
      .o_avmm_write_ras_dbe ( iafu2mc_write_ras_dbe_eclk ),
      .o_avmm_req_mdata     ( req_mdata_eclk ),
      .o_avmm_writedata     ( writedata_eclk ),
      .o_avmm_byteenable    ( byteenable_eclk ),
      .o_avmm_address       ( address_eclk ),

      .i_avmm_ready              ( mc2iafu_ready_eclk ),
      .i_avmm_read_poison        ( mc2iafu_read_poison_eclk ),
      .i_avmm_ecc_err_valid      ( ecc_err_valid_eclk ),
      .i_avmm_readdatavalid      ( mc2iafu_readdatavalid_eclk ),
      .i_avmm_rsp_mdata          ( rsp_mdata_eclk ),
      .i_avmm_readdata           ( readdata_eclk ),
      .i_avmm_ecc_err_corrected  ( {MC_CHANNEL{8'h0}} ),  // ECC disabled
      .i_avmm_ecc_err_syn_e      ( {MC_CHANNEL{8'h0}} ),
      .i_avmm_ecc_err_fatal      ( {MC_CHANNEL{8'h0}} ),
      .i_avmm_ecc_err_detected   ( {MC_CHANNEL{8'h0}} )
   );
  `endif
`endif

   // ============================================================
   // Memory size calculation
   // ============================================================
   always_comb begin
      mc2ha_memsize = '0;
      for (int i = 0; i < MC_CHANNEL; i++) begin
         mc2ha_memsize = mc2ha_memsize + mc_chan_memsize[i];
      end
   end

   // ============================================================
   // Per-channel logic
   // ============================================================
   generate
   for (genvar ch = 0; ch < MC_CHANNEL; ch++) begin : GEN_CHANNEL

      // Memory channel size: 2^27 rows * 64 bytes = 8GB per channel
      assign mc_chan_memsize[ch] = 64'h2_0000_0000;  // 8GB

      // Initialize ECC error signals to 0 (ECC disabled)
      assign ecc_err_valid_eclk[ch] = 1'b0;
      assign mem_ecc_err_corrected_rmw_mclk[ch] = 8'h0;
      assign mem_ecc_err_detected_rmw_mclk[ch]  = 8'h0;
      assign mem_ecc_err_fatal_rmw_mclk[ch]     = 8'h0;
      assign mem_ecc_err_syn_e_rmw_mclk[ch]     = 8'h0;

      // Initialize mc_err_cnt
      assign mc_err_cnt[ch] = '0;

      // Channel adapter instantiation
      mc_channel_adapter #(
         .MC_HA_DP_ADDR_WIDTH      (MC_HA_DP_ADDR_WIDTH     ),
         .MC_HA_DP_DATA_WIDTH      (MC_HA_DP_DATA_WIDTH     ),
         .MC_ECC_EN                (0                       ),  // ECC disabled
         .MC_ECC_ENC_LATENCY       (MC_ECC_ENC_LATENCY      ),
         .MC_ECC_DEC_LATENCY       (MC_ECC_DEC_LATENCY      ),
         .MC_RAM_INIT_W_ZERO_EN    (MC_RAM_INIT_W_ZERO_EN   ),
         .EMIF_AMM_ADDR_WIDTH      (EMIF_AMM_ADDR_WIDTH     ),
         .EMIF_AMM_DATA_WIDTH      (EMIF_AMM_DATA_WIDTH     ),
         .EMIF_AMM_BURST_WIDTH     (EMIF_AMM_BURST_WIDTH    ),
         .EMIF_AMM_BE_WIDTH        (EMIF_AMM_BE_WIDTH       ),
         .REG_ON_REQFIFO_INPUT_EN  (REG_ON_REQFIFO_INPUT_EN ),
         .REG_ON_REQFIFO_OUTPUT_EN (REG_ON_REQFIFO_OUTPUT_EN),
         .REG_ON_RSPFIFO_OUTPUT_EN (REG_ON_RSPFIFO_OUTPUT_EN)
      ) mc_channel_adapter_inst (
         .eclk                           (eclk),
         .reset_n_eclk                   (reset_n_eclk),
         .mc_baseaddr_cl                 ('0),
         .mc_baseaddr_cl_vld             (1'b1),

         .mc2iafu_ready_eclk             (mc2iafu_ready_eclk[ch]),
         .iafu2mc_read_eclk              (iafu2mc_read_eclk[ch]),
         .iafu2mc_write_eclk             (iafu2mc_write_eclk[ch]),
         .iafu2mc_write_poison_eclk      (iafu2mc_write_poison_eclk[ch]),
         .iafu2mc_write_ras_sbe_eclk     (iafu2mc_write_ras_sbe_eclk[ch]),
         .iafu2mc_write_ras_dbe_eclk     (iafu2mc_write_ras_dbe_eclk[ch]),
         .iafu2mc_address_eclk           (iafu2mc_address_eclk[ch]),
         .iafu2mc_req_mdata_eclk         (iafu2mc_req_mdata_eclk[ch]),
         .mc2iafu_readdata_eclk          (mc2iafu_readdata_eclk[ch]),
         .mc2iafu_rsp_mdata_eclk         (mc2iafu_rsp_mdata_eclk[ch]),
         .iafu2mc_writedata_eclk         (iafu2mc_writedata_eclk[ch]),
         .iafu2mc_byteenable_eclk        (iafu2mc_byteenable_eclk[ch]),
         .mc2iafu_read_poison_eclk       (mc2iafu_read_poison_eclk[ch]),
         .mc2iafu_readdatavalid_eclk     (mc2iafu_readdatavalid_eclk[ch]),

         .mc2iafu_ecc_err_corrected_eclk (/* unused */),
         .mc2iafu_ecc_err_detected_eclk  (/* unused */),
         .mc2iafu_ecc_err_fatal_eclk     (/* unused */),
         .mc2iafu_ecc_err_syn_e_eclk     (/* unused */),
         .mc2iafu_ecc_err_valid_eclk     (/* unused */),

         .emif_usr_clk                   (emif_usr_clk[ch]),
         .emif_usr_reset_n               (emif_usr_reset_n[ch]),
         .emif_pll_locked                (pll_locked[ch]),
         .emif_reset_done                (local_reset_done[ch]),
         .emif_cal_success               (local_cal_success[ch]),
         .emif_cal_fail                  (local_cal_fail[ch]),

         .mc_sr_status_eclk              (mc_sr_status_eclk[ch]),

         .mem_ecc_err_corrected_rmw_mclk (mem_ecc_err_corrected_rmw_mclk[ch]),
         .mem_ecc_err_detected_rmw_mclk  (mem_ecc_err_detected_rmw_mclk[ch]),
         .mem_ecc_err_fatal_rmw_mclk     (mem_ecc_err_fatal_rmw_mclk[ch]),
         .mem_ecc_err_syn_e_rmw_mclk     (mem_ecc_err_syn_e_rmw_mclk[ch]),
         .mem_read_poison_rmw_mclk       (mem_read_poison_rmw_mclk[ch]),
         .mem_readdatavalid_rmw_mclk     (mem_readdatavalid_rmw_mclk[ch]),
         .mem_readdata_rmw_mclk          (mem_readdata_rmw_mclk[ch]),
         .mem_ready_rmw_mclk             (mem_ready_rmw_mclk[ch]),
         .mem_writedata_rmw_mclk         (mem_writedata_rmw_mclk[ch]),
         .mem_byteenable_rmw_mclk        (mem_byteenable_rmw_mclk[ch]),
         .mem_write_ras_sbe_mclk         (mem_write_ras_sbe_mclk[ch]),
         .mem_write_ras_dbe_mclk         (mem_write_ras_dbe_mclk[ch]),
         .mem_address_rmw_mclk           (mem_address_rmw_mclk[ch]),
         .mem_read_rmw_mclk              (mem_read_rmw_mclk[ch]),
         .mem_write_rmw_mclk             (mem_write_rmw_mclk[ch]),
         .mem_write_poison_rmw_mclk      (mem_write_poison_rmw_mclk[ch]),

         .reqfifo_data_in_eclk           (reqfifo_data_in_eclk[ch]),
         .reqfifo_data_out_mclk          (reqfifo_data_out_mclk[ch]),
         .reqfifo_wen_eclk               (reqfifo_wen_eclk[ch]),
         .reqfifo_ren_mclk               (reqfifo_ren_mclk[ch]),
         .reqfifo_empty_mclk             (reqfifo_empty_mclk[ch]),
         .reqfifo_wrusedw_eclk           (reqfifo_wrusedw_eclk[ch]),
         .reqfifo_full_eclk              (reqfifo_full_eclk[ch]),
         .reqfifo_empty_eclk             (reqfifo_empty_eclk[ch]),
         .reqfifo_fill_level_eclk        (reqfifo_fill_level_eclk[ch]),

         .rspfifo_data_in_mclk           (rspfifo_data_in_mclk[ch]),
         .rspfifo_data_out_eclk          (rspfifo_data_out_eclk[ch]),
         .rspfifo_wen_mclk               (rspfifo_wen_mclk[ch]),
         .rspfifo_ren_eclk               (rspfifo_ren_eclk[ch]),
         .rspfifo_full_mclk              (rspfifo_full_mclk[ch]),
         .rspfifo_empty_eclk             (rspfifo_empty_eclk[ch]),

         .emif_usr_reset_n_reg           (emif_usr_reset_n_reg[ch])
      );

      // Request FIFO
      reqfifo reqfifo_inst (
         .data    (reqfifo_data_in_eclk[ch]),
         .wrreq   (reqfifo_wen_eclk[ch]),
         .rdreq   (reqfifo_ren_mclk[ch]),
         .wrclk   (eclk),
         .rdclk   (emif_usr_clk[ch]),
         .aclr    (~reset_n_eclk),
         .q       (reqfifo_data_out_mclk[ch]),
         .wrusedw (reqfifo_wrusedw_eclk[ch]),
         .rdempty (reqfifo_empty_mclk[ch]),
         .wrfull  (reqfifo_full_eclk[ch]),
         .wrempty (reqfifo_empty_eclk[ch])
      );

      // Response FIFO
      rspfifo rspfifo_inst (
         .data    (rspfifo_data_in_mclk[ch]),
         .wrreq   (rspfifo_wen_mclk[ch]),
         .rdreq   (rspfifo_ren_eclk[ch]),
         .wrclk   (emif_usr_clk[ch]),
         .rdclk   (eclk),
         .aclr    (~reset_n_eclk),
         .q       (rspfifo_data_out_eclk[ch]),
         .rdusedw (rspfifo_fill_level_eclk[ch]),
         .rdfull  (rspfifo_full_eclk[ch]),
         .rdempty (rspfifo_empty_eclk[ch]),
         .wrfull  (rspfifo_full_mclk[ch])
      );

      // Direct connection to EMIF (no ECC encoding/decoding)
      always_comb begin
         emif_amm_read[ch]       = mem_read_rmw_mclk[ch];
         emif_amm_write[ch]      = mem_write_rmw_mclk[ch];
         emif_amm_address[ch]    = mem_address_rmw_mclk[ch];
         emif_amm_byteenable[ch] = '1;  // All bytes enabled
         emif_amm_burstcount[ch] = {{EMIF_AMM_BURST_WIDTH-1{1'b0}}, 1'b1};

         // Write data - direct 512-bit passthrough (no ECC encoding)
         emif_amm_writedata[ch][MC_HA_DP_DATA_WIDTH-1:0] = mem_writedata_rmw_mclk[ch];

         // Read data - direct 512-bit passthrough (no ECC decoding)
         mem_ready_rmw_mclk[ch]           = emif_amm_ready[ch];
         mem_readdata_rmw_mclk[ch]        = emif_amm_readdata[ch][MC_HA_DP_DATA_WIDTH-1:0];
         mem_read_poison_rmw_mclk[ch]     = 1'b0;  // No poison without ECC
         mem_readdatavalid_rmw_mclk[ch]   = emif_amm_readdatavalid[ch];
      end

   end // GEN_CHANNEL
   endgenerate

   // ============================================================
   // EMIF instantiation (x64 non-ECC)
   // This uses the regenerated emif_x64 IP
   // ============================================================
   generate
   for (genvar ch = 0; ch < MC_CHANNEL; ch++) begin : GEN_EMIF

      emif_x64 emif_inst (
         .oct_rzqin         (mem_oct_rzqin[ch]),
         .mem_ck            (mem_ck[ch]),
         .mem_ck_n          (mem_ck_n[ch]),
         .mem_a             (mem_a[ch]),
         .mem_act_n         (mem_act_n[ch]),
         .mem_ba            (mem_ba[ch]),
         .mem_bg            (mem_bg[ch]),
         .mem_cke           (mem_cke[ch]),
         .mem_cs_n          (mem_cs_n[ch]),
         .mem_odt           (mem_odt[ch]),
         .mem_reset_n       (mem_reset_n[ch]),
         .mem_par           (mem_par[ch]),
         .mem_alert_n       (mem_alert_n[ch]),
         .mem_dqs           (mem_dqs[ch]),
         .mem_dqs_n         (mem_dqs_n[ch]),
         .mem_dq            (mem_dq[ch]),
         .mem_dbi_n         (mem_dbi_n[ch]),

         .pll_ref_clk       (mem_refclk[ch]),
         .pll_ref_clk_out   (pll_ref_clk_out[ch]),
         .pll_locked        (pll_locked[ch]),

         .local_reset_req   (1'b0),
         .local_reset_done  (local_reset_done[ch]),
         .local_cal_success (local_cal_success[ch]),
         .local_cal_fail    (local_cal_fail[ch]),

         .emif_usr_reset_n  (emif_usr_reset_n[ch]),
         .emif_usr_clk      (emif_usr_clk[ch]),

         .amm_read_0        (emif_amm_read[ch]),
         .amm_write_0       (emif_amm_write[ch]),
         .amm_address_0     (emif_amm_address[ch]),
         .amm_writedata_0   (emif_amm_writedata[ch]),
         .amm_burstcount_0  (emif_amm_burstcount[ch]),
         .amm_byteenable_0  (emif_amm_byteenable[ch]),
         .amm_ready_0       (emif_amm_ready[ch]),
         .amm_readdata_0    (emif_amm_readdata[ch]),
         .amm_readdatavalid_0 (emif_amm_readdatavalid[ch]),

         .calbus_read       (calbus_read[ch]),
         .calbus_write      (calbus_write[ch]),
         .calbus_address    (calbus_address[ch]),
         .calbus_wdata      (calbus_wdata[ch]),
         .calbus_clk        (calbus_clk),
         .calbus_rdata      (calbus_rdata[ch]),
         .calbus_seq_param_tbl (calbus_seq_param_tbl[ch])
      );

   end // GEN_EMIF
   endgenerate

   // ============================================================
   // Calibration IP for two channels
   // ============================================================
   emif_cal_two_ch emif_cal_inst (
      .calbus_clk             (calbus_clk),

      .calbus_read_0          (calbus_read[0]),
      .calbus_write_0         (calbus_write[0]),
      .calbus_address_0       (calbus_address[0]),
      .calbus_wdata_0         (calbus_wdata[0]),
      .calbus_rdata_0         (calbus_rdata[0]),
      .calbus_seq_param_tbl_0 (calbus_seq_param_tbl[0]),

      .calbus_read_1          (calbus_read[1]),
      .calbus_write_1         (calbus_write[1]),
      .calbus_address_1       (calbus_address[1]),
      .calbus_wdata_1         (calbus_wdata[1]),
      .calbus_rdata_1         (calbus_rdata[1]),
      .calbus_seq_param_tbl_1 (calbus_seq_param_tbl[1])
   );

endmodule
