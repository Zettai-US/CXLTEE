// rv64_cxl_fpga_top.sv - Full CXL FPGA Integration
// Architecture: DigitalTop (Rocket+L2) -> AXI4 Width Conv -> Intel R-Tile CXL IP
//
// This module integrates our RocketChip with Intel CXL R-Tile IP.
// All 512-bit AXI buses are INTERNAL - only ~100 pins exposed externally.

`include "cxl_ed_defines.svh.iv"

// Internal selector only: the two trusted owners are independently selectable.
`ifdef CXLTEE_NATIVE_BOARD_SIM
 `define CXLTEE_NATIVE_HDM0
`elsif CXLTEE_NATIVE_BOARD_MMIO
 `define CXLTEE_NATIVE_HDM0
`endif

module rv64_cxl_fpga_top #(
`ifdef ENABLE_1_SLICE
    parameter integer DDR_CHANNELS = 1
`else
    parameter integer DDR_CHANNELS = 2
`endif
) (
    // ========================================================================
    // External clocks and resets (minimal external pins)
    // ========================================================================
    input  logic        refclk0,           // 100 MHz reference clock
    input  logic        refclk1,           // 100 MHz reference clock
    input  logic        refclk4,           // 156.25 MHz reference clock
    input  logic        resetn,            // PCIe PERST# (matches ia780i_pinout.tcl PIN_L31)

`ifdef CXLTEE_NATIVE_BOARD_SIM
    // Simulation-only trusted firmware MMIO owner. Never a host BAR interface.
    input logic native_sim_cfg_write, native_sim_cfg_read,
    input logic [11:0] native_sim_cfg_address,
    input logic [31:0] native_sim_cfg_writedata,
    input logic [3:0] native_sim_cfg_byteenable,
    output logic native_sim_cfg_ready,
    output logic [31:0] native_sim_cfg_readdata,
    output logic native_sim_publication_valid,
    output logic [63:0] native_sim_publication_reservation_id,
    output logic native_sim_quarantined,
`endif

    // ========================================================================
    // CXL Physical Interface (PCIe/CXL lanes - 16 differential pairs)
    // ========================================================================
    input  logic [15:0] cxl_rx_n,          // CXL RX negative
    input  logic [15:0] cxl_rx_p,          // CXL RX positive
    output logic [15:0] cxl_tx_n,          // CXL TX negative
    output logic [15:0] cxl_tx_p,          // CXL TX positive

    // ========================================================================
    // DDR4 Interface (IA-780i, 2 channels — matches ia780i_pinout.tcl)
    // ========================================================================
    input  [DDR_CHANNELS-1:0]        mem_refclk, // EMIF PLL reference clock
    output [DDR_CHANNELS-1:0][0:0]   mem_ck,     // DDR4 differential clock
    output [DDR_CHANNELS-1:0][0:0]   mem_ck_n,
    output [DDR_CHANNELS-1:0][16:0]  mem_a,      // Address
    output [DDR_CHANNELS-1:0]        mem_act_n,  // Activate
    output [DDR_CHANNELS-1:0][1:0]   mem_ba,     // Bank address
    output [DDR_CHANNELS-1:0][1:0]   mem_bg,     // Bank group
    output [DDR_CHANNELS-1:0][0:0]   mem_cke,    // Clock enable
    output [DDR_CHANNELS-1:0][0:0]   mem_cs_n,   // Chip select
    output [DDR_CHANNELS-1:0][0:0]   mem_odt,    // On-die termination
    output [DDR_CHANNELS-1:0]        mem_reset_n,// DDR4 reset (not PERST#)
    output [DDR_CHANNELS-1:0]        mem_par,    // Parity
    input  [DDR_CHANNELS-1:0]        mem_alert_n,
    input  [DDR_CHANNELS-1:0]        mem_oct_rzqin,
    inout  [DDR_CHANNELS-1:0][ddr_mc_top_common_pkg::MCTOP_MC_HA_DDR4_DQ_WIDTH-1:0]  mem_dq,
    inout  [DDR_CHANNELS-1:0][ddr_mc_top_common_pkg::MCTOP_MC_HA_DDR4_DQS_WIDTH-1:0] mem_dqs,
    inout  [DDR_CHANNELS-1:0][ddr_mc_top_common_pkg::MCTOP_MC_HA_DDR4_DQS_WIDTH-1:0] mem_dqs_n,
    inout  [DDR_CHANNELS-1:0][ddr_mc_top_common_pkg::MCTOP_MC_HA_DDR4_DBI_WIDTH-1:0] mem_dbi_n,

    // ========================================================================
    // TEE Key Status (key loaded internally by Rocket firmware via MMIO)
    // ========================================================================
    output logic         tee_key_ready,    // Ready to accept key

    // ========================================================================
    // Status outputs
    // ========================================================================
    output logic        pll_lock_o,        // PLL locked indicator
    output logic        cxl_warm_rst_n,    // CXL warm reset
    output logic        cxl_cold_rst_n,    // CXL cold reset
    output logic [31:0] heartbeat,         // Transaction counter
    output logic        rocket_active,     // RocketChip activity indicator
    output logic        debug_dmactive,    // Debug module active
    output logic        crypto_ready,      // Crypto engine initialized
    output logic        crypto_error,      // Authentication failure detected

    // ========================================================================
    // PIPE PHY Interface (virtual pins — required by R-Tile for link training)
    // ========================================================================
    output logic        phy_sys_ial_0__pipe_Reset_l,
    output logic        phy_sys_ial_1__pipe_Reset_l,
    output logic        phy_sys_ial_2__pipe_Reset_l,
    output logic        phy_sys_ial_3__pipe_Reset_l,
    output logic        phy_sys_ial_4__pipe_Reset_l,
    output logic        phy_sys_ial_5__pipe_Reset_l,
    output logic        phy_sys_ial_6__pipe_Reset_l,
    output logic        phy_sys_ial_7__pipe_Reset_l,
    output logic        phy_sys_ial_8__pipe_Reset_l,
    output logic        phy_sys_ial_9__pipe_Reset_l,
    output logic        phy_sys_ial_10__pipe_Reset_l,
    output logic        phy_sys_ial_11__pipe_Reset_l,
    output logic        phy_sys_ial_12__pipe_Reset_l,
    output logic        phy_sys_ial_13__pipe_Reset_l,
    output logic        phy_sys_ial_14__pipe_Reset_l,
    output logic        phy_sys_ial_15__pipe_Reset_l,
    output logic        o_phy_0_pipe_TxDataValid,
    output logic [39:0] o_phy_0_pipe_TxData,
    output logic        o_phy_0_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_0_pipe_TxElecIdle,
    output logic [3:0]  o_phy_0_pipe_PowerDown,
    output logic [2:0]  o_phy_0_pipe_Rate,
    output logic        o_phy_0_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_0_pipe_PCLKRate,
    output logic [1:0]  o_phy_0_pipe_Width,
    output logic        o_phy_0_pipe_PCLK,
    output logic        o_phy_0_pipe_rxelecidle_disable,
    output logic        o_phy_0_pipe_txcmnmode_disable,
    output logic        o_phy_0_pipe_srisenable,
    output logic        o_phy_0_pipe_RxStandby,
    output logic        o_phy_0_pipe_RxTermination,
    output logic [1:0]  o_phy_0_pipe_RxWidth,
    output logic [7:0]  o_phy_0_pipe_M2P_MessageBus,
    output logic        o_phy_0_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_0_pipe_rxbitslip_va,
    input  logic        i_phy_0_pipe_RxClk,
    input  logic        i_phy_0_pipe_RxValid,
    input  logic [39:0] i_phy_0_pipe_RxData,
    input  logic        i_phy_0_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_0_pipe_RxStatus,
    input  logic        i_phy_0_pipe_RxStandbyStatus,
    input  logic        i_phy_0_pipe_PhyStatus,
    input  logic        i_phy_0_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_0_pipe_P2M_MessageBus,
    input  logic        i_phy_0_pipe_RxBitSlip_Ack,
    output logic        o_phy_1_pipe_TxDataValid,
    output logic [39:0] o_phy_1_pipe_TxData,
    output logic        o_phy_1_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_1_pipe_TxElecIdle,
    output logic [3:0]  o_phy_1_pipe_PowerDown,
    output logic [2:0]  o_phy_1_pipe_Rate,
    output logic        o_phy_1_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_1_pipe_PCLKRate,
    output logic [1:0]  o_phy_1_pipe_Width,
    output logic        o_phy_1_pipe_PCLK,
    output logic        o_phy_1_pipe_rxelecidle_disable,
    output logic        o_phy_1_pipe_txcmnmode_disable,
    output logic        o_phy_1_pipe_srisenable,
    output logic        o_phy_1_pipe_RxStandby,
    output logic        o_phy_1_pipe_RxTermination,
    output logic [1:0]  o_phy_1_pipe_RxWidth,
    output logic [7:0]  o_phy_1_pipe_M2P_MessageBus,
    output logic        o_phy_1_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_1_pipe_rxbitslip_va,
    input  logic        i_phy_1_pipe_RxClk,
    input  logic        i_phy_1_pipe_RxValid,
    input  logic [39:0] i_phy_1_pipe_RxData,
    input  logic        i_phy_1_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_1_pipe_RxStatus,
    input  logic        i_phy_1_pipe_RxStandbyStatus,
    input  logic        i_phy_1_pipe_PhyStatus,
    input  logic        i_phy_1_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_1_pipe_P2M_MessageBus,
    input  logic        i_phy_1_pipe_RxBitSlip_Ack,
    output logic        o_phy_2_pipe_TxDataValid,
    output logic [39:0] o_phy_2_pipe_TxData,
    output logic        o_phy_2_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_2_pipe_TxElecIdle,
    output logic [3:0]  o_phy_2_pipe_PowerDown,
    output logic [2:0]  o_phy_2_pipe_Rate,
    output logic        o_phy_2_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_2_pipe_PCLKRate,
    output logic [1:0]  o_phy_2_pipe_Width,
    output logic        o_phy_2_pipe_PCLK,
    output logic        o_phy_2_pipe_rxelecidle_disable,
    output logic        o_phy_2_pipe_txcmnmode_disable,
    output logic        o_phy_2_pipe_srisenable,
    output logic        o_phy_2_pipe_RxStandby,
    output logic        o_phy_2_pipe_RxTermination,
    output logic [1:0]  o_phy_2_pipe_RxWidth,
    output logic [7:0]  o_phy_2_pipe_M2P_MessageBus,
    output logic        o_phy_2_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_2_pipe_rxbitslip_va,
    input  logic        i_phy_2_pipe_RxClk,
    input  logic        i_phy_2_pipe_RxValid,
    input  logic [39:0] i_phy_2_pipe_RxData,
    input  logic        i_phy_2_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_2_pipe_RxStatus,
    input  logic        i_phy_2_pipe_RxStandbyStatus,
    input  logic        i_phy_2_pipe_PhyStatus,
    input  logic        i_phy_2_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_2_pipe_P2M_MessageBus,
    input  logic        i_phy_2_pipe_RxBitSlip_Ack,
    output logic        o_phy_3_pipe_TxDataValid,
    output logic [39:0] o_phy_3_pipe_TxData,
    output logic        o_phy_3_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_3_pipe_TxElecIdle,
    output logic [3:0]  o_phy_3_pipe_PowerDown,
    output logic [2:0]  o_phy_3_pipe_Rate,
    output logic        o_phy_3_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_3_pipe_PCLKRate,
    output logic [1:0]  o_phy_3_pipe_Width,
    output logic        o_phy_3_pipe_PCLK,
    output logic        o_phy_3_pipe_rxelecidle_disable,
    output logic        o_phy_3_pipe_txcmnmode_disable,
    output logic        o_phy_3_pipe_srisenable,
    output logic        o_phy_3_pipe_RxStandby,
    output logic        o_phy_3_pipe_RxTermination,
    output logic [1:0]  o_phy_3_pipe_RxWidth,
    output logic [7:0]  o_phy_3_pipe_M2P_MessageBus,
    output logic        o_phy_3_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_3_pipe_rxbitslip_va,
    input  logic        i_phy_3_pipe_RxClk,
    input  logic        i_phy_3_pipe_RxValid,
    input  logic [39:0] i_phy_3_pipe_RxData,
    input  logic        i_phy_3_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_3_pipe_RxStatus,
    input  logic        i_phy_3_pipe_RxStandbyStatus,
    input  logic        i_phy_3_pipe_PhyStatus,
    input  logic        i_phy_3_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_3_pipe_P2M_MessageBus,
    input  logic        i_phy_3_pipe_RxBitSlip_Ack,
    output logic        o_phy_4_pipe_TxDataValid,
    output logic [39:0] o_phy_4_pipe_TxData,
    output logic        o_phy_4_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_4_pipe_TxElecIdle,
    output logic [3:0]  o_phy_4_pipe_PowerDown,
    output logic [2:0]  o_phy_4_pipe_Rate,
    output logic        o_phy_4_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_4_pipe_PCLKRate,
    output logic [1:0]  o_phy_4_pipe_Width,
    output logic        o_phy_4_pipe_PCLK,
    output logic        o_phy_4_pipe_rxelecidle_disable,
    output logic        o_phy_4_pipe_txcmnmode_disable,
    output logic        o_phy_4_pipe_srisenable,
    output logic        o_phy_4_pipe_RxStandby,
    output logic        o_phy_4_pipe_RxTermination,
    output logic [1:0]  o_phy_4_pipe_RxWidth,
    output logic [7:0]  o_phy_4_pipe_M2P_MessageBus,
    output logic        o_phy_4_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_4_pipe_rxbitslip_va,
    input  logic        i_phy_4_pipe_RxClk,
    input  logic        i_phy_4_pipe_RxValid,
    input  logic [39:0] i_phy_4_pipe_RxData,
    input  logic        i_phy_4_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_4_pipe_RxStatus,
    input  logic        i_phy_4_pipe_RxStandbyStatus,
    input  logic        i_phy_4_pipe_PhyStatus,
    input  logic        i_phy_4_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_4_pipe_P2M_MessageBus,
    input  logic        i_phy_4_pipe_RxBitSlip_Ack,
    output logic        o_phy_5_pipe_TxDataValid,
    output logic [39:0] o_phy_5_pipe_TxData,
    output logic        o_phy_5_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_5_pipe_TxElecIdle,
    output logic [3:0]  o_phy_5_pipe_PowerDown,
    output logic [2:0]  o_phy_5_pipe_Rate,
    output logic        o_phy_5_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_5_pipe_PCLKRate,
    output logic [1:0]  o_phy_5_pipe_Width,
    output logic        o_phy_5_pipe_PCLK,
    output logic        o_phy_5_pipe_rxelecidle_disable,
    output logic        o_phy_5_pipe_txcmnmode_disable,
    output logic        o_phy_5_pipe_srisenable,
    output logic        o_phy_5_pipe_RxStandby,
    output logic        o_phy_5_pipe_RxTermination,
    output logic [1:0]  o_phy_5_pipe_RxWidth,
    output logic [7:0]  o_phy_5_pipe_M2P_MessageBus,
    output logic        o_phy_5_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_5_pipe_rxbitslip_va,
    input  logic        i_phy_5_pipe_RxClk,
    input  logic        i_phy_5_pipe_RxValid,
    input  logic [39:0] i_phy_5_pipe_RxData,
    input  logic        i_phy_5_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_5_pipe_RxStatus,
    input  logic        i_phy_5_pipe_RxStandbyStatus,
    input  logic        i_phy_5_pipe_PhyStatus,
    input  logic        i_phy_5_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_5_pipe_P2M_MessageBus,
    input  logic        i_phy_5_pipe_RxBitSlip_Ack,
    output logic        o_phy_6_pipe_TxDataValid,
    output logic [39:0] o_phy_6_pipe_TxData,
    output logic        o_phy_6_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_6_pipe_TxElecIdle,
    output logic [3:0]  o_phy_6_pipe_PowerDown,
    output logic [2:0]  o_phy_6_pipe_Rate,
    output logic        o_phy_6_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_6_pipe_PCLKRate,
    output logic [1:0]  o_phy_6_pipe_Width,
    output logic        o_phy_6_pipe_PCLK,
    output logic        o_phy_6_pipe_rxelecidle_disable,
    output logic        o_phy_6_pipe_txcmnmode_disable,
    output logic        o_phy_6_pipe_srisenable,
    output logic        o_phy_6_pipe_RxStandby,
    output logic        o_phy_6_pipe_RxTermination,
    output logic [1:0]  o_phy_6_pipe_RxWidth,
    output logic [7:0]  o_phy_6_pipe_M2P_MessageBus,
    output logic        o_phy_6_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_6_pipe_rxbitslip_va,
    input  logic        i_phy_6_pipe_RxClk,
    input  logic        i_phy_6_pipe_RxValid,
    input  logic [39:0] i_phy_6_pipe_RxData,
    input  logic        i_phy_6_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_6_pipe_RxStatus,
    input  logic        i_phy_6_pipe_RxStandbyStatus,
    input  logic        i_phy_6_pipe_PhyStatus,
    input  logic        i_phy_6_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_6_pipe_P2M_MessageBus,
    input  logic        i_phy_6_pipe_RxBitSlip_Ack,
    output logic        o_phy_7_pipe_TxDataValid,
    output logic [39:0] o_phy_7_pipe_TxData,
    output logic        o_phy_7_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_7_pipe_TxElecIdle,
    output logic [3:0]  o_phy_7_pipe_PowerDown,
    output logic [2:0]  o_phy_7_pipe_Rate,
    output logic        o_phy_7_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_7_pipe_PCLKRate,
    output logic [1:0]  o_phy_7_pipe_Width,
    output logic        o_phy_7_pipe_PCLK,
    output logic        o_phy_7_pipe_rxelecidle_disable,
    output logic        o_phy_7_pipe_txcmnmode_disable,
    output logic        o_phy_7_pipe_srisenable,
    output logic        o_phy_7_pipe_RxStandby,
    output logic        o_phy_7_pipe_RxTermination,
    output logic [1:0]  o_phy_7_pipe_RxWidth,
    output logic [7:0]  o_phy_7_pipe_M2P_MessageBus,
    output logic        o_phy_7_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_7_pipe_rxbitslip_va,
    input  logic        i_phy_7_pipe_RxClk,
    input  logic        i_phy_7_pipe_RxValid,
    input  logic [39:0] i_phy_7_pipe_RxData,
    input  logic        i_phy_7_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_7_pipe_RxStatus,
    input  logic        i_phy_7_pipe_RxStandbyStatus,
    input  logic        i_phy_7_pipe_PhyStatus,
    input  logic        i_phy_7_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_7_pipe_P2M_MessageBus,
    input  logic        i_phy_7_pipe_RxBitSlip_Ack,
    output logic        o_phy_8_pipe_TxDataValid,
    output logic [39:0] o_phy_8_pipe_TxData,
    output logic        o_phy_8_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_8_pipe_TxElecIdle,
    output logic [3:0]  o_phy_8_pipe_PowerDown,
    output logic [2:0]  o_phy_8_pipe_Rate,
    output logic        o_phy_8_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_8_pipe_PCLKRate,
    output logic [1:0]  o_phy_8_pipe_Width,
    output logic        o_phy_8_pipe_PCLK,
    output logic        o_phy_8_pipe_rxelecidle_disable,
    output logic        o_phy_8_pipe_txcmnmode_disable,
    output logic        o_phy_8_pipe_srisenable,
    output logic        o_phy_8_pipe_RxStandby,
    output logic        o_phy_8_pipe_RxTermination,
    output logic [1:0]  o_phy_8_pipe_RxWidth,
    output logic [7:0]  o_phy_8_pipe_M2P_MessageBus,
    output logic        o_phy_8_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_8_pipe_rxbitslip_va,
    input  logic        i_phy_8_pipe_RxClk,
    input  logic        i_phy_8_pipe_RxValid,
    input  logic [39:0] i_phy_8_pipe_RxData,
    input  logic        i_phy_8_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_8_pipe_RxStatus,
    input  logic        i_phy_8_pipe_RxStandbyStatus,
    input  logic        i_phy_8_pipe_PhyStatus,
    input  logic        i_phy_8_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_8_pipe_P2M_MessageBus,
    input  logic        i_phy_8_pipe_RxBitSlip_Ack,
    output logic        o_phy_9_pipe_TxDataValid,
    output logic [39:0] o_phy_9_pipe_TxData,
    output logic        o_phy_9_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_9_pipe_TxElecIdle,
    output logic [3:0]  o_phy_9_pipe_PowerDown,
    output logic [2:0]  o_phy_9_pipe_Rate,
    output logic        o_phy_9_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_9_pipe_PCLKRate,
    output logic [1:0]  o_phy_9_pipe_Width,
    output logic        o_phy_9_pipe_PCLK,
    output logic        o_phy_9_pipe_rxelecidle_disable,
    output logic        o_phy_9_pipe_txcmnmode_disable,
    output logic        o_phy_9_pipe_srisenable,
    output logic        o_phy_9_pipe_RxStandby,
    output logic        o_phy_9_pipe_RxTermination,
    output logic [1:0]  o_phy_9_pipe_RxWidth,
    output logic [7:0]  o_phy_9_pipe_M2P_MessageBus,
    output logic        o_phy_9_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_9_pipe_rxbitslip_va,
    input  logic        i_phy_9_pipe_RxClk,
    input  logic        i_phy_9_pipe_RxValid,
    input  logic [39:0] i_phy_9_pipe_RxData,
    input  logic        i_phy_9_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_9_pipe_RxStatus,
    input  logic        i_phy_9_pipe_RxStandbyStatus,
    input  logic        i_phy_9_pipe_PhyStatus,
    input  logic        i_phy_9_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_9_pipe_P2M_MessageBus,
    input  logic        i_phy_9_pipe_RxBitSlip_Ack,
    output logic        o_phy_10_pipe_TxDataValid,
    output logic [39:0] o_phy_10_pipe_TxData,
    output logic        o_phy_10_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_10_pipe_TxElecIdle,
    output logic [3:0]  o_phy_10_pipe_PowerDown,
    output logic [2:0]  o_phy_10_pipe_Rate,
    output logic        o_phy_10_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_10_pipe_PCLKRate,
    output logic [1:0]  o_phy_10_pipe_Width,
    output logic        o_phy_10_pipe_PCLK,
    output logic        o_phy_10_pipe_rxelecidle_disable,
    output logic        o_phy_10_pipe_txcmnmode_disable,
    output logic        o_phy_10_pipe_srisenable,
    output logic        o_phy_10_pipe_RxStandby,
    output logic        o_phy_10_pipe_RxTermination,
    output logic [1:0]  o_phy_10_pipe_RxWidth,
    output logic [7:0]  o_phy_10_pipe_M2P_MessageBus,
    output logic        o_phy_10_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_10_pipe_rxbitslip_va,
    input  logic        i_phy_10_pipe_RxClk,
    input  logic        i_phy_10_pipe_RxValid,
    input  logic [39:0] i_phy_10_pipe_RxData,
    input  logic        i_phy_10_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_10_pipe_RxStatus,
    input  logic        i_phy_10_pipe_RxStandbyStatus,
    input  logic        i_phy_10_pipe_PhyStatus,
    input  logic        i_phy_10_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_10_pipe_P2M_MessageBus,
    input  logic        i_phy_10_pipe_RxBitSlip_Ack,
    output logic        o_phy_11_pipe_TxDataValid,
    output logic [39:0] o_phy_11_pipe_TxData,
    output logic        o_phy_11_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_11_pipe_TxElecIdle,
    output logic [3:0]  o_phy_11_pipe_PowerDown,
    output logic [2:0]  o_phy_11_pipe_Rate,
    output logic        o_phy_11_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_11_pipe_PCLKRate,
    output logic [1:0]  o_phy_11_pipe_Width,
    output logic        o_phy_11_pipe_PCLK,
    output logic        o_phy_11_pipe_rxelecidle_disable,
    output logic        o_phy_11_pipe_txcmnmode_disable,
    output logic        o_phy_11_pipe_srisenable,
    output logic        o_phy_11_pipe_RxStandby,
    output logic        o_phy_11_pipe_RxTermination,
    output logic [1:0]  o_phy_11_pipe_RxWidth,
    output logic [7:0]  o_phy_11_pipe_M2P_MessageBus,
    output logic        o_phy_11_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_11_pipe_rxbitslip_va,
    input  logic        i_phy_11_pipe_RxClk,
    input  logic        i_phy_11_pipe_RxValid,
    input  logic [39:0] i_phy_11_pipe_RxData,
    input  logic        i_phy_11_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_11_pipe_RxStatus,
    input  logic        i_phy_11_pipe_RxStandbyStatus,
    input  logic        i_phy_11_pipe_PhyStatus,
    input  logic        i_phy_11_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_11_pipe_P2M_MessageBus,
    input  logic        i_phy_11_pipe_RxBitSlip_Ack,
    output logic        o_phy_12_pipe_TxDataValid,
    output logic [39:0] o_phy_12_pipe_TxData,
    output logic        o_phy_12_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_12_pipe_TxElecIdle,
    output logic [3:0]  o_phy_12_pipe_PowerDown,
    output logic [2:0]  o_phy_12_pipe_Rate,
    output logic        o_phy_12_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_12_pipe_PCLKRate,
    output logic [1:0]  o_phy_12_pipe_Width,
    output logic        o_phy_12_pipe_PCLK,
    output logic        o_phy_12_pipe_rxelecidle_disable,
    output logic        o_phy_12_pipe_txcmnmode_disable,
    output logic        o_phy_12_pipe_srisenable,
    output logic        o_phy_12_pipe_RxStandby,
    output logic        o_phy_12_pipe_RxTermination,
    output logic [1:0]  o_phy_12_pipe_RxWidth,
    output logic [7:0]  o_phy_12_pipe_M2P_MessageBus,
    output logic        o_phy_12_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_12_pipe_rxbitslip_va,
    input  logic        i_phy_12_pipe_RxClk,
    input  logic        i_phy_12_pipe_RxValid,
    input  logic [39:0] i_phy_12_pipe_RxData,
    input  logic        i_phy_12_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_12_pipe_RxStatus,
    input  logic        i_phy_12_pipe_RxStandbyStatus,
    input  logic        i_phy_12_pipe_PhyStatus,
    input  logic        i_phy_12_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_12_pipe_P2M_MessageBus,
    input  logic        i_phy_12_pipe_RxBitSlip_Ack,
    output logic        o_phy_13_pipe_TxDataValid,
    output logic [39:0] o_phy_13_pipe_TxData,
    output logic        o_phy_13_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_13_pipe_TxElecIdle,
    output logic [3:0]  o_phy_13_pipe_PowerDown,
    output logic [2:0]  o_phy_13_pipe_Rate,
    output logic        o_phy_13_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_13_pipe_PCLKRate,
    output logic [1:0]  o_phy_13_pipe_Width,
    output logic        o_phy_13_pipe_PCLK,
    output logic        o_phy_13_pipe_rxelecidle_disable,
    output logic        o_phy_13_pipe_txcmnmode_disable,
    output logic        o_phy_13_pipe_srisenable,
    output logic        o_phy_13_pipe_RxStandby,
    output logic        o_phy_13_pipe_RxTermination,
    output logic [1:0]  o_phy_13_pipe_RxWidth,
    output logic [7:0]  o_phy_13_pipe_M2P_MessageBus,
    output logic        o_phy_13_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_13_pipe_rxbitslip_va,
    input  logic        i_phy_13_pipe_RxClk,
    input  logic        i_phy_13_pipe_RxValid,
    input  logic [39:0] i_phy_13_pipe_RxData,
    input  logic        i_phy_13_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_13_pipe_RxStatus,
    input  logic        i_phy_13_pipe_RxStandbyStatus,
    input  logic        i_phy_13_pipe_PhyStatus,
    input  logic        i_phy_13_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_13_pipe_P2M_MessageBus,
    input  logic        i_phy_13_pipe_RxBitSlip_Ack,
    output logic        o_phy_14_pipe_TxDataValid,
    output logic [39:0] o_phy_14_pipe_TxData,
    output logic        o_phy_14_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_14_pipe_TxElecIdle,
    output logic [3:0]  o_phy_14_pipe_PowerDown,
    output logic [2:0]  o_phy_14_pipe_Rate,
    output logic        o_phy_14_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_14_pipe_PCLKRate,
    output logic [1:0]  o_phy_14_pipe_Width,
    output logic        o_phy_14_pipe_PCLK,
    output logic        o_phy_14_pipe_rxelecidle_disable,
    output logic        o_phy_14_pipe_txcmnmode_disable,
    output logic        o_phy_14_pipe_srisenable,
    output logic        o_phy_14_pipe_RxStandby,
    output logic        o_phy_14_pipe_RxTermination,
    output logic [1:0]  o_phy_14_pipe_RxWidth,
    output logic [7:0]  o_phy_14_pipe_M2P_MessageBus,
    output logic        o_phy_14_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_14_pipe_rxbitslip_va,
    input  logic        i_phy_14_pipe_RxClk,
    input  logic        i_phy_14_pipe_RxValid,
    input  logic [39:0] i_phy_14_pipe_RxData,
    input  logic        i_phy_14_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_14_pipe_RxStatus,
    input  logic        i_phy_14_pipe_RxStandbyStatus,
    input  logic        i_phy_14_pipe_PhyStatus,
    input  logic        i_phy_14_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_14_pipe_P2M_MessageBus,
    input  logic        i_phy_14_pipe_RxBitSlip_Ack,
    output logic        o_phy_15_pipe_TxDataValid,
    output logic [39:0] o_phy_15_pipe_TxData,
    output logic        o_phy_15_pipe_TxDetRxLpbk,
    output logic [3:0]  o_phy_15_pipe_TxElecIdle,
    output logic [3:0]  o_phy_15_pipe_PowerDown,
    output logic [2:0]  o_phy_15_pipe_Rate,
    output logic        o_phy_15_pipe_PclkChangeAck,
    output logic [2:0]  o_phy_15_pipe_PCLKRate,
    output logic [1:0]  o_phy_15_pipe_Width,
    output logic        o_phy_15_pipe_PCLK,
    output logic        o_phy_15_pipe_rxelecidle_disable,
    output logic        o_phy_15_pipe_txcmnmode_disable,
    output logic        o_phy_15_pipe_srisenable,
    output logic        o_phy_15_pipe_RxStandby,
    output logic        o_phy_15_pipe_RxTermination,
    output logic [1:0]  o_phy_15_pipe_RxWidth,
    output logic [7:0]  o_phy_15_pipe_M2P_MessageBus,
    output logic        o_phy_15_pipe_rxbitslip_req,
    output logic [4:0]  o_phy_15_pipe_rxbitslip_va,
    input  logic        i_phy_15_pipe_RxClk,
    input  logic        i_phy_15_pipe_RxValid,
    input  logic [39:0] i_phy_15_pipe_RxData,
    input  logic        i_phy_15_pipe_RxElecIdle,
    input  logic [2:0]  i_phy_15_pipe_RxStatus,
    input  logic        i_phy_15_pipe_RxStandbyStatus,
    input  logic        i_phy_15_pipe_PhyStatus,
    input  logic        i_phy_15_pipe_PclkChangeOk,
    input  logic [7:0]  i_phy_15_pipe_P2M_MessageBus,
    input  logic        i_phy_15_pipe_RxBitSlip_Ack,

    // BMC interface present (active low). Drive high to indicate this design
    // does not connect to the IA-780i BMC, so the BMC keeps its FPGA-facing
    // SPI/IRQ pins tri-stated. Pin K18 per BittWare IA-780i bbrev1 pinout.
    // Reference: Altera/BittWare R-Tile AVST IP User Guide (doc 683501).
    output logic        bmc_if_present_n
);

    // ========================================================================
    // Internal Signals (512-bit wide - NO external pins!)
    // ========================================================================

    // Disable BMC interface — no BMC-facing logic in this design.
    assign bmc_if_present_n = 1'b1;

    // Clocks from CXL IP
    logic ip2hdm_clk;
    logic ip2hdm_reset_n;
    wire nInit_done;

    // ==========================================================================
    // ed_top_wrapper_typ2_inst <-> u_cxl_ip bridge signals
    // Names match firesim_qts canonical instantiation (ip2uio_*/uio2ip_*).
    // Widths cross-checked against ed_top_wrapper_typ2.sv module declaration.
    // ==========================================================================

    // --- AVST RX (R-Tile -> wrapper) ---
    // 1-bit control signals, all 4 segments
    logic         ip2uio_rx_st0_eop,   ip2uio_rx_st1_eop,   ip2uio_rx_st2_eop,   ip2uio_rx_st3_eop;
    logic         ip2uio_rx_st0_sop,   ip2uio_rx_st1_sop,   ip2uio_rx_st2_sop,   ip2uio_rx_st3_sop;
    logic         ip2uio_rx_st0_hvalid, ip2uio_rx_st1_hvalid, ip2uio_rx_st2_hvalid, ip2uio_rx_st3_hvalid;
    logic         ip2uio_rx_st0_dvalid, ip2uio_rx_st1_dvalid, ip2uio_rx_st2_dvalid, ip2uio_rx_st3_dvalid;
    logic         ip2uio_rx_st0_pvalid, ip2uio_rx_st1_pvalid, ip2uio_rx_st2_pvalid, ip2uio_rx_st3_pvalid;
    // Data signals
    logic [127:0] ip2uio_rx_st0_hdr,   ip2uio_rx_st1_hdr,   ip2uio_rx_st2_hdr,   ip2uio_rx_st3_hdr;
    logic [255:0] ip2uio_rx_st0_data,  ip2uio_rx_st1_data,  ip2uio_rx_st2_data,  ip2uio_rx_st3_data;
    logic [2:0]   ip2uio_rx_st0_empty, ip2uio_rx_st1_empty, ip2uio_rx_st2_empty, ip2uio_rx_st3_empty;
    logic [2:0]   ip2uio_rx_st0_pfnum, ip2uio_rx_st1_pfnum, ip2uio_rx_st2_pfnum, ip2uio_rx_st3_pfnum;  // PFNUM_WIDTH=3
    logic [31:0]  ip2uio_rx_st0_prefix, ip2uio_rx_st1_prefix, ip2uio_rx_st2_prefix, ip2uio_rx_st3_prefix;
    logic [2:0]   ip2uio_rx_st0_bar,   ip2uio_rx_st1_bar,   ip2uio_rx_st2_bar,   ip2uio_rx_st3_bar;
    // Parity signals
    logic [7:0]   ip2uio_rx_st0_data_parity, ip2uio_rx_st1_data_parity, ip2uio_rx_st2_data_parity, ip2uio_rx_st3_data_parity;
    logic [3:0]   ip2uio_rx_st0_hdr_parity,  ip2uio_rx_st1_hdr_parity,  ip2uio_rx_st2_hdr_parity,  ip2uio_rx_st3_hdr_parity;
    logic         ip2uio_rx_st0_prefix_parity, ip2uio_rx_st1_prefix_parity, ip2uio_rx_st2_prefix_parity, ip2uio_rx_st3_prefix_parity;
    logic         ip2uio_rx_st0_misc_parity,   ip2uio_rx_st1_misc_parity,   ip2uio_rx_st2_misc_parity,   ip2uio_rx_st3_misc_parity;
    // Passthrough
    logic         ip2uio_rx_st0_passthrough, ip2uio_rx_st1_passthrough, ip2uio_rx_st2_passthrough, ip2uio_rx_st3_passthrough;
    // Bus/device routing info (no segment suffix — one per link)
    logic [7:0]   ip2uio_bus_number;
    logic [4:0]   ip2uio_device_number;
    // RX ready (wrapper drives, R-Tile consumes)
    logic         usr_rx_st_ready;

    // --- AVST TX (wrapper -> R-Tile) ---
    // 1-bit control signals, all 4 segments
    logic         uio2ip_tx_st0_eop,   uio2ip_tx_st1_eop,   uio2ip_tx_st2_eop,   uio2ip_tx_st3_eop;
    logic         uio2ip_tx_st0_sop,   uio2ip_tx_st1_sop,   uio2ip_tx_st2_sop,   uio2ip_tx_st3_sop;
    logic         uio2ip_tx_st0_hvalid, uio2ip_tx_st1_hvalid, uio2ip_tx_st2_hvalid, uio2ip_tx_st3_hvalid;
    logic         uio2ip_tx_st0_dvalid, uio2ip_tx_st1_dvalid, uio2ip_tx_st2_dvalid, uio2ip_tx_st3_dvalid;
    logic         uio2ip_tx_st0_pvalid, uio2ip_tx_st1_pvalid, uio2ip_tx_st2_pvalid, uio2ip_tx_st3_pvalid;
    // Data signals
    logic [127:0] uio2ip_tx_st0_hdr,   uio2ip_tx_st1_hdr,   uio2ip_tx_st2_hdr,   uio2ip_tx_st3_hdr;
    logic [31:0]  uio2ip_tx_st0_prefix, uio2ip_tx_st1_prefix, uio2ip_tx_st2_prefix, uio2ip_tx_st3_prefix;
    logic [255:0] uio2ip_tx_st0_data,  uio2ip_tx_st1_data,  uio2ip_tx_st2_data,  uio2ip_tx_st3_data;
    logic [2:0]   uio2ip_tx_st0_empty, uio2ip_tx_st1_empty, uio2ip_tx_st2_empty, uio2ip_tx_st3_empty;
    // Parity signals
    logic [7:0]   uio2ip_tx_st0_data_parity, uio2ip_tx_st1_data_parity, uio2ip_tx_st2_data_parity, uio2ip_tx_st3_data_parity;
    logic [3:0]   uio2ip_tx_st0_hdr_parity,  uio2ip_tx_st1_hdr_parity,  uio2ip_tx_st2_hdr_parity,  uio2ip_tx_st3_hdr_parity;
    logic         uio2ip_tx_st0_prefix_parity, uio2ip_tx_st1_prefix_parity, uio2ip_tx_st2_prefix_parity, uio2ip_tx_st3_prefix_parity;
    logic         uio2ip_tx_st0_misc_parity,   uio2ip_tx_st1_misc_parity,   uio2ip_tx_st2_misc_parity,   uio2ip_tx_st3_misc_parity;
    // TX ready (R-Tile drives, wrapper consumes)
    logic         ip2uio_tx_ready;

    // --- RX credit (CAPITAL Hcrdt / Dcrdt) ---
    logic [2:0]   uio2ip_rx_st_Hcrdt_update;
    logic [5:0]   uio2ip_rx_st_Hcrdt_update_cnt;
    logic [2:0]   uio2ip_rx_st_Hcrdt_init;
    logic [2:0]   ip2uio_rx_st_Hcrdt_init_ack;
    logic [2:0]   uio2ip_rx_st_Dcrdt_update;
    logic [11:0]  uio2ip_rx_st_Dcrdt_update_cnt;
    logic [2:0]   uio2ip_rx_st_Dcrdt_init;
    logic [2:0]   ip2uio_rx_st_Dcrdt_init_ack;

    // --- TX credit (CAPITAL Hcrdt / Dcrdt) ---
    logic [2:0]   ip2uio_tx_st_Hcrdt_update;
    logic [5:0]   ip2uio_tx_st_Hcrdt_update_cnt;
    logic [2:0]   ip2uio_tx_st_Hcrdt_init;
    logic [2:0]   uio2ip_tx_st_Hcrdt_init_ack;
    logic [2:0]   ip2uio_tx_st_Dcrdt_update;
    logic [11:0]  ip2uio_tx_st_Dcrdt_update_cnt;
    logic [2:0]   ip2uio_tx_st_Dcrdt_init;
    logic [2:0]   uio2ip_tx_st_Dcrdt_init_ack;

    // --- CSR/cafu AVMM clocks and resets (wrapper inputs; assign in Task 4) ---
    // ip2cafu_avmm_clk  and ip2cafu_avmm_rstn already declared above.
    logic         ip2csr_avmm_clk;
    logic         ip2csr_avmm_rstn;

    // --- Wrapper clock/reset outputs (wrapper drives these) ---
    logic         usr_clk;
    logic         usr_rst_n;

    // ==========================================================================
    // Additional R-Tile <-> wrapper bridge nets (Task 4)
    // These are the canonical net names from firesim_qts. R-Tile drives the
    // ip2*/ccv_*/pf*_* nets as outputs; wrapper consumes. Wrapper drives the
    // cafu2ip_*/usr2ip_* nets; R-Tile consumes.
    // ==========================================================================

    // --- AVMM CSR / CAFU data path (R-Tile outputs, wrapper consumes) ---
    logic [63:0]  ip2csr_avmm_writedata;
    logic         ip2csr_avmm_poison;
    logic [21:0]  ip2csr_avmm_address;
    logic         ip2csr_avmm_write;
    logic         ip2csr_avmm_read;
    logic [7:0]   ip2csr_avmm_byteenable;
    // CSR AVMM responses (wrapper drives, R-Tile consumes)
    logic         csr2ip_avmm_waitrequest;
    logic [63:0]  csr2ip_avmm_readdata;
    logic         csr2ip_avmm_readdatavalid;

    // CAFU AVMM data path (R-Tile outputs, wrapper consumes)
    logic [63:0]  ip2cafu_avmm_writedata;
    logic         ip2cafu_avmm_poison;
    logic [21:0]  ip2cafu_avmm_address;
    logic         ip2cafu_avmm_write;
    logic         ip2cafu_avmm_read;
    logic [7:0]   ip2cafu_avmm_byteenable;
    // CAFU AVMM responses (wrapper drives, R-Tile consumes)
    logic         cafu2ip_avmm_waitrequest;
    logic [63:0]  cafu2ip_avmm_readdata;
    logic         cafu2ip_avmm_readdatavalid;
    logic         wrapper_cafu2ip_avmm_waitrequest;
    logic [63:0]  wrapper_cafu2ip_avmm_readdata;
    logic         wrapper_cafu2ip_avmm_readdatavalid;

    // --- AFU config base address (R-Tile outputs from CCV) ---
    logic [31:0]  ccv_afu_conf_base_addr_high;
    logic         ccv_afu_conf_base_addr_high_valid;
    logic [27:0]  ccv_afu_conf_base_addr_low;
    logic         ccv_afu_conf_base_addr_low_valid;

    // --- Device serial number (wrapper drives, R-Tile consumes) ---
    logic [63:0]  dev_serial_num;
    logic         dev_serial_num_valid;

    // --- PCIe config readbacks (R-Tile outputs, wrapper consumes) ---
    logic [2:0]   pf0_max_payload_size, pf0_max_read_request_size;
    logic         pf0_bus_master_en, pf0_memory_access_en;
    logic [2:0]   pf1_max_payload_size, pf1_max_read_request_size;
    logic         pf1_bus_master_en, pf1_memory_access_en;
    logic         pf0_msix_enable, pf0_msix_fn_mask;
    logic         pf1_msix_enable, pf1_msix_fn_mask;

    // --- CXL reset handshake ---
    logic         usr2ip_cxlreset_initiate;
    logic         ip2usr_cxlreset_req;
    logic         usr2ip_cxlreset_ack;
    logic         ip2usr_cxlreset_error;
    logic         ip2usr_cxlreset_complete;

    // --- GPF phase 2 / cache eviction / QoS ---
    logic         ip2usr_gpf_ph2_req_o;
    logic         usr2ip_gpf_ph2_ack_i;
    logic [1:0]   usr2ip_cache_evict_policy;
    logic [1:0]   usr2ip_qos_devload;

    // --- AXI-ST coherency interface (R-Tile drives data, wrapper sinks via tready) ---
    logic         ip2cafu_axistd0_tvalid;
    logic [71:0]  ip2cafu_axistd0_tdata;
    logic [8:0]   ip2cafu_axistd0_tstrb;
    logic [2:0]   ip2cafu_axistd0_tdest;
    logic [8:0]   ip2cafu_axistd0_tkeep;
    logic         ip2cafu_axistd0_tlast;
    logic [7:0]   ip2cafu_axistd0_tid;
    logic [7:0]   ip2cafu_axistd0_tuser;
    logic         cafu2ip_axistd0_tready;
    logic         ip2cafu_axisth0_tvalid;
    logic [71:0]  ip2cafu_axisth0_tdata;
    logic [8:0]   ip2cafu_axisth0_tstrb;
    logic [2:0]   ip2cafu_axisth0_tdest;
    logic [8:0]   ip2cafu_axisth0_tkeep;
    logic         ip2cafu_axisth0_tlast;
    logic [7:0]   ip2cafu_axisth0_tid;
    logic [7:0]   ip2cafu_axisth0_tuser;
    logic         cafu2ip_axisth0_tready;
    logic         ip2cafu_axistd1_tvalid;
    logic [71:0]  ip2cafu_axistd1_tdata;
    logic [8:0]   ip2cafu_axistd1_tstrb;
    logic [2:0]   ip2cafu_axistd1_tdest;
    logic [8:0]   ip2cafu_axistd1_tkeep;
    logic         ip2cafu_axistd1_tlast;
    logic [7:0]   ip2cafu_axistd1_tid;
    logic [7:0]   ip2cafu_axistd1_tuser;
    logic         cafu2ip_axistd1_tready;
    logic         ip2cafu_axisth1_tvalid;
    logic [71:0]  ip2cafu_axisth1_tdata;
    logic [8:0]   ip2cafu_axisth1_tstrb;
    logic [2:0]   ip2cafu_axisth1_tdest;
    logic [8:0]   ip2cafu_axisth1_tkeep;
    logic         ip2cafu_axisth1_tlast;
    logic [7:0]   ip2cafu_axisth1_tid;
    logic [7:0]   ip2cafu_axisth1_tuser;
    logic         cafu2ip_axisth1_tready;

    // --- App error / AER (wrapper drives usr2ip_*, R-Tile drives ip2usr_*) ---
    logic         usr2ip_app_err_valid;
    logic [31:0]  usr2ip_app_err_hdr;
    logic [13:0]  usr2ip_app_err_info;
    logic [2:0]   usr2ip_app_err_func_num;
    logic         ip2usr_app_err_ready;
    logic         ip2usr_aermsg_correctable_valid;
    logic         ip2usr_aermsg_uncorrectable_valid;
    logic         ip2usr_aermsg_res, ip2usr_aermsg_bts, ip2usr_aermsg_bds;
    logic         ip2usr_aermsg_rrs, ip2usr_aermsg_rtts, ip2usr_aermsg_anes;
    logic         ip2usr_aermsg_cies, ip2usr_aermsg_hlos;
    logic [1:0]   ip2usr_aermsg_fmt;
    logic [4:0]   ip2usr_aermsg_type;
    logic [2:0]   ip2usr_aermsg_tc;
    logic         ip2usr_aermsg_ido, ip2usr_aermsg_th, ip2usr_aermsg_td;
    logic         ip2usr_aermsg_ep, ip2usr_aermsg_ro, ip2usr_aermsg_ns;
    logic [1:0]   ip2usr_aermsg_at;
    logic [9:0]   ip2usr_aermsg_length;
    logic [95:0]  ip2usr_aermsg_header;
    logic         ip2usr_aermsg_und, ip2usr_aermsg_anf;
    logic         ip2usr_aermsg_dlpes, ip2usr_aermsg_sdes;
    logic [4:0]   ip2usr_aermsg_fep;
    logic         ip2usr_aermsg_pts, ip2usr_aermsg_fcpes;
    logic         ip2usr_aermsg_cts, ip2usr_aermsg_cas;
    logic         ip2usr_aermsg_ucs, ip2usr_aermsg_ros, ip2usr_aermsg_mts;
    logic         ip2usr_aermsg_uies, ip2usr_aermsg_mbts, ip2usr_aermsg_aebs;
    logic         ip2usr_aermsg_tpbes, ip2usr_aermsg_ees;
    logic         ip2usr_aermsg_ures, ip2usr_aermsg_avs;
    logic         ip2usr_serr_out;

    // --- Wrapper-driven mc2ip_* (the wrapper-local mc_top owns DDR) ---
    logic [63:0] wrapper_mc2ip_memsize;
    logic [4:0]  wrapper_mc2ip_0_sr_status;
    logic [4:0]  wrapper_mc2ip_1_sr_status;

    // --- HDM AXI4 bridge nets for the wrapper-local mc_top.
    // --- HDM AXI4 nets from R-Tile through the secured wrapper path ---
    logic        hdm0_awvalid, hdm0_awready, hdm0_wvalid, hdm0_wready;
    logic [7:0]  hdm0_awid, hdm0_bid, hdm0_arid, hdm0_rid;
    logic [51:0] hdm0_awaddr, hdm0_araddr;
    logic [9:0]  hdm0_awlen, hdm0_arlen;
    logic [2:0]  hdm0_awsize, hdm0_arsize;
    logic [1:0]  hdm0_awburst, hdm0_arburst;
    logic [2:0]  hdm0_awprot, hdm0_arprot;
    logic [3:0]  hdm0_awqos, hdm0_arqos;
    logic [3:0]  hdm0_awcache, hdm0_arcache;
    logic [1:0]  hdm0_awlock, hdm0_arlock;
    logic [3:0]  hdm0_awregion, hdm0_arregion;
    logic [511:0] hdm0_wdata, hdm0_rdata;
    logic [63:0] hdm0_wstrb;
    logic        hdm0_awuser, hdm0_wuser, hdm0_buser, hdm0_aruser, hdm0_ruser;
    logic        hdm0_wlast, hdm0_bvalid, hdm0_bready;
    logic [1:0]  hdm0_bresp, hdm0_rresp;
    logic        hdm0_arvalid, hdm0_arready, hdm0_rvalid, hdm0_rready, hdm0_rlast;
    logic        iopmp_write_req_valid_cxl, iopmp_read_req_valid_cxl;
    logic        iopmp_write_decision_valid_cxl;
    logic        iopmp_read_decision_valid_cxl;
    logic        iopmp1_write_req_valid_cxl, iopmp1_read_req_valid_cxl;
    logic        iopmp1_write_decision_valid_cxl;
    logic        iopmp1_read_decision_valid_cxl;
    logic        iopmp1_write_grant_cxl, iopmp1_read_grant_cxl;
    logic        secure_bulk_enable_meta_cxl, secure_bulk_enable_cxl;
    logic        secure_zeroize_meta_cxl, secure_zeroize_cxl;

    // Write channel between the transaction admission gate and the
    // authenticate-before-commit secure-record writer.
    logic        secure_wr_awvalid, secure_wr_awready;
    logic [7:0]  secure_wr_awid, secure_wr_bid;
    logic [51:0] secure_wr_awaddr;
    logic [9:0]  secure_wr_awlen;
    logic [2:0]  secure_wr_awsize;
    logic [1:0]  secure_wr_awburst;
    logic [2:0]  secure_wr_awprot;
    logic [3:0]  secure_wr_awqos, secure_wr_awcache;
    logic [1:0]  secure_wr_awlock;
    logic [3:0]  secure_wr_awregion;
    logic        secure_wr_awuser;
    logic        secure_wr_wvalid, secure_wr_wready;
    logic [511:0] secure_wr_wdata;
    logic [63:0] secure_wr_wstrb;
    logic        secure_wr_wlast, secure_wr_wuser;
    logic        secure_wr_bvalid, secure_wr_bready;
    logic [1:0]  secure_wr_bresp;
    logic        secure_wr_buser;

    // Channel 1 has its own authenticated writer and policy decisions.  The
    // two ports may accept traffic independently, but neither bypasses the
    // Rocket-controlled session state on its way to physical DDR4.
    logic        secure_wr1_awvalid, secure_wr1_awready;
    logic [7:0]  secure_wr1_awid, secure_wr1_bid;
    logic [51:0] secure_wr1_awaddr;
    logic [9:0]  secure_wr1_awlen;
    logic [2:0]  secure_wr1_awsize;
    logic [1:0]  secure_wr1_awburst;
    logic [2:0]  secure_wr1_awprot;
    logic [3:0]  secure_wr1_awqos, secure_wr1_awcache;
    logic [1:0]  secure_wr1_awlock;
    logic [3:0]  secure_wr1_awregion;
    logic        secure_wr1_awuser;
    logic        secure_wr1_wvalid, secure_wr1_wready;
    logic [511:0] secure_wr1_wdata;
    logic [63:0] secure_wr1_wstrb;
    logic        secure_wr1_wlast, secure_wr1_wuser;
    logic        secure_wr1_bvalid, secure_wr1_bready;
    logic [1:0]  secure_wr1_bresp;
    logic        secure_wr1_buser;

    logic        hdm1_awvalid, hdm1_awready, hdm1_wvalid, hdm1_wready;
    logic [7:0]  hdm1_awid, hdm1_bid, hdm1_arid, hdm1_rid;
    logic [51:0] hdm1_awaddr, hdm1_araddr;
    logic [9:0]  hdm1_awlen, hdm1_arlen;
    logic [2:0]  hdm1_awsize, hdm1_arsize;
    logic [1:0]  hdm1_awburst, hdm1_arburst;
    logic [2:0]  hdm1_awprot, hdm1_arprot;
    logic [3:0]  hdm1_awqos, hdm1_arqos;
    logic [3:0]  hdm1_awcache, hdm1_arcache;
    logic [1:0]  hdm1_awlock, hdm1_arlock;
    logic [3:0]  hdm1_awregion, hdm1_arregion;
    logic [511:0] hdm1_wdata, hdm1_rdata;
    logic [63:0] hdm1_wstrb;
    logic        hdm1_awuser, hdm1_wuser, hdm1_buser, hdm1_aruser, hdm1_ruser;
    logic        hdm1_wlast, hdm1_bvalid, hdm1_bready;
    logic [1:0]  hdm1_bresp, hdm1_rresp;
    logic        hdm1_arvalid, hdm1_arready, hdm1_rvalid, hdm1_rready, hdm1_rlast;

    logic        pull_stream_valid;
    logic        pull_stream_ready;
    logic [63:0] pull_stream_data;

    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_ip2hdm_awvalid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_ID_BW-1:0] mc_ip2hdm_awid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_ADDR_BW-1:0] mc_ip2hdm_awaddr;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_BLEN_BW-1:0] mc_ip2hdm_awlen;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_REGION_BW-1:0] mc_ip2hdm_awregion;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WAC_USER_BW-1:0] mc_ip2hdm_awuser;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_SIZE_WIDTH-1:0] mc_ip2hdm_awsize;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_BURST_WIDTH-1:0] mc_ip2hdm_awburst;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_PROT_WIDTH-1:0] mc_ip2hdm_awprot;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_QOS_WIDTH-1:0] mc_ip2hdm_awqos;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_CACHE_WIDTH-1:0] mc_ip2hdm_awcache;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_LOCK_WIDTH-1:0] mc_ip2hdm_awlock;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_hdm2ip_awready;

    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_ip2hdm_wvalid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WDC_DATA_BW-1:0] mc_ip2hdm_wdata;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WDC_STRB_BW-1:0] mc_ip2hdm_wstrb;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_ip2hdm_wlast;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WDC_USER_BW-1:0] mc_ip2hdm_wuser;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_hdm2ip_wready;

    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_hdm2ip_bvalid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WRC_ID_BW-1:0] mc_hdm2ip_bid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_WRC_USER_BW-1:0] mc_hdm2ip_buser;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_RESP_WIDTH-1:0] mc_hdm2ip_bresp;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_ip2hdm_bready;

    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_ip2hdm_arvalid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_ID_BW-1:0] mc_ip2hdm_arid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_ADDR_BW-1:0] mc_ip2hdm_araddr;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_BLEN_BW-1:0] mc_ip2hdm_arlen;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_REGION_BW-1:0] mc_ip2hdm_arregion;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RAC_USER_BW-1:0] mc_ip2hdm_aruser;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_SIZE_WIDTH-1:0] mc_ip2hdm_arsize;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_BURST_WIDTH-1:0] mc_ip2hdm_arburst;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_PROT_WIDTH-1:0] mc_ip2hdm_arprot;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_QOS_WIDTH-1:0] mc_ip2hdm_arqos;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_CACHE_WIDTH-1:0] mc_ip2hdm_arcache;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_LOCK_WIDTH-1:0] mc_ip2hdm_arlock;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_hdm2ip_arready;

    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_hdm2ip_rvalid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_hdm2ip_rlast;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RRC_ID_BW-1:0] mc_hdm2ip_rid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RRC_DATA_BW-1:0] mc_hdm2ip_rdata;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MC_AXI_RRC_USER_BW-1:0] mc_hdm2ip_ruser;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_AFU_AXI_RESP_WIDTH-1:0] mc_hdm2ip_rresp;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_ip2hdm_rready;

    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emifclk;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emifresetn;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_pll_locked;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_reset_done;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_cal_success;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_cal_fail;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_ready;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_DATA_WIDTH-1:0] mc_emif_readdata;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_readdatavalid;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_DATA_WIDTH-1:0] mc_emif_writedata;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_BE_WIDTH-1:0] mc_emif_byteenable;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0][ddr_mc_top_common_pkg::MCTOP_MEMCNTRL_ADDR_WIDTH-1:0] mc_emif_address;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_write;
    logic [ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0] mc_emif_read;

    // --- EMIF status/AVMM nets ---
    logic        emif0_amm_ready, emif0_amm_read, emif0_amm_write;
    logic [ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH-1:0] emif0_amm_address;
    logic [511:0] emif0_amm_writedata, emif0_amm_readdata;
    logic [63:0] emif0_amm_byteenable;
    logic [6:0]  emif0_amm_burstcount;
    logic        emif0_amm_readdatavalid;
    logic        emif0_usr_clk, emif0_usr_reset_n, emif0_reset_done;
    logic        emif_cal_success, emif_cal_fail;

    logic        emif1_amm_ready, emif1_amm_read, emif1_amm_write;
    logic [ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH-1:0] emif1_amm_address;
    logic [511:0] emif1_amm_writedata, emif1_amm_readdata;
    logic [63:0] emif1_amm_byteenable;
    logic [6:0]  emif1_amm_burstcount;
    logic        emif1_amm_readdatavalid;
    logic        emif1_usr_clk, emif1_usr_reset_n, emif1_reset_done;
    logic        emif1_cal_success, emif1_cal_fail;

    logic        calbus0_read, calbus0_write, calbus0_clk;
    logic [19:0] calbus0_address;
    logic [31:0] calbus0_wdata, calbus0_rdata;
    logic [4095:0] calbus0_seq_param_tbl;
    logic        calbus1_read, calbus1_write;
    logic [19:0] calbus1_address;
    logic [31:0] calbus1_wdata, calbus1_rdata;
    logic [4095:0] calbus1_seq_param_tbl;

    // --- R-Tile aximm1 response nets returned to the wrapper ---
    logic        dma_awready;
    logic        dma_wready;
    logic [11:0] dma_bid;
    logic [1:0]  dma_bresp;
    logic        dma_bvalid;
    logic        dma_arready;
    logic [11:0] dma_rid;
    logic [511:0] dma_rdata;
    logic [1:0]  dma_rresp;
    logic        dma_rlast;
    logic        dma_rvalid;

    // --- Cross-domain control nets referenced by early instance bindings ---
    logic        cxl_rst_n_sync;
    logic        secure_writer_rst_n_sync;
    logic [3:0]  sdm_avmm_address;
    logic        sdm_avmm_write;
    logic        sdm_avmm_read;
    logic [31:0] sdm_avmm_writedata;
    logic [31:0] sdm_avmm_readdata;
    logic        sdm_avmm_readdatavalid;
    logic        sdm_avmm_waitrequest;
    logic        kim_msg_ready_sys;
    logic [18:0][63:0] kim_msg_data_sys;
    logic        kim_msg_consume_sys;

    // --- Debug AVMM ---
    logic         ip2usr_debug_waitrequest;
    logic [31:0]  ip2usr_debug_readdata;
    logic         ip2usr_debug_readdatavalid;
    logic [31:0]  usr2ip_debug_writedata;
    logic [31:0]  usr2ip_debug_address;
    logic         usr2ip_debug_write;
    logic         usr2ip_debug_read;
    logic [3:0]   usr2ip_debug_byteenable;

    // --- Wrapper-driven AXI MM master nets (cafu2ip_aximm0/1_*) ---
    // These are bridge nets driven by the wrapper's internal afu_top. They
    // are not yet routed into the R-Tile (Task 5 will sever RocketChip's
    // axi_*/dma_* from the R-Tile and connect cafu2ip_aximm0/1_* instead).
    // For this task the wrapper's AXI outputs flow into these nets and are
    // currently unused. R-Tile still takes axi_*/dma_*.
    logic [11:0]  cafu2ip_aximm0_awid;
    logic [63:0]  cafu2ip_aximm0_awaddr;
    logic [9:0]   cafu2ip_aximm0_awlen;
    logic [2:0]   cafu2ip_aximm0_awsize;
    logic [1:0]   cafu2ip_aximm0_awburst;
    logic [2:0]   cafu2ip_aximm0_awprot;
    logic [3:0]   cafu2ip_aximm0_awqos;
    logic [6:0]   cafu2ip_aximm0_awuser;
    logic         cafu2ip_aximm0_awvalid;
    logic [3:0]   cafu2ip_aximm0_awcache;
    logic [1:0]   cafu2ip_aximm0_awlock;
    logic [3:0]   cafu2ip_aximm0_awregion;
    logic [5:0]   cafu2ip_aximm0_awatop;
    logic [511:0] cafu2ip_aximm0_wdata;
    logic [63:0]  cafu2ip_aximm0_wstrb;
    logic         cafu2ip_aximm0_wlast;
    logic         cafu2ip_aximm0_wuser;
    logic         cafu2ip_aximm0_wvalid;
    logic         cafu2ip_aximm0_bready;
    logic [11:0]  cafu2ip_aximm0_arid;
    logic [63:0]  cafu2ip_aximm0_araddr;
    logic [9:0]   cafu2ip_aximm0_arlen;
    logic [2:0]   cafu2ip_aximm0_arsize;
    logic [1:0]   cafu2ip_aximm0_arburst;
    logic [2:0]   cafu2ip_aximm0_arprot;
    logic [3:0]   cafu2ip_aximm0_arqos;
    logic [5:0]   cafu2ip_aximm0_aruser;
    logic         cafu2ip_aximm0_arvalid;
    logic [3:0]   cafu2ip_aximm0_arcache;
    logic [1:0]   cafu2ip_aximm0_arlock;
    logic [3:0]   cafu2ip_aximm0_arregion;
    logic         cafu2ip_aximm0_rready;

    logic         ip2cafu_aximm0_awready;
    logic         ip2cafu_aximm0_wready;
    logic [11:0]  ip2cafu_aximm0_bid;
    logic [1:0]   ip2cafu_aximm0_bresp;
    logic [3:0]   ip2cafu_aximm0_buser;
    logic         ip2cafu_aximm0_bvalid;
    logic         ip2cafu_aximm0_arready;
    logic [11:0]  ip2cafu_aximm0_rid;
    logic [511:0] ip2cafu_aximm0_rdata;
    logic [1:0]   ip2cafu_aximm0_rresp;
    logic         ip2cafu_aximm0_rlast;
    logic [1:0]   ip2cafu_aximm0_ruser;
    logic         ip2cafu_aximm0_rvalid;

    logic [11:0]  cafu2ip_aximm1_awid;
    logic [63:0]  cafu2ip_aximm1_awaddr;
    logic [9:0]   cafu2ip_aximm1_awlen;
    logic [2:0]   cafu2ip_aximm1_awsize;
    logic [1:0]   cafu2ip_aximm1_awburst;
    logic [2:0]   cafu2ip_aximm1_awprot;
    logic [3:0]   cafu2ip_aximm1_awqos;
    logic [6:0]   cafu2ip_aximm1_awuser;
    logic         cafu2ip_aximm1_awvalid;
    logic [3:0]   cafu2ip_aximm1_awcache;
    logic [1:0]   cafu2ip_aximm1_awlock;
    logic [3:0]   cafu2ip_aximm1_awregion;
    logic [5:0]   cafu2ip_aximm1_awatop;
    logic [511:0] cafu2ip_aximm1_wdata;
    logic [63:0]  cafu2ip_aximm1_wstrb;
    logic         cafu2ip_aximm1_wlast;
    logic         cafu2ip_aximm1_wuser;
    logic         cafu2ip_aximm1_wvalid;
    logic         cafu2ip_aximm1_bready;
    logic [11:0]  cafu2ip_aximm1_arid;
    logic [63:0]  cafu2ip_aximm1_araddr;
    logic [9:0]   cafu2ip_aximm1_arlen;
    logic [2:0]   cafu2ip_aximm1_arsize;
    logic [1:0]   cafu2ip_aximm1_arburst;
    logic [2:0]   cafu2ip_aximm1_arprot;
    logic [3:0]   cafu2ip_aximm1_arqos;
    logic [5:0]   cafu2ip_aximm1_aruser;
    logic         cafu2ip_aximm1_arvalid;
    logic [3:0]   cafu2ip_aximm1_arcache;
    logic [1:0]   cafu2ip_aximm1_arlock;
    logic [3:0]   cafu2ip_aximm1_arregion;
    logic         cafu2ip_aximm1_rready;
    // R-Tile response ports are returned to the same wrapper AXI master that
    // issued each request, matching the Intel example-design shell.

    // ==========================================================================
    // Intel Reset Release IP — proper FPGA configuration done sequencing.
    // nInit_done is active-low: 0 = fabric ready, 1 = still initializing.
    // The hard macro correctly sequences with the Agilex config controller,
    // which the R-Tile requires for link training.
    // ==========================================================================
    intel_reset_release u_reset_release (
        .ninit_done (nInit_done)
    );

    // (axi_* wires removed in Task 5: RocketChip AXI master severed from R-Tile)
    // (Legacy UIO credit loopback wires removed in Task 4; wrapper drives all
    // credit signals via the bridge nets declared above.)

    // AVMM CSR interface
    logic        ip2cafu_avmm_clk;
    logic        ip2cafu_avmm_rstn;

    // Quiesce interface
    logic ip2cafu_quiesce_req;
    logic cafu2ip_quiesce_ack;

    // CSR configuration
    logic [95:0] cafu2ip_csr0_cfg_if;
    logic [5:0]  ip2cafu_csr0_cfg_if;

    // ========================================================================
    // Intel CXL R-Tile IP Core
    // ========================================================================
    intel_rtile_cxl_top_cxltyp2_ed u_cxl_ip (
        // Clocks and resets
        .refclk0                           (refclk0),
        .refclk1                           (refclk1),
        .refclk4                           (refclk4),
        .resetn                            (resetn),
        .nInit_done                        (nInit_done),
        .pll_lock_o                        (pll_lock_o),

        // HDM clock and resets
        .ip2hdm_clk                        (ip2hdm_clk),
        .ip2hdm_reset_n                    (ip2hdm_reset_n),
        .cxl_warm_rst_n                    (cxl_warm_rst_n),
        .cxl_cold_rst_n                    (cxl_cold_rst_n),

        // Memory size and calibration status come from wrapper-local mc_top.
        .mc2ip_memsize                     (wrapper_mc2ip_memsize),

        // CXL physical interface
        .cxl_rx_n                          (cxl_rx_n),
        .cxl_rx_p                          (cxl_rx_p),
        .cxl_tx_n                          (cxl_tx_n),
        .cxl_tx_p                          (cxl_tx_p),

        // Memory controller status from wrapper-local mc_top.
        .mc2ip_0_sr_status                 (wrapper_mc2ip_0_sr_status),
`ifdef ENABLE_1_SLICE
        // The R-Tile interface still exposes channel 1, but the IA-780i
        // one-slice build has no second wrapper status element.
        .mc2ip_1_sr_status                 (5'b0),
`else
        .mc2ip_1_sr_status                 (wrapper_mc2ip_1_sr_status),
`endif

        // Quiesce
        .ip2cafu_quiesce_req               (ip2cafu_quiesce_req),
        .cafu2ip_quiesce_ack               (cafu2ip_quiesce_ack),

        // Channel 0 - wrapper AFU AXI master. Do not leave this channel open;
        // the working IA-780i reference wires both CAFU channels through the
        // example wrapper even when host HDM is otherwise kept boot-safe.
        .cafu2ip_aximm0_awid               (cafu2ip_aximm0_awid),
        .cafu2ip_aximm0_awaddr             (cafu2ip_aximm0_awaddr),
        .cafu2ip_aximm0_awlen              (cafu2ip_aximm0_awlen),
        .cafu2ip_aximm0_awsize             (cafu2ip_aximm0_awsize),
        .cafu2ip_aximm0_awburst            (cafu2ip_aximm0_awburst),
        .cafu2ip_aximm0_awprot             (cafu2ip_aximm0_awprot),
        .cafu2ip_aximm0_awqos              (cafu2ip_aximm0_awqos),
        .cafu2ip_aximm0_awuser             (cafu2ip_aximm0_awuser),
        .cafu2ip_aximm0_awvalid            (cafu2ip_aximm0_awvalid),
        .cafu2ip_aximm0_awcache            (cafu2ip_aximm0_awcache),
        .cafu2ip_aximm0_awlock             (cafu2ip_aximm0_awlock),
        .cafu2ip_aximm0_awregion           (cafu2ip_aximm0_awregion),
        .cafu2ip_aximm0_awatop             (cafu2ip_aximm0_awatop),
        .ip2cafu_aximm0_awready            (ip2cafu_aximm0_awready),

        .cafu2ip_aximm0_wdata              (cafu2ip_aximm0_wdata),
        .cafu2ip_aximm0_wstrb              (cafu2ip_aximm0_wstrb),
        .cafu2ip_aximm0_wlast              (cafu2ip_aximm0_wlast),
        .cafu2ip_aximm0_wuser              (cafu2ip_aximm0_wuser),
        .cafu2ip_aximm0_wvalid             (cafu2ip_aximm0_wvalid),
        .ip2cafu_aximm0_wready             (ip2cafu_aximm0_wready),

        .ip2cafu_aximm0_bid                (ip2cafu_aximm0_bid),
        .ip2cafu_aximm0_bresp              (ip2cafu_aximm0_bresp),
        .ip2cafu_aximm0_buser              (ip2cafu_aximm0_buser),
        .ip2cafu_aximm0_bvalid             (ip2cafu_aximm0_bvalid),
        .cafu2ip_aximm0_bready             (cafu2ip_aximm0_bready),

        .cafu2ip_aximm0_arid               (cafu2ip_aximm0_arid),
        .cafu2ip_aximm0_araddr             (cafu2ip_aximm0_araddr),
        .cafu2ip_aximm0_arlen              (cafu2ip_aximm0_arlen),
        .cafu2ip_aximm0_arsize             (cafu2ip_aximm0_arsize),
        .cafu2ip_aximm0_arburst            (cafu2ip_aximm0_arburst),
        .cafu2ip_aximm0_arprot             (cafu2ip_aximm0_arprot),
        .cafu2ip_aximm0_arqos              (cafu2ip_aximm0_arqos),
        .cafu2ip_aximm0_aruser             (cafu2ip_aximm0_aruser),
        .cafu2ip_aximm0_arvalid            (cafu2ip_aximm0_arvalid),
        .cafu2ip_aximm0_arcache            (cafu2ip_aximm0_arcache),
        .cafu2ip_aximm0_arlock             (cafu2ip_aximm0_arlock),
        .cafu2ip_aximm0_arregion           (cafu2ip_aximm0_arregion),
        .ip2cafu_aximm0_arready            (ip2cafu_aximm0_arready),

        .ip2cafu_aximm0_rid                (ip2cafu_aximm0_rid),
        .ip2cafu_aximm0_rdata              (ip2cafu_aximm0_rdata),
        .ip2cafu_aximm0_rresp              (ip2cafu_aximm0_rresp),
        .ip2cafu_aximm0_rlast              (ip2cafu_aximm0_rlast),
        .ip2cafu_aximm0_ruser              (ip2cafu_aximm0_ruser),
        .ip2cafu_aximm0_rvalid             (ip2cafu_aximm0_rvalid),
        .cafu2ip_aximm0_rready             (cafu2ip_aximm0_rready),

        // Channel 1 - wrapper AFU AXI master. ed_top_wrapper_typ2 drives the
        // request side on cafu2ip_aximm1_*; R-Tile returns responses on dma_*,
        // which are fed back into the wrapper below.
        .cafu2ip_aximm1_awid               (cafu2ip_aximm1_awid),
        .cafu2ip_aximm1_awaddr             (cafu2ip_aximm1_awaddr),
        .cafu2ip_aximm1_awlen              (cafu2ip_aximm1_awlen),
        .cafu2ip_aximm1_awsize             (cafu2ip_aximm1_awsize),
        .cafu2ip_aximm1_awburst            (cafu2ip_aximm1_awburst),
        .cafu2ip_aximm1_awprot             (cafu2ip_aximm1_awprot),
        .cafu2ip_aximm1_awqos              (cafu2ip_aximm1_awqos),
        .cafu2ip_aximm1_awuser             (cafu2ip_aximm1_awuser),
        .cafu2ip_aximm1_awvalid            (cafu2ip_aximm1_awvalid),
        .cafu2ip_aximm1_awcache            (cafu2ip_aximm1_awcache),
        .cafu2ip_aximm1_awlock             (cafu2ip_aximm1_awlock),
        .cafu2ip_aximm1_awregion           (cafu2ip_aximm1_awregion),
        .cafu2ip_aximm1_awatop             (cafu2ip_aximm1_awatop),
        .ip2cafu_aximm1_awready            (dma_awready),
        .cafu2ip_aximm1_wdata              (cafu2ip_aximm1_wdata),
        .cafu2ip_aximm1_wstrb              (cafu2ip_aximm1_wstrb),
        .cafu2ip_aximm1_wlast              (cafu2ip_aximm1_wlast),
        .cafu2ip_aximm1_wuser              (cafu2ip_aximm1_wuser),
        .cafu2ip_aximm1_wvalid             (cafu2ip_aximm1_wvalid),
        .ip2cafu_aximm1_wready             (dma_wready),
        .ip2cafu_aximm1_bid                (dma_bid),
        .ip2cafu_aximm1_bresp              (dma_bresp),
        .ip2cafu_aximm1_buser              (),
        .ip2cafu_aximm1_bvalid             (dma_bvalid),
        .cafu2ip_aximm1_bready             (cafu2ip_aximm1_bready),
        .cafu2ip_aximm1_arid               (cafu2ip_aximm1_arid),
        .cafu2ip_aximm1_araddr             (cafu2ip_aximm1_araddr),
        .cafu2ip_aximm1_arlen              (cafu2ip_aximm1_arlen),
        .cafu2ip_aximm1_arsize             (cafu2ip_aximm1_arsize),
        .cafu2ip_aximm1_arburst            (cafu2ip_aximm1_arburst),
        .cafu2ip_aximm1_arprot             (cafu2ip_aximm1_arprot),
        .cafu2ip_aximm1_arqos              (cafu2ip_aximm1_arqos),
        .cafu2ip_aximm1_aruser             (cafu2ip_aximm1_aruser),
        .cafu2ip_aximm1_arvalid            (cafu2ip_aximm1_arvalid),
        .cafu2ip_aximm1_arcache            (cafu2ip_aximm1_arcache),
        .cafu2ip_aximm1_arlock             (cafu2ip_aximm1_arlock),
        .cafu2ip_aximm1_arregion           (cafu2ip_aximm1_arregion),
        .ip2cafu_aximm1_arready            (dma_arready),
        .ip2cafu_aximm1_rid                (dma_rid),
        .ip2cafu_aximm1_rdata              (dma_rdata),
        .ip2cafu_aximm1_rresp              (dma_rresp),
        .ip2cafu_aximm1_rlast              (dma_rlast),
        .ip2cafu_aximm1_ruser              (),
        .ip2cafu_aximm1_rvalid             (dma_rvalid),
        .cafu2ip_aximm1_rready             (cafu2ip_aximm1_rready),

        // CSR configuration — wrapper-driven
        .cafu2ip_csr0_cfg_if               (cafu2ip_csr0_cfg_if),
        .ip2cafu_csr0_cfg_if               (ip2cafu_csr0_cfg_if),

        // PF1 CSR AVMM interface — terminates in the CXLTEE control mux below
        .ip2csr_avmm_clk                   (ip2csr_avmm_clk),
        .ip2csr_avmm_rstn                  (ip2csr_avmm_rstn),
        .csr2ip_avmm_waitrequest           (csr2ip_avmm_waitrequest),
        .csr2ip_avmm_readdata              (csr2ip_avmm_readdata),
        .csr2ip_avmm_readdatavalid         (csr2ip_avmm_readdatavalid),
        .ip2csr_avmm_writedata             (ip2csr_avmm_writedata),
        .ip2csr_avmm_poison                (ip2csr_avmm_poison),
        .ip2csr_avmm_address               (ip2csr_avmm_address),
        .ip2csr_avmm_write                 (ip2csr_avmm_write),
        .ip2csr_avmm_read                  (ip2csr_avmm_read),
        .ip2csr_avmm_byteenable            (ip2csr_avmm_byteenable),

        // CAFU AVMM interface — wrapper provides cafu_csr handler
        .ip2cafu_avmm_clk                  (ip2cafu_avmm_clk),
        .ip2cafu_avmm_rstn                 (ip2cafu_avmm_rstn),
        .cafu2ip_avmm_waitrequest          (cafu2ip_avmm_waitrequest),
        .cafu2ip_avmm_readdata             (cafu2ip_avmm_readdata),
        .cafu2ip_avmm_readdatavalid        (cafu2ip_avmm_readdatavalid),
        .ip2cafu_avmm_burstcount           (),
        .ip2cafu_avmm_writedata            (ip2cafu_avmm_writedata),
        .ip2cafu_avmm_poison               (ip2cafu_avmm_poison),
        .ip2cafu_avmm_address              (ip2cafu_avmm_address),
        .ip2cafu_avmm_write                (ip2cafu_avmm_write),
        .ip2cafu_avmm_read                 (ip2cafu_avmm_read),
        .ip2cafu_avmm_byteenable           (ip2cafu_avmm_byteenable),

        // GPF Phase 2 — wrapper-driven handshake
        .ip2usr_gpf_ph2_req_o              (ip2usr_gpf_ph2_req_o),
        .usr2ip_gpf_ph2_ack_i              (usr2ip_gpf_ph2_ack_i),

        // Cache eviction policy — wrapper-driven
        .usr2ip_cache_evict_policy         (usr2ip_cache_evict_policy),

        // QoS device load — wrapper-driven
        .usr2ip_qos_devload                (usr2ip_qos_devload),

        // AXI-ST coherency interface — wrapper consumes via afu_top
        .ip2cafu_axistd0_tvalid            (ip2cafu_axistd0_tvalid),
        .ip2cafu_axistd0_tdata             (ip2cafu_axistd0_tdata),
        .ip2cafu_axistd0_tstrb             (ip2cafu_axistd0_tstrb),
        .ip2cafu_axistd0_tdest             (ip2cafu_axistd0_tdest),
        .ip2cafu_axistd0_tkeep             (ip2cafu_axistd0_tkeep),
        .ip2cafu_axistd0_tlast             (ip2cafu_axistd0_tlast),
        .ip2cafu_axistd0_tid               (ip2cafu_axistd0_tid),
        .ip2cafu_axistd0_tuser             (ip2cafu_axistd0_tuser),
        .cafu2ip_axistd0_tready            (cafu2ip_axistd0_tready),
        .ip2cafu_axisth0_tvalid            (ip2cafu_axisth0_tvalid),
        .ip2cafu_axisth0_tdata             (ip2cafu_axisth0_tdata),
        .ip2cafu_axisth0_tstrb             (ip2cafu_axisth0_tstrb),
        .ip2cafu_axisth0_tdest             (ip2cafu_axisth0_tdest),
        .ip2cafu_axisth0_tkeep             (ip2cafu_axisth0_tkeep),
        .ip2cafu_axisth0_tlast             (ip2cafu_axisth0_tlast),
        .ip2cafu_axisth0_tid               (ip2cafu_axisth0_tid),
        .ip2cafu_axisth0_tuser             (ip2cafu_axisth0_tuser),
        .cafu2ip_axisth0_tready            (cafu2ip_axisth0_tready),

        // AFU configuration — wrapper consumes
        .ccv_afu_conf_base_addr_high       (ccv_afu_conf_base_addr_high),
        .ccv_afu_conf_base_addr_high_valid (ccv_afu_conf_base_addr_high_valid),
        .ccv_afu_conf_base_addr_low        (ccv_afu_conf_base_addr_low),
        .ccv_afu_conf_base_addr_low_valid  (ccv_afu_conf_base_addr_low_valid),

        // PCIe Device Serial Number — wrapper drives
        .dev_serial_num                    (dev_serial_num),
        .dev_serial_num_valid              (dev_serial_num_valid),

        // CXL Reset handshake — wrapper-driven
        .usr2ip_cxlreset_initiate          (usr2ip_cxlreset_initiate),
        .usr2ip_cxlreset_ack               (usr2ip_cxlreset_ack),
        .ip2usr_cxlreset_req               (ip2usr_cxlreset_req),
        .ip2usr_cxlreset_error             (ip2usr_cxlreset_error),
        .ip2usr_cxlreset_complete          (ip2usr_cxlreset_complete),

        // UIO TLP TX credits — wrapper drives ack, R-Tile drives update/init
        .ip2uio_tx_st_Hcrdt_init           (ip2uio_tx_st_Hcrdt_init),
        .uio2ip_tx_st_Hcrdt_init_ack       (uio2ip_tx_st_Hcrdt_init_ack),
        .ip2uio_tx_st_Hcrdt_update         (ip2uio_tx_st_Hcrdt_update),
        .ip2uio_tx_st_Hcrdt_update_cnt     (ip2uio_tx_st_Hcrdt_update_cnt),
        .ip2uio_tx_st_Dcrdt_init           (ip2uio_tx_st_Dcrdt_init),
        .uio2ip_tx_st_Dcrdt_init_ack       (uio2ip_tx_st_Dcrdt_init_ack),
        .ip2uio_tx_st_Dcrdt_update         (ip2uio_tx_st_Dcrdt_update),
        .ip2uio_tx_st_Dcrdt_update_cnt     (ip2uio_tx_st_Dcrdt_update_cnt),

        // UIO TLP RX credits — wrapper drives via intel_cxl_pio_ed_top
        .uio2ip_rx_st_Hcrdt_init           (uio2ip_rx_st_Hcrdt_init),
        .uio2ip_rx_st_Hcrdt_update         (uio2ip_rx_st_Hcrdt_update),
        .uio2ip_rx_st_Hcrdt_update_cnt     (uio2ip_rx_st_Hcrdt_update_cnt),
        .uio2ip_rx_st_Dcrdt_init           (uio2ip_rx_st_Dcrdt_init),
        .uio2ip_rx_st_Dcrdt_update         (uio2ip_rx_st_Dcrdt_update),
        .uio2ip_rx_st_Dcrdt_update_cnt     (uio2ip_rx_st_Dcrdt_update_cnt),

        // AXI-ST coherency channel 1 — wrapper handles
        .ip2cafu_axistd1_tvalid            (ip2cafu_axistd1_tvalid),
        .ip2cafu_axistd1_tdata             (ip2cafu_axistd1_tdata),
        .ip2cafu_axistd1_tstrb             (ip2cafu_axistd1_tstrb),
        .ip2cafu_axistd1_tdest             (ip2cafu_axistd1_tdest),
        .ip2cafu_axistd1_tkeep             (ip2cafu_axistd1_tkeep),
        .ip2cafu_axistd1_tlast             (ip2cafu_axistd1_tlast),
        .ip2cafu_axistd1_tid               (ip2cafu_axistd1_tid),
        .ip2cafu_axistd1_tuser             (ip2cafu_axistd1_tuser),
        .cafu2ip_axistd1_tready            (cafu2ip_axistd1_tready),
        .ip2cafu_axisth1_tvalid            (ip2cafu_axisth1_tvalid),
        .ip2cafu_axisth1_tdata             (ip2cafu_axisth1_tdata),
        .ip2cafu_axisth1_tstrb             (ip2cafu_axisth1_tstrb),
        .ip2cafu_axisth1_tdest             (ip2cafu_axisth1_tdest),
        .ip2cafu_axisth1_tkeep             (ip2cafu_axisth1_tkeep),
        .ip2cafu_axisth1_tlast             (ip2cafu_axisth1_tlast),
        .ip2cafu_axisth1_tid               (ip2cafu_axisth1_tid),
        .ip2cafu_axisth1_tuser             (ip2cafu_axisth1_tuser),
        .cafu2ip_axisth1_tready            (cafu2ip_axisth1_tready),

        // PCIe config — wrapper consumes
        .pf0_max_payload_size              (pf0_max_payload_size),
        .pf0_max_read_request_size         (pf0_max_read_request_size),
        .pf0_bus_master_en                 (pf0_bus_master_en),
        .pf0_memory_access_en              (pf0_memory_access_en),
        .pf1_max_payload_size              (pf1_max_payload_size),
        .pf1_max_read_request_size         (pf1_max_read_request_size),
        .pf1_bus_master_en                 (pf1_bus_master_en),
        .pf1_memory_access_en              (pf1_memory_access_en),
        .pf0_msix_enable                   (pf0_msix_enable),
        .pf0_msix_fn_mask                  (pf0_msix_fn_mask),
        .pf1_msix_enable                   (pf1_msix_enable),
        .pf1_msix_fn_mask                  (pf1_msix_fn_mask),

        // HDM AXI4 Channel 0 (host CXL.mem → DDR4)
        .ip2hdm_aximm0_awvalid             (hdm0_awvalid),
        .ip2hdm_aximm0_awid                (hdm0_awid),
        .ip2hdm_aximm0_awaddr              (hdm0_awaddr),
        .ip2hdm_aximm0_awlen               (hdm0_awlen),
        .ip2hdm_aximm0_awsize              (hdm0_awsize),
        .ip2hdm_aximm0_awburst             (hdm0_awburst),
        .ip2hdm_aximm0_awprot              (hdm0_awprot),
        .ip2hdm_aximm0_awqos               (hdm0_awqos),
        .ip2hdm_aximm0_awcache             (hdm0_awcache),
        .ip2hdm_aximm0_awlock              (hdm0_awlock),
        .ip2hdm_aximm0_awregion            (hdm0_awregion),
        .ip2hdm_aximm0_awuser              (hdm0_awuser),
        .hdm2ip_aximm0_awready             (hdm0_awready),
        .ip2hdm_aximm0_wvalid              (hdm0_wvalid),
        .ip2hdm_aximm0_wdata               (hdm0_wdata),
        .ip2hdm_aximm0_wstrb               (hdm0_wstrb),
        .ip2hdm_aximm0_wlast               (hdm0_wlast),
        .ip2hdm_aximm0_wuser               (hdm0_wuser),
        .hdm2ip_aximm0_wready              (hdm0_wready),
        .hdm2ip_aximm0_bvalid              (hdm0_bvalid),
        .hdm2ip_aximm0_bid                 (hdm0_bid),
        .hdm2ip_aximm0_bresp               (hdm0_bresp),
        .hdm2ip_aximm0_buser               (hdm0_buser),
        .ip2hdm_aximm0_bready              (hdm0_bready),
        .ip2hdm_aximm0_arvalid             (hdm0_arvalid),
        .ip2hdm_aximm0_arid                (hdm0_arid),
        .ip2hdm_aximm0_araddr              (hdm0_araddr),
        .ip2hdm_aximm0_arlen               (hdm0_arlen),
        .ip2hdm_aximm0_arsize              (hdm0_arsize),
        .ip2hdm_aximm0_arburst             (hdm0_arburst),
        .ip2hdm_aximm0_arprot              (hdm0_arprot),
        .ip2hdm_aximm0_arqos               (hdm0_arqos),
        .ip2hdm_aximm0_arcache             (hdm0_arcache),
        .ip2hdm_aximm0_arlock              (hdm0_arlock),
        .ip2hdm_aximm0_arregion            (hdm0_arregion),
        .ip2hdm_aximm0_aruser              (hdm0_aruser),
        .hdm2ip_aximm0_arready             (hdm0_arready),
        .hdm2ip_aximm0_rvalid              (hdm0_rvalid),
        .hdm2ip_aximm0_rid                 (hdm0_rid),
        .hdm2ip_aximm0_rdata               (hdm0_rdata),
        .hdm2ip_aximm0_rresp               (hdm0_rresp),
        .hdm2ip_aximm0_rlast               (hdm0_rlast),
        .hdm2ip_aximm0_ruser               (hdm0_ruser),
        .ip2hdm_aximm0_rready              (hdm0_rready),

        // HDM AXI4 Channel 1 (host CXL.mem -> DDR4)
        .ip2hdm_aximm1_awvalid             (hdm1_awvalid),
        .ip2hdm_aximm1_awid                (hdm1_awid),
        .ip2hdm_aximm1_awaddr              (hdm1_awaddr),
        .ip2hdm_aximm1_awlen               (hdm1_awlen),
        .ip2hdm_aximm1_awsize              (hdm1_awsize),
        .ip2hdm_aximm1_awburst             (hdm1_awburst),
        .ip2hdm_aximm1_awprot              (hdm1_awprot),
        .ip2hdm_aximm1_awqos               (hdm1_awqos),
        .ip2hdm_aximm1_awcache             (hdm1_awcache),
        .ip2hdm_aximm1_awlock              (hdm1_awlock),
        .ip2hdm_aximm1_awregion            (hdm1_awregion),
        .ip2hdm_aximm1_awuser              (hdm1_awuser),
        .hdm2ip_aximm1_awready             (hdm1_awready),
        .ip2hdm_aximm1_wvalid              (hdm1_wvalid),
        .ip2hdm_aximm1_wdata               (hdm1_wdata),
        .ip2hdm_aximm1_wstrb               (hdm1_wstrb),
        .ip2hdm_aximm1_wlast               (hdm1_wlast),
        .ip2hdm_aximm1_wuser               (hdm1_wuser),
        .hdm2ip_aximm1_wready              (hdm1_wready),
        .hdm2ip_aximm1_bvalid              (hdm1_bvalid),
        .hdm2ip_aximm1_bid                 (hdm1_bid),
        .hdm2ip_aximm1_bresp               (hdm1_bresp),
        .hdm2ip_aximm1_buser               (hdm1_buser),
        .ip2hdm_aximm1_bready              (hdm1_bready),
        .ip2hdm_aximm1_arvalid             (hdm1_arvalid),
        .ip2hdm_aximm1_arid                (hdm1_arid),
        .ip2hdm_aximm1_araddr              (hdm1_araddr),
        .ip2hdm_aximm1_arlen               (hdm1_arlen),
        .ip2hdm_aximm1_arsize              (hdm1_arsize),
        .ip2hdm_aximm1_arburst             (hdm1_arburst),
        .ip2hdm_aximm1_arprot              (hdm1_arprot),
        .ip2hdm_aximm1_arqos               (hdm1_arqos),
        .ip2hdm_aximm1_arcache             (hdm1_arcache),
        .ip2hdm_aximm1_arlock              (hdm1_arlock),
        .ip2hdm_aximm1_arregion            (hdm1_arregion),
        .ip2hdm_aximm1_aruser              (hdm1_aruser),
        .hdm2ip_aximm1_arready             (hdm1_arready),
        .hdm2ip_aximm1_rvalid              (hdm1_rvalid),
        .hdm2ip_aximm1_rid                 (hdm1_rid),
        .hdm2ip_aximm1_rdata               (hdm1_rdata),
        .hdm2ip_aximm1_rresp               (hdm1_rresp),
        .hdm2ip_aximm1_rlast               (hdm1_rlast),
        .hdm2ip_aximm1_ruser               (hdm1_ruser),
        .ip2hdm_aximm1_rready              (hdm1_rready),

        // ====================================================================
        // ====================================================================
        // PIPE PHY Interface removed for 350 MHz fabric clock (r34, 2026-11-06):
        // the R-tile IP emits no PIPE ports at QHIP_PLDCLK_FREQ=350 MHz.
        // Top-level virtual port declarations above remain; nothing drives them.
        // ====================================================================

        // ====================================================================
        // UIO TLP Streaming — wrapper drives via intel_cxl_pio_ed_top.
        // Bridge nets use ip2uio_*/uio2ip_* convention.
        // ====================================================================
        .ip2uio_tx_ready                   (ip2uio_tx_ready),
        .ip2uio_bus_number                 (ip2uio_bus_number),
        .ip2uio_device_number              (ip2uio_device_number),

        // UIO TX streams 0-3 (wrapper -> R-Tile)
        .uio2ip_tx_st0_dvalid              (uio2ip_tx_st0_dvalid),
        .uio2ip_tx_st0_sop                 (uio2ip_tx_st0_sop),
        .uio2ip_tx_st0_eop                 (uio2ip_tx_st0_eop),
        .uio2ip_tx_st0_data                (uio2ip_tx_st0_data),
        .uio2ip_tx_st0_data_parity         (uio2ip_tx_st0_data_parity),
        .uio2ip_tx_st0_hdr                 (uio2ip_tx_st0_hdr),
        .uio2ip_tx_st0_hdr_parity          (uio2ip_tx_st0_hdr_parity),
        .uio2ip_tx_st0_hvalid              (uio2ip_tx_st0_hvalid),
        .uio2ip_tx_st0_prefix              (uio2ip_tx_st0_prefix),
        .uio2ip_tx_st0_prefix_parity       (uio2ip_tx_st0_prefix_parity),
        .uio2ip_tx_st0_pvalid              (uio2ip_tx_st0_pvalid),
        .uio2ip_tx_st0_empty               (uio2ip_tx_st0_empty),
        .uio2ip_tx_st0_misc_parity         (uio2ip_tx_st0_misc_parity),

        .uio2ip_tx_st1_dvalid              (uio2ip_tx_st1_dvalid),
        .uio2ip_tx_st1_sop                 (uio2ip_tx_st1_sop),
        .uio2ip_tx_st1_eop                 (uio2ip_tx_st1_eop),
        .uio2ip_tx_st1_data                (uio2ip_tx_st1_data),
        .uio2ip_tx_st1_data_parity         (uio2ip_tx_st1_data_parity),
        .uio2ip_tx_st1_hdr                 (uio2ip_tx_st1_hdr),
        .uio2ip_tx_st1_hdr_parity          (uio2ip_tx_st1_hdr_parity),
        .uio2ip_tx_st1_hvalid              (uio2ip_tx_st1_hvalid),
        .uio2ip_tx_st1_prefix              (uio2ip_tx_st1_prefix),
        .uio2ip_tx_st1_prefix_parity       (uio2ip_tx_st1_prefix_parity),
        .uio2ip_tx_st1_pvalid              (uio2ip_tx_st1_pvalid),
        .uio2ip_tx_st1_empty               (uio2ip_tx_st1_empty),
        .uio2ip_tx_st1_misc_parity         (uio2ip_tx_st1_misc_parity),

        .uio2ip_tx_st2_dvalid              (uio2ip_tx_st2_dvalid),
        .uio2ip_tx_st2_sop                 (uio2ip_tx_st2_sop),
        .uio2ip_tx_st2_eop                 (uio2ip_tx_st2_eop),
        .uio2ip_tx_st2_data                (uio2ip_tx_st2_data),
        .uio2ip_tx_st2_data_parity         (uio2ip_tx_st2_data_parity),
        .uio2ip_tx_st2_hdr                 (uio2ip_tx_st2_hdr),
        .uio2ip_tx_st2_hdr_parity          (uio2ip_tx_st2_hdr_parity),
        .uio2ip_tx_st2_hvalid              (uio2ip_tx_st2_hvalid),
        .uio2ip_tx_st2_prefix              (uio2ip_tx_st2_prefix),
        .uio2ip_tx_st2_prefix_parity       (uio2ip_tx_st2_prefix_parity),
        .uio2ip_tx_st2_pvalid              (uio2ip_tx_st2_pvalid),
        .uio2ip_tx_st2_empty               (uio2ip_tx_st2_empty),
        .uio2ip_tx_st2_misc_parity         (uio2ip_tx_st2_misc_parity),

        .uio2ip_tx_st3_dvalid              (uio2ip_tx_st3_dvalid),
        .uio2ip_tx_st3_sop                 (uio2ip_tx_st3_sop),
        .uio2ip_tx_st3_eop                 (uio2ip_tx_st3_eop),
        .uio2ip_tx_st3_data                (uio2ip_tx_st3_data),
        .uio2ip_tx_st3_data_parity         (uio2ip_tx_st3_data_parity),
        .uio2ip_tx_st3_hdr                 (uio2ip_tx_st3_hdr),
        .uio2ip_tx_st3_hdr_parity          (uio2ip_tx_st3_hdr_parity),
        .uio2ip_tx_st3_hvalid              (uio2ip_tx_st3_hvalid),
        .uio2ip_tx_st3_prefix              (uio2ip_tx_st3_prefix),
        .uio2ip_tx_st3_prefix_parity       (uio2ip_tx_st3_prefix_parity),
        .uio2ip_tx_st3_pvalid              (uio2ip_tx_st3_pvalid),
        .uio2ip_tx_st3_empty               (uio2ip_tx_st3_empty),
        .uio2ip_tx_st3_misc_parity         (uio2ip_tx_st3_misc_parity),

        // UIO RX streams 0-3 (R-Tile -> wrapper)
        .ip2uio_rx_st0_dvalid              (ip2uio_rx_st0_dvalid),
        .ip2uio_rx_st0_sop                 (ip2uio_rx_st0_sop),
        .ip2uio_rx_st0_eop                 (ip2uio_rx_st0_eop),
        .ip2uio_rx_st0_data                (ip2uio_rx_st0_data),
        .ip2uio_rx_st0_data_parity         (ip2uio_rx_st0_data_parity),
        .ip2uio_rx_st0_hdr                 (ip2uio_rx_st0_hdr),
        .ip2uio_rx_st0_hdr_parity          (ip2uio_rx_st0_hdr_parity),
        .ip2uio_rx_st0_hvalid              (ip2uio_rx_st0_hvalid),
        .ip2uio_rx_st0_prefix              (ip2uio_rx_st0_prefix),
        .ip2uio_rx_st0_prefix_parity       (ip2uio_rx_st0_prefix_parity),
        .ip2uio_rx_st0_pvalid              (ip2uio_rx_st0_pvalid),
        .ip2uio_rx_st0_bar                 (ip2uio_rx_st0_bar),
        .ip2uio_rx_st0_pfnum               (ip2uio_rx_st0_pfnum),
        .ip2uio_rx_st0_misc_parity         (ip2uio_rx_st0_misc_parity),
        .ip2uio_rx_st0_empty               (ip2uio_rx_st0_empty),
        .ip2uio_rx_st0_passthrough         (ip2uio_rx_st0_passthrough),

        .ip2uio_rx_st1_dvalid              (ip2uio_rx_st1_dvalid),
        .ip2uio_rx_st1_sop                 (ip2uio_rx_st1_sop),
        .ip2uio_rx_st1_eop                 (ip2uio_rx_st1_eop),
        .ip2uio_rx_st1_data                (ip2uio_rx_st1_data),
        .ip2uio_rx_st1_data_parity         (ip2uio_rx_st1_data_parity),
        .ip2uio_rx_st1_hdr                 (ip2uio_rx_st1_hdr),
        .ip2uio_rx_st1_hdr_parity          (ip2uio_rx_st1_hdr_parity),
        .ip2uio_rx_st1_hvalid              (ip2uio_rx_st1_hvalid),
        .ip2uio_rx_st1_prefix              (ip2uio_rx_st1_prefix),
        .ip2uio_rx_st1_prefix_parity       (ip2uio_rx_st1_prefix_parity),
        .ip2uio_rx_st1_pvalid              (ip2uio_rx_st1_pvalid),
        .ip2uio_rx_st1_bar                 (ip2uio_rx_st1_bar),
        .ip2uio_rx_st1_pfnum               (ip2uio_rx_st1_pfnum),
        .ip2uio_rx_st1_misc_parity         (ip2uio_rx_st1_misc_parity),
        .ip2uio_rx_st1_empty               (ip2uio_rx_st1_empty),
        .ip2uio_rx_st1_passthrough         (ip2uio_rx_st1_passthrough),

        .ip2uio_rx_st2_dvalid              (ip2uio_rx_st2_dvalid),
        .ip2uio_rx_st2_sop                 (ip2uio_rx_st2_sop),
        .ip2uio_rx_st2_eop                 (ip2uio_rx_st2_eop),
        .ip2uio_rx_st2_data                (ip2uio_rx_st2_data),
        .ip2uio_rx_st2_data_parity         (ip2uio_rx_st2_data_parity),
        .ip2uio_rx_st2_hdr                 (ip2uio_rx_st2_hdr),
        .ip2uio_rx_st2_hdr_parity          (ip2uio_rx_st2_hdr_parity),
        .ip2uio_rx_st2_hvalid              (ip2uio_rx_st2_hvalid),
        .ip2uio_rx_st2_prefix              (ip2uio_rx_st2_prefix),
        .ip2uio_rx_st2_prefix_parity       (ip2uio_rx_st2_prefix_parity),
        .ip2uio_rx_st2_pvalid              (ip2uio_rx_st2_pvalid),
        .ip2uio_rx_st2_bar                 (ip2uio_rx_st2_bar),
        .ip2uio_rx_st2_pfnum               (ip2uio_rx_st2_pfnum),
        .ip2uio_rx_st2_misc_parity         (ip2uio_rx_st2_misc_parity),
        .ip2uio_rx_st2_empty               (ip2uio_rx_st2_empty),
        .ip2uio_rx_st2_passthrough         (ip2uio_rx_st2_passthrough),

        .ip2uio_rx_st3_dvalid              (ip2uio_rx_st3_dvalid),
        .ip2uio_rx_st3_sop                 (ip2uio_rx_st3_sop),
        .ip2uio_rx_st3_eop                 (ip2uio_rx_st3_eop),
        .ip2uio_rx_st3_data                (ip2uio_rx_st3_data),
        .ip2uio_rx_st3_data_parity         (ip2uio_rx_st3_data_parity),
        .ip2uio_rx_st3_hdr                 (ip2uio_rx_st3_hdr),
        .ip2uio_rx_st3_hdr_parity          (ip2uio_rx_st3_hdr_parity),
        .ip2uio_rx_st3_hvalid              (ip2uio_rx_st3_hvalid),
        .ip2uio_rx_st3_prefix              (ip2uio_rx_st3_prefix),
        .ip2uio_rx_st3_prefix_parity       (ip2uio_rx_st3_prefix_parity),
        .ip2uio_rx_st3_pvalid              (ip2uio_rx_st3_pvalid),
        .ip2uio_rx_st3_bar                 (ip2uio_rx_st3_bar),
        .ip2uio_rx_st3_pfnum               (ip2uio_rx_st3_pfnum),
        .ip2uio_rx_st3_misc_parity         (ip2uio_rx_st3_misc_parity),
        .ip2uio_rx_st3_empty               (ip2uio_rx_st3_empty),
        .ip2uio_rx_st3_passthrough         (ip2uio_rx_st3_passthrough),

        // UIO RX credit acks — wrapper consumes via intel_cxl_pio_ed_top
        .ip2uio_rx_st_Hcrdt_init_ack       (ip2uio_rx_st_Hcrdt_init_ack),
        .ip2uio_rx_st_Dcrdt_init_ack       (ip2uio_rx_st_Dcrdt_init_ack),

        // ====================================================================
        // AER Error Reporting — wrapper drives usr2ip_*, consumes ip2usr_*
        // ====================================================================
        .usr2ip_app_err_valid              (usr2ip_app_err_valid),
        .usr2ip_app_err_hdr                (usr2ip_app_err_hdr),
        .usr2ip_app_err_info               (usr2ip_app_err_info),
        .usr2ip_app_err_func_num           (usr2ip_app_err_func_num),
        .ip2usr_app_err_ready              (ip2usr_app_err_ready),
        .ip2usr_serr_out                   (ip2usr_serr_out),
        .ip2usr_aermsg_correctable_valid   (ip2usr_aermsg_correctable_valid),
        .ip2usr_aermsg_uncorrectable_valid (ip2usr_aermsg_uncorrectable_valid),
        .ip2usr_aermsg_fmt                 (ip2usr_aermsg_fmt),
        .ip2usr_aermsg_type                (ip2usr_aermsg_type),
        .ip2usr_aermsg_length              (ip2usr_aermsg_length),
        .ip2usr_aermsg_tc                  (ip2usr_aermsg_tc),
        .ip2usr_aermsg_td                  (ip2usr_aermsg_td),
        .ip2usr_aermsg_ep                  (ip2usr_aermsg_ep),
        .ip2usr_aermsg_ro                  (ip2usr_aermsg_ro),
        .ip2usr_aermsg_ns                  (ip2usr_aermsg_ns),
        .ip2usr_aermsg_ido                 (ip2usr_aermsg_ido),
        .ip2usr_aermsg_th                  (ip2usr_aermsg_th),
        .ip2usr_aermsg_fep                 (ip2usr_aermsg_fep),
        .ip2usr_aermsg_header              (ip2usr_aermsg_header),
        .ip2usr_aermsg_dlpes               (ip2usr_aermsg_dlpes),
        .ip2usr_aermsg_sdes                (ip2usr_aermsg_sdes),
        .ip2usr_aermsg_tpbes               (ip2usr_aermsg_tpbes),
        .ip2usr_aermsg_fcpes               (ip2usr_aermsg_fcpes),
        .ip2usr_aermsg_cts                 (ip2usr_aermsg_cts),
        .ip2usr_aermsg_cas                 (ip2usr_aermsg_cas),
        .ip2usr_aermsg_ucs                 (ip2usr_aermsg_ucs),
        .ip2usr_aermsg_ros                 (ip2usr_aermsg_ros),
        .ip2usr_aermsg_mts                 (ip2usr_aermsg_mts),
        .ip2usr_aermsg_ees                 (ip2usr_aermsg_ees),
        .ip2usr_aermsg_ures                (ip2usr_aermsg_ures),
        .ip2usr_aermsg_avs                 (ip2usr_aermsg_avs),
        .ip2usr_aermsg_uies                (ip2usr_aermsg_uies),
        .ip2usr_aermsg_cies                (ip2usr_aermsg_cies),
        .ip2usr_aermsg_res                 (ip2usr_aermsg_res),
        .ip2usr_aermsg_hlos                (ip2usr_aermsg_hlos),
        .ip2usr_aermsg_bds                 (ip2usr_aermsg_bds),
        .ip2usr_aermsg_pts                 (ip2usr_aermsg_pts),
        .ip2usr_aermsg_anes                (ip2usr_aermsg_anes),
        .ip2usr_aermsg_rtts                (ip2usr_aermsg_rtts),
        .ip2usr_aermsg_und                 (ip2usr_aermsg_und),
        .ip2usr_aermsg_bts                 (ip2usr_aermsg_bts),
        .ip2usr_aermsg_at                  (ip2usr_aermsg_at),
        .ip2usr_aermsg_rrs                 (ip2usr_aermsg_rrs),
        .ip2usr_aermsg_aebs                (ip2usr_aermsg_aebs),
        .ip2usr_aermsg_anf                 (ip2usr_aermsg_anf),
        .ip2usr_aermsg_mbts                (ip2usr_aermsg_mbts),

        // ====================================================================
        // Debug AVMM — wrapper-driven
        // ====================================================================
        .usr2ip_debug_address              (usr2ip_debug_address),
        .usr2ip_debug_write                (usr2ip_debug_write),
        .usr2ip_debug_read                 (usr2ip_debug_read),
        .usr2ip_debug_writedata            (usr2ip_debug_writedata),
        .usr2ip_debug_byteenable           (usr2ip_debug_byteenable),
        .ip2usr_debug_readdata             (ip2usr_debug_readdata),
        .ip2usr_debug_readdatavalid        (ip2usr_debug_readdatavalid),
        .ip2usr_debug_waitrequest          (ip2usr_debug_waitrequest)
    );

    // ========================================================================
    // Intel CXL Type-2 Example Design Wrapper (Task 4)
    //
    // Restores the Intel example-design wrapper between the R-Tile and the
    // user logic. The wrapper contains afu_top (AXI master 0/1 to the
    // R-Tile's cafu interface), cafu_csr0_wrapper (DVSEC),
    // intel_cxl_pio_ed_top (UIO TLP path), and quiesce/reset
    // glue. Bridge net names match firesim_qts canonical
    // (ip2uio_*/uio2ip_*/cafu2ip_*/ip2cafu_* convention).
    //
    // The wrapper-local mc_top and mc_emif_avmm own both physical DDR channels.
    //
    // The wrapper owns both CAFU AXI master channels into the R-Tile. Rocket's
    // AXI master remains disconnected below.
    // ========================================================================
    ed_top_wrapper_typ2 ed_top_wrapper_typ2_inst (
        // Clocks
        .ip2hdm_clk                        (ip2hdm_clk),
        // Resets
        .ip2hdm_reset_n                    (ip2hdm_reset_n),
        .use_external_mc_status             (1'b0),
        .external_mc_status                 ('0),

        // MSI-X / PF config (R-Tile -> wrapper)
        .pf0_msix_enable                   (pf0_msix_enable),
        .pf0_msix_fn_mask                  (pf0_msix_fn_mask),
        .pf1_msix_enable                   (pf1_msix_enable),
        .pf1_msix_fn_mask                  (pf1_msix_fn_mask),
        .dev_serial_num                    (dev_serial_num),
        .dev_serial_num_valid              (dev_serial_num_valid),
        .pf0_max_payload_size              (pf0_max_payload_size),
        .pf0_max_read_request_size         (pf0_max_read_request_size),
        .pf0_bus_master_en                 (pf0_bus_master_en),
        .pf0_memory_access_en              (pf0_memory_access_en),
        .pf1_max_payload_size              (pf1_max_payload_size),
        .pf1_max_read_request_size         (pf1_max_read_request_size),
        .pf1_bus_master_en                 (pf1_bus_master_en),
        .pf1_memory_access_en              (pf1_memory_access_en),

        // CCV AFU configuration (R-Tile -> wrapper)
        .ccv_afu_conf_base_addr_high       (ccv_afu_conf_base_addr_high),
        .ccv_afu_conf_base_addr_high_valid (ccv_afu_conf_base_addr_high_valid),
        .ccv_afu_conf_base_addr_low        (ccv_afu_conf_base_addr_low),
        .ccv_afu_conf_base_addr_low_valid  (ccv_afu_conf_base_addr_low_valid),

        // ====================================================================
        // AXI4 Master 0 (wrapper afu_top drives, R-Tile cafu_aximm0 consumes)
        // Response side is closed back from R-Tile ip2cafu_aximm0_*.
        // ====================================================================
        .axi0_awid                         (cafu2ip_aximm0_awid),
        .axi0_awaddr                       (cafu2ip_aximm0_awaddr),
        .axi0_awlen                        (cafu2ip_aximm0_awlen),
        .axi0_awsize                       (cafu2ip_aximm0_awsize),
        .axi0_awburst                      (cafu2ip_aximm0_awburst),
        .axi0_awprot                       (cafu2ip_aximm0_awprot),
        .axi0_awqos                        (cafu2ip_aximm0_awqos),
        .axi0_awuser                       (cafu2ip_aximm0_awuser),
        .axi0_awvalid                      (cafu2ip_aximm0_awvalid),
        .axi0_awcache                      (cafu2ip_aximm0_awcache),
        .axi0_awlock                       (cafu2ip_aximm0_awlock),
        .axi0_awregion                     (cafu2ip_aximm0_awregion),
        .axi0_awatop                       (cafu2ip_aximm0_awatop),
        .axi0_awready                      (ip2cafu_aximm0_awready),

        .axi0_wdata                        (cafu2ip_aximm0_wdata),
        .axi0_wstrb                        (cafu2ip_aximm0_wstrb),
        .axi0_wlast                        (cafu2ip_aximm0_wlast),
        .axi0_wuser                        (cafu2ip_aximm0_wuser),
        .axi0_wvalid                       (cafu2ip_aximm0_wvalid),
        .axi0_wready                       (ip2cafu_aximm0_wready),

        .axi0_bid                          (ip2cafu_aximm0_bid),
        .axi0_bresp                        (ip2cafu_aximm0_bresp),
        .axi0_buser                        (ip2cafu_aximm0_buser),
        .axi0_bvalid                       (ip2cafu_aximm0_bvalid),
        .axi0_bready                       (cafu2ip_aximm0_bready),

        .axi0_arid                         (cafu2ip_aximm0_arid),
        .axi0_araddr                       (cafu2ip_aximm0_araddr),
        .axi0_arlen                        (cafu2ip_aximm0_arlen),
        .axi0_arsize                       (cafu2ip_aximm0_arsize),
        .axi0_arburst                      (cafu2ip_aximm0_arburst),
        .axi0_arprot                       (cafu2ip_aximm0_arprot),
        .axi0_arqos                        (cafu2ip_aximm0_arqos),
        .axi0_aruser                       (cafu2ip_aximm0_aruser),
        .axi0_arvalid                      (cafu2ip_aximm0_arvalid),
        .axi0_arcache                      (cafu2ip_aximm0_arcache),
        .axi0_arlock                       (cafu2ip_aximm0_arlock),
        .axi0_arregion                     (cafu2ip_aximm0_arregion),
        .axi0_arready                      (ip2cafu_aximm0_arready),

        .axi0_rid                          (ip2cafu_aximm0_rid),
        .axi0_rdata                        (ip2cafu_aximm0_rdata),
        .axi0_rresp                        (ip2cafu_aximm0_rresp),
        .axi0_rlast                        (ip2cafu_aximm0_rlast),
        .axi0_ruser                        (ip2cafu_aximm0_ruser),
        .axi0_rvalid                       (ip2cafu_aximm0_rvalid),
        .axi0_rready                       (cafu2ip_aximm0_rready),

        // ====================================================================
        // AXI4 Master 1 (wrapper afu_top user-AFU port) — bridge nets;
        // R-Tile still bound to dma_*. Wrapper response inputs read dma_*.
        // ====================================================================
        .axi1_awid                         (cafu2ip_aximm1_awid),
        .axi1_awaddr                       (cafu2ip_aximm1_awaddr),
        .axi1_awlen                        (cafu2ip_aximm1_awlen),
        .axi1_awsize                       (cafu2ip_aximm1_awsize),
        .axi1_awburst                      (cafu2ip_aximm1_awburst),
        .axi1_awprot                       (cafu2ip_aximm1_awprot),
        .axi1_awqos                        (cafu2ip_aximm1_awqos),
        .axi1_awuser                       (cafu2ip_aximm1_awuser),
        .axi1_awvalid                      (cafu2ip_aximm1_awvalid),
        .axi1_awcache                      (cafu2ip_aximm1_awcache),
        .axi1_awlock                       (cafu2ip_aximm1_awlock),
        .axi1_awregion                     (cafu2ip_aximm1_awregion),
        .axi1_awatop                       (cafu2ip_aximm1_awatop),
        .axi1_awready                      (dma_awready),

        .axi1_wdata                        (cafu2ip_aximm1_wdata),
        .axi1_wstrb                        (cafu2ip_aximm1_wstrb),
        .axi1_wlast                        (cafu2ip_aximm1_wlast),
        .axi1_wuser                        (cafu2ip_aximm1_wuser),
        .axi1_wvalid                       (cafu2ip_aximm1_wvalid),
        .axi1_wready                       (dma_wready),

        .axi1_bid                          (dma_bid),
        .axi1_bresp                        (dma_bresp),
        .axi1_buser                        (4'h0),       // R-Tile ip2cafu_aximm1_buser left open in vortex; tie wrapper response to 0
        .axi1_bvalid                       (dma_bvalid),
        .axi1_bready                       (cafu2ip_aximm1_bready),

        .axi1_arid                         (cafu2ip_aximm1_arid),
        .axi1_araddr                       (cafu2ip_aximm1_araddr),
        .axi1_arlen                        (cafu2ip_aximm1_arlen),
        .axi1_arsize                       (cafu2ip_aximm1_arsize),
        .axi1_arburst                      (cafu2ip_aximm1_arburst),
        .axi1_arprot                       (cafu2ip_aximm1_arprot),
        .axi1_arqos                        (cafu2ip_aximm1_arqos),
        .axi1_aruser                       (cafu2ip_aximm1_aruser),
        .axi1_arvalid                      (cafu2ip_aximm1_arvalid),
        .axi1_arcache                      (cafu2ip_aximm1_arcache),
        .axi1_arlock                       (cafu2ip_aximm1_arlock),
        .axi1_arregion                     (cafu2ip_aximm1_arregion),
        .axi1_arready                      (dma_arready),

        .axi1_rid                          (dma_rid),
        .axi1_rdata                        (dma_rdata),
        .axi1_rresp                        (dma_rresp),
        .axi1_rlast                        (dma_rlast),
        .axi1_ruser                        (2'b00),      // R-Tile ip2cafu_aximm1_ruser unused in vortex; tie to 0
        .axi1_rvalid                       (dma_rvalid),
        .axi1_rready                       (cafu2ip_aximm1_rready),

        // ====================================================================
        // AXI-ST coherency interface (R-Tile -> wrapper)
        // ====================================================================
        .ip2cafu_axistd0_tvalid            (ip2cafu_axistd0_tvalid),
        .ip2cafu_axistd0_tdata             (ip2cafu_axistd0_tdata),
        .ip2cafu_axistd0_tstrb             (ip2cafu_axistd0_tstrb),
        .ip2cafu_axistd0_tdest             (ip2cafu_axistd0_tdest),
        .ip2cafu_axistd0_tkeep             (ip2cafu_axistd0_tkeep),
        .ip2cafu_axistd0_tlast             (ip2cafu_axistd0_tlast),
        .ip2cafu_axistd0_tid               (ip2cafu_axistd0_tid),
        .ip2cafu_axistd0_tuser             (ip2cafu_axistd0_tuser),
        .cafu2ip_axistd0_tready            (cafu2ip_axistd0_tready),
        .ip2cafu_axisth0_tvalid            (ip2cafu_axisth0_tvalid),
        .ip2cafu_axisth0_tdata             (ip2cafu_axisth0_tdata),
        .ip2cafu_axisth0_tstrb             (ip2cafu_axisth0_tstrb),
        .ip2cafu_axisth0_tdest             (ip2cafu_axisth0_tdest),
        .ip2cafu_axisth0_tkeep             (ip2cafu_axisth0_tkeep),
        .ip2cafu_axisth0_tlast             (ip2cafu_axisth0_tlast),
        .ip2cafu_axisth0_tid               (ip2cafu_axisth0_tid),
        .ip2cafu_axisth0_tuser             (ip2cafu_axisth0_tuser),
        .cafu2ip_axisth0_tready            (cafu2ip_axisth0_tready),
        .ip2cafu_axistd1_tvalid            (ip2cafu_axistd1_tvalid),
        .ip2cafu_axistd1_tdata             (ip2cafu_axistd1_tdata),
        .ip2cafu_axistd1_tstrb             (ip2cafu_axistd1_tstrb),
        .ip2cafu_axistd1_tdest             (ip2cafu_axistd1_tdest),
        .ip2cafu_axistd1_tkeep             (ip2cafu_axistd1_tkeep),
        .ip2cafu_axistd1_tlast             (ip2cafu_axistd1_tlast),
        .ip2cafu_axistd1_tid               (ip2cafu_axistd1_tid),
        .ip2cafu_axistd1_tuser             (ip2cafu_axistd1_tuser),
        .cafu2ip_axistd1_tready            (cafu2ip_axistd1_tready),
        .ip2cafu_axisth1_tvalid            (ip2cafu_axisth1_tvalid),
        .ip2cafu_axisth1_tdata             (ip2cafu_axisth1_tdata),
        .ip2cafu_axisth1_tstrb             (ip2cafu_axisth1_tstrb),
        .ip2cafu_axisth1_tdest             (ip2cafu_axisth1_tdest),
        .ip2cafu_axisth1_tkeep             (ip2cafu_axisth1_tkeep),
        .ip2cafu_axisth1_tlast             (ip2cafu_axisth1_tlast),
        .ip2cafu_axisth1_tid               (ip2cafu_axisth1_tid),
        .ip2cafu_axisth1_tuser             (ip2cafu_axisth1_tuser),
        .cafu2ip_axisth1_tready            (cafu2ip_axisth1_tready),

        // CSR DVSEC config (wrapper drives cafu2ip, R-Tile drives ip2cafu)
        .cafu2ip_csr0_cfg_if               (cafu2ip_csr0_cfg_if),
        .ip2cafu_csr0_cfg_if               (ip2cafu_csr0_cfg_if),

        // Quiesce + CXL reset handshake (wrapper-driven)
        .ip2cafu_quiesce_req               (ip2cafu_quiesce_req),
        .cafu2ip_quiesce_ack               (cafu2ip_quiesce_ack),
        .usr2ip_cxlreset_initiate          (usr2ip_cxlreset_initiate),
        .ip2usr_cxlreset_req               (ip2usr_cxlreset_req),
        .usr2ip_cxlreset_ack               (usr2ip_cxlreset_ack),
        .ip2usr_cxlreset_error             (ip2usr_cxlreset_error),
        .ip2usr_cxlreset_complete          (ip2usr_cxlreset_complete),

        // GPF Phase 2 handshake — wrapper port names use _i / _o
        .ip2usr_gpf_ph2_req_i              (ip2usr_gpf_ph2_req_o),
        .usr2ip_gpf_ph2_ack_o              (usr2ip_gpf_ph2_ack_i),

        // Cache eviction policy
        .usr2ip_cache_evict_policy         (usr2ip_cache_evict_policy),

        // CAFU AVMM — wrapper drives readdata/waitrequest, R-Tile drives addr/data
        .ip2cafu_avmm_clk                  (ip2cafu_avmm_clk),
        .ip2cafu_avmm_rstn                 (ip2cafu_avmm_rstn),
        .cafu2ip_avmm_waitrequest          (wrapper_cafu2ip_avmm_waitrequest),
        .cafu2ip_avmm_readdata             (wrapper_cafu2ip_avmm_readdata),
        .cafu2ip_avmm_readdatavalid        (wrapper_cafu2ip_avmm_readdatavalid),
        .ip2cafu_avmm_writedata            (ip2cafu_avmm_writedata),
        .ip2cafu_avmm_poison               (ip2cafu_avmm_poison),
        .ip2cafu_avmm_address              (ip2cafu_avmm_address),
        .ip2cafu_avmm_write                (ip2cafu_avmm_write),
        .ip2cafu_avmm_read                 (ip2cafu_avmm_read),
        .ip2cafu_avmm_byteenable           (ip2cafu_avmm_byteenable),

        // intel_cxl_pio_ed_top — UIO RX/TX 4-segment AVST
        // Wrapper input port names (header/payload/tlp_prfx) map to bridge nets
        // (hdr/data/prefix) declared in Task 3 per the canonical convention.
        .ed_rx_st0_bar_i                   (ip2uio_rx_st0_bar),
        .ed_rx_st1_bar_i                   (ip2uio_rx_st1_bar),
        .ed_rx_st2_bar_i                   (ip2uio_rx_st2_bar),
        .ed_rx_st3_bar_i                   (ip2uio_rx_st3_bar),
        .ed_rx_st0_eop_i                   (ip2uio_rx_st0_eop),
        .ed_rx_st1_eop_i                   (ip2uio_rx_st1_eop),
        .ed_rx_st2_eop_i                   (ip2uio_rx_st2_eop),
        .ed_rx_st3_eop_i                   (ip2uio_rx_st3_eop),
        .ed_rx_st0_header_i                (ip2uio_rx_st0_hdr),
        .ed_rx_st1_header_i                (ip2uio_rx_st1_hdr),
        .ed_rx_st2_header_i                (ip2uio_rx_st2_hdr),
        .ed_rx_st3_header_i                (ip2uio_rx_st3_hdr),
        .ed_rx_st0_payload_i               (ip2uio_rx_st0_data),
        .ed_rx_st1_payload_i               (ip2uio_rx_st1_data),
        .ed_rx_st2_payload_i               (ip2uio_rx_st2_data),
        .ed_rx_st3_payload_i               (ip2uio_rx_st3_data),
        .ed_rx_st0_sop_i                   (ip2uio_rx_st0_sop),
        .ed_rx_st1_sop_i                   (ip2uio_rx_st1_sop),
        .ed_rx_st2_sop_i                   (ip2uio_rx_st2_sop),
        .ed_rx_st3_sop_i                   (ip2uio_rx_st3_sop),
        .ed_rx_st0_hvalid_i                (ip2uio_rx_st0_hvalid),
        .ed_rx_st1_hvalid_i                (ip2uio_rx_st1_hvalid),
        .ed_rx_st2_hvalid_i                (ip2uio_rx_st2_hvalid),
        .ed_rx_st3_hvalid_i                (ip2uio_rx_st3_hvalid),
        .ed_rx_st0_dvalid_i                (ip2uio_rx_st0_dvalid),
        .ed_rx_st1_dvalid_i                (ip2uio_rx_st1_dvalid),
        .ed_rx_st2_dvalid_i                (ip2uio_rx_st2_dvalid),
        .ed_rx_st3_dvalid_i                (ip2uio_rx_st3_dvalid),
        .ed_rx_st0_pvalid_i                (ip2uio_rx_st0_pvalid),
        .ed_rx_st1_pvalid_i                (ip2uio_rx_st1_pvalid),
        .ed_rx_st2_pvalid_i                (ip2uio_rx_st2_pvalid),
        .ed_rx_st3_pvalid_i                (ip2uio_rx_st3_pvalid),
        .ed_rx_st0_empty_i                 (ip2uio_rx_st0_empty),
        .ed_rx_st1_empty_i                 (ip2uio_rx_st1_empty),
        .ed_rx_st2_empty_i                 (ip2uio_rx_st2_empty),
        .ed_rx_st3_empty_i                 (ip2uio_rx_st3_empty),
        .ed_rx_st0_pfnum_i                 (ip2uio_rx_st0_pfnum),
        .ed_rx_st1_pfnum_i                 (ip2uio_rx_st1_pfnum),
        .ed_rx_st2_pfnum_i                 (ip2uio_rx_st2_pfnum),
        .ed_rx_st3_pfnum_i                 (ip2uio_rx_st3_pfnum),
        .ed_rx_st0_tlp_prfx_i              (ip2uio_rx_st0_prefix),
        .ed_rx_st1_tlp_prfx_i              (ip2uio_rx_st1_prefix),
        .ed_rx_st2_tlp_prfx_i              (ip2uio_rx_st2_prefix),
        .ed_rx_st3_tlp_prfx_i              (ip2uio_rx_st3_prefix),
        .ed_rx_st0_data_parity_i           (ip2uio_rx_st0_data_parity),
        .ed_rx_st0_hdr_parity_i            (ip2uio_rx_st0_hdr_parity),
        .ed_rx_st0_tlp_prfx_parity_i       (ip2uio_rx_st0_prefix_parity),
        .ed_rx_st0_misc_parity_i           (ip2uio_rx_st0_misc_parity),
        .ed_rx_st1_data_parity_i           (ip2uio_rx_st1_data_parity),
        .ed_rx_st1_hdr_parity_i            (ip2uio_rx_st1_hdr_parity),
        .ed_rx_st1_tlp_prfx_parity_i       (ip2uio_rx_st1_prefix_parity),
        .ed_rx_st1_misc_parity_i           (ip2uio_rx_st1_misc_parity),
        .ed_rx_st2_data_parity_i           (ip2uio_rx_st2_data_parity),
        .ed_rx_st2_hdr_parity_i            (ip2uio_rx_st2_hdr_parity),
        .ed_rx_st2_tlp_prfx_parity_i       (ip2uio_rx_st2_prefix_parity),
        .ed_rx_st2_misc_parity_i           (ip2uio_rx_st2_misc_parity),
        .ed_rx_st3_data_parity_i           (ip2uio_rx_st3_data_parity),
        .ed_rx_st3_hdr_parity_i            (ip2uio_rx_st3_hdr_parity),
        .ed_rx_st3_tlp_prfx_parity_i       (ip2uio_rx_st3_prefix_parity),
        .ed_rx_st3_misc_parity_i           (ip2uio_rx_st3_misc_parity),
        .ed_rx_bus_number                  (ip2uio_bus_number),
        .ed_rx_device_number               (ip2uio_device_number),
        .ed_rx_function_number             (3'd0),                       // hardcoded per canonical (no R-Tile output)

        .ed_rx_st_ready_o                  (usr_rx_st_ready),

        // Wrapper clock/reset outputs
        .ed_clk                            (usr_clk),
        .ed_rst_n                          (usr_rst_n),

        // UIO TX (wrapper -> R-Tile)
        .ed_tx_st0_eop_o                   (uio2ip_tx_st0_eop),
        .ed_tx_st1_eop_o                   (uio2ip_tx_st1_eop),
        .ed_tx_st2_eop_o                   (uio2ip_tx_st2_eop),
        .ed_tx_st3_eop_o                   (uio2ip_tx_st3_eop),
        .ed_tx_st0_header_o                (uio2ip_tx_st0_hdr),
        .ed_tx_st1_header_o                (uio2ip_tx_st1_hdr),
        .ed_tx_st2_header_o                (uio2ip_tx_st2_hdr),
        .ed_tx_st3_header_o                (uio2ip_tx_st3_hdr),
        .ed_tx_st0_prefix_o                (uio2ip_tx_st0_prefix),
        .ed_tx_st1_prefix_o                (uio2ip_tx_st1_prefix),
        .ed_tx_st2_prefix_o                (uio2ip_tx_st2_prefix),
        .ed_tx_st3_prefix_o                (uio2ip_tx_st3_prefix),
        .ed_tx_st0_payload_o               (uio2ip_tx_st0_data),
        .ed_tx_st1_payload_o               (uio2ip_tx_st1_data),
        .ed_tx_st2_payload_o               (uio2ip_tx_st2_data),
        .ed_tx_st3_payload_o               (uio2ip_tx_st3_data),
        .ed_tx_st0_sop_o                   (uio2ip_tx_st0_sop),
        .ed_tx_st1_sop_o                   (uio2ip_tx_st1_sop),
        .ed_tx_st2_sop_o                   (uio2ip_tx_st2_sop),
        .ed_tx_st3_sop_o                   (uio2ip_tx_st3_sop),
        .ed_tx_st0_dvalid_o                (uio2ip_tx_st0_dvalid),
        .ed_tx_st1_dvalid_o                (uio2ip_tx_st1_dvalid),
        .ed_tx_st2_dvalid_o                (uio2ip_tx_st2_dvalid),
        .ed_tx_st3_dvalid_o                (uio2ip_tx_st3_dvalid),
        .ed_tx_st0_pvalid_o                (uio2ip_tx_st0_pvalid),
        .ed_tx_st1_pvalid_o                (uio2ip_tx_st1_pvalid),
        .ed_tx_st2_pvalid_o                (uio2ip_tx_st2_pvalid),
        .ed_tx_st3_pvalid_o                (uio2ip_tx_st3_pvalid),
        .ed_tx_st0_hvalid_o                (uio2ip_tx_st0_hvalid),
        .ed_tx_st1_hvalid_o                (uio2ip_tx_st1_hvalid),
        .ed_tx_st2_hvalid_o                (uio2ip_tx_st2_hvalid),
        .ed_tx_st3_hvalid_o                (uio2ip_tx_st3_hvalid),
        .ed_tx_st0_data_parity             (uio2ip_tx_st0_data_parity),
        .ed_tx_st0_hdr_parity              (uio2ip_tx_st0_hdr_parity),
        .ed_tx_st0_prefix_parity           (uio2ip_tx_st0_prefix_parity),
        .ed_tx_st0_empty                   (uio2ip_tx_st0_empty),
        .ed_tx_st0_misc_parity             (uio2ip_tx_st0_misc_parity),
        .ed_tx_st1_data_parity             (uio2ip_tx_st1_data_parity),
        .ed_tx_st1_hdr_parity              (uio2ip_tx_st1_hdr_parity),
        .ed_tx_st1_prefix_parity           (uio2ip_tx_st1_prefix_parity),
        .ed_tx_st1_empty                   (uio2ip_tx_st1_empty),
        .ed_tx_st1_misc_parity             (uio2ip_tx_st1_misc_parity),
        .ed_tx_st2_data_parity             (uio2ip_tx_st2_data_parity),
        .ed_tx_st2_hdr_parity              (uio2ip_tx_st2_hdr_parity),
        .ed_tx_st2_prefix_parity           (uio2ip_tx_st2_prefix_parity),
        .ed_tx_st2_empty                   (uio2ip_tx_st2_empty),
        .ed_tx_st2_misc_parity             (uio2ip_tx_st2_misc_parity),
        .ed_tx_st3_data_parity             (uio2ip_tx_st3_data_parity),
        .ed_tx_st3_hdr_parity              (uio2ip_tx_st3_hdr_parity),
        .ed_tx_st3_prefix_parity           (uio2ip_tx_st3_prefix_parity),
        .ed_tx_st3_empty                   (uio2ip_tx_st3_empty),
        .ed_tx_st3_misc_parity             (uio2ip_tx_st3_misc_parity),
        .ed_tx_st_ready_i                  (ip2uio_tx_ready),

        // RX credit (wrapper drives uio2ip, R-Tile drives ip2uio ack).
        // Wrapper uses lowercase port names; bridge nets use capital Hcrdt.
        .rx_st_hcrdt_update_o              (uio2ip_rx_st_Hcrdt_update),
        .rx_st_hcrdt_update_cnt_o          (uio2ip_rx_st_Hcrdt_update_cnt),
        .rx_st_hcrdt_init_o                (uio2ip_rx_st_Hcrdt_init),
        .rx_st_hcrdt_init_ack_i            (ip2uio_rx_st_Hcrdt_init_ack),
        .rx_st_dcrdt_update_o              (uio2ip_rx_st_Dcrdt_update),
        .rx_st_dcrdt_update_cnt_o          (uio2ip_rx_st_Dcrdt_update_cnt),
        .rx_st_dcrdt_init_o                (uio2ip_rx_st_Dcrdt_init),
        .rx_st_dcrdt_init_ack_i            (ip2uio_rx_st_Dcrdt_init_ack),

        // TX credit (R-Tile drives ip2uio update/init, wrapper drives ack)
        .tx_st_hcrdt_update_i              (ip2uio_tx_st_Hcrdt_update),
        .tx_st_hcrdt_update_cnt_i          (ip2uio_tx_st_Hcrdt_update_cnt),
        .tx_st_hcrdt_init_i                (ip2uio_tx_st_Hcrdt_init),
        .tx_st_hcrdt_init_ack_o            (uio2ip_tx_st_Hcrdt_init_ack),
        .tx_st_dcrdt_update_i              (ip2uio_tx_st_Dcrdt_update),
        .tx_st_dcrdt_update_cnt_i          (ip2uio_tx_st_Dcrdt_update_cnt),
        .tx_st_dcrdt_init_i                (ip2uio_tx_st_Dcrdt_init),
        .tx_st_dcrdt_init_ack_o            (uio2ip_tx_st_Dcrdt_init_ack),

        // Passthrough
        .ed_rx_st0_passthrough_i           (ip2uio_rx_st0_passthrough),
        .ed_rx_st1_passthrough_i           (ip2uio_rx_st1_passthrough),
        .ed_rx_st2_passthrough_i           (ip2uio_rx_st2_passthrough),
        .ed_rx_st3_passthrough_i           (ip2uio_rx_st3_passthrough),

        // App err / AER
        .usr2ip_app_err_valid              (usr2ip_app_err_valid),
        .usr2ip_app_err_hdr                (usr2ip_app_err_hdr),
        .usr2ip_app_err_info               (usr2ip_app_err_info),
        .usr2ip_app_err_func_num           (usr2ip_app_err_func_num),
        .ip2usr_app_err_ready              (ip2usr_app_err_ready),
        .ip2usr_aermsg_correctable_valid   (ip2usr_aermsg_correctable_valid),
        .ip2usr_aermsg_uncorrectable_valid (ip2usr_aermsg_uncorrectable_valid),
        .ip2usr_aermsg_res                 (ip2usr_aermsg_res),
        .ip2usr_aermsg_bts                 (ip2usr_aermsg_bts),
        .ip2usr_aermsg_bds                 (ip2usr_aermsg_bds),
        .ip2usr_aermsg_rrs                 (ip2usr_aermsg_rrs),
        .ip2usr_aermsg_rtts                (ip2usr_aermsg_rtts),
        .ip2usr_aermsg_anes                (ip2usr_aermsg_anes),
        .ip2usr_aermsg_cies                (ip2usr_aermsg_cies),
        .ip2usr_aermsg_hlos                (ip2usr_aermsg_hlos),
        .ip2usr_aermsg_fmt                 (ip2usr_aermsg_fmt),
        .ip2usr_aermsg_type                (ip2usr_aermsg_type),
        .ip2usr_aermsg_tc                  (ip2usr_aermsg_tc),
        .ip2usr_aermsg_ido                 (ip2usr_aermsg_ido),
        .ip2usr_aermsg_th                  (ip2usr_aermsg_th),
        .ip2usr_aermsg_td                  (ip2usr_aermsg_td),
        .ip2usr_aermsg_ep                  (ip2usr_aermsg_ep),
        .ip2usr_aermsg_ro                  (ip2usr_aermsg_ro),
        .ip2usr_aermsg_ns                  (ip2usr_aermsg_ns),
        .ip2usr_aermsg_at                  (ip2usr_aermsg_at),
        .ip2usr_aermsg_length              (ip2usr_aermsg_length),
        .ip2usr_aermsg_header              (ip2usr_aermsg_header),
        .ip2usr_aermsg_und                 (ip2usr_aermsg_und),
        .ip2usr_aermsg_anf                 (ip2usr_aermsg_anf),
        .ip2usr_aermsg_dlpes               (ip2usr_aermsg_dlpes),
        .ip2usr_aermsg_sdes                (ip2usr_aermsg_sdes),
        .ip2usr_aermsg_fep                 (ip2usr_aermsg_fep),
        .ip2usr_aermsg_pts                 (ip2usr_aermsg_pts),
        .ip2usr_aermsg_fcpes               (ip2usr_aermsg_fcpes),
        .ip2usr_aermsg_cts                 (ip2usr_aermsg_cts),
        .ip2usr_aermsg_cas                 (ip2usr_aermsg_cas),
        .ip2usr_aermsg_ucs                 (ip2usr_aermsg_ucs),
        .ip2usr_aermsg_ros                 (ip2usr_aermsg_ros),
        .ip2usr_aermsg_mts                 (ip2usr_aermsg_mts),
        .ip2usr_aermsg_uies                (ip2usr_aermsg_uies),
        .ip2usr_aermsg_mbts                (ip2usr_aermsg_mbts),
        .ip2usr_aermsg_aebs                (ip2usr_aermsg_aebs),
        .ip2usr_aermsg_tpbes               (ip2usr_aermsg_tpbes),
        .ip2usr_aermsg_ees                 (ip2usr_aermsg_ees),
        .ip2usr_aermsg_ures                (ip2usr_aermsg_ures),
        .ip2usr_aermsg_avs                 (ip2usr_aermsg_avs),
        .ip2usr_serr_out                   (ip2usr_serr_out),

        // Debug AVMM
        .ip2usr_debug_waitrequest          (ip2usr_debug_waitrequest),
        .ip2usr_debug_readdata             (ip2usr_debug_readdata),
        .ip2usr_debug_readdatavalid        (ip2usr_debug_readdatavalid),
        .usr2ip_debug_writedata            (usr2ip_debug_writedata),
        .usr2ip_debug_address              (usr2ip_debug_address),
        .usr2ip_debug_write                (usr2ip_debug_write),
        .usr2ip_debug_read                 (usr2ip_debug_read),
        .usr2ip_debug_byteenable           (usr2ip_debug_byteenable),

        // mc_top — wrapper drives mc2ip_* as outputs. Connect to bridge
        // nets that are routed into the R-Tile separately; the R-Tile
        // retains vortex's emif-derived inputs (see u_cxl_ip above).
        .mc2ip_memsize                     (wrapper_mc2ip_memsize),
        .usr2ip_qos_devload                (usr2ip_qos_devload),
        .mc2ip_0_sr_status                 (wrapper_mc2ip_0_sr_status),
        .mc2ip_1_sr_status                 (wrapper_mc2ip_1_sr_status),

         // HDM AXI4 channel 0: secured writes and gated reads terminate in
         // the wrapper-local mc_top.
         .ip2hdm_aximm0_awvalid             (mc_ip2hdm_awvalid[0]),
         .ip2hdm_aximm0_awid                (mc_ip2hdm_awid[0]),
         .ip2hdm_aximm0_awaddr              (mc_ip2hdm_awaddr[0]),
         .ip2hdm_aximm0_awlen               (mc_ip2hdm_awlen[0]),
         .ip2hdm_aximm0_awregion            (mc_ip2hdm_awregion[0]),
         .ip2hdm_aximm0_awuser              (mc_ip2hdm_awuser[0]),
         .ip2hdm_aximm0_awsize              (mc_ip2hdm_awsize[0]),
         .ip2hdm_aximm0_awburst             (mc_ip2hdm_awburst[0]),
         .ip2hdm_aximm0_awprot              (mc_ip2hdm_awprot[0]),
         .ip2hdm_aximm0_awqos               (mc_ip2hdm_awqos[0]),
         .ip2hdm_aximm0_awcache             (mc_ip2hdm_awcache[0]),
         .ip2hdm_aximm0_awlock              (mc_ip2hdm_awlock[0]),
         .hdm2ip_aximm0_awready             (mc_hdm2ip_awready[0]),
         .ip2hdm_aximm0_wvalid              (mc_ip2hdm_wvalid[0]),
         .ip2hdm_aximm0_wdata               (mc_ip2hdm_wdata[0]),
         .ip2hdm_aximm0_wstrb               (mc_ip2hdm_wstrb[0]),
         .ip2hdm_aximm0_wlast               (mc_ip2hdm_wlast[0]),
         .ip2hdm_aximm0_wuser               (mc_ip2hdm_wuser[0]),
         .hdm2ip_aximm0_wready              (mc_hdm2ip_wready[0]),
         .hdm2ip_aximm0_bvalid              (mc_hdm2ip_bvalid[0]),
         .hdm2ip_aximm0_bid                 (mc_hdm2ip_bid[0]),
         .hdm2ip_aximm0_buser               (mc_hdm2ip_buser[0]),
         .hdm2ip_aximm0_bresp               (mc_hdm2ip_bresp[0]),
         .ip2hdm_aximm0_bready              (mc_ip2hdm_bready[0]),
         .ip2hdm_aximm0_arvalid             (mc_ip2hdm_arvalid[0]),
         .ip2hdm_aximm0_arid                (mc_ip2hdm_arid[0]),
         .ip2hdm_aximm0_araddr              (mc_ip2hdm_araddr[0]),
         .ip2hdm_aximm0_arlen               (mc_ip2hdm_arlen[0]),
         .ip2hdm_aximm0_arregion            (mc_ip2hdm_arregion[0]),
         .ip2hdm_aximm0_aruser              (mc_ip2hdm_aruser[0]),
         .ip2hdm_aximm0_arsize              (mc_ip2hdm_arsize[0]),
         .ip2hdm_aximm0_arburst             (mc_ip2hdm_arburst[0]),
         .ip2hdm_aximm0_arprot              (mc_ip2hdm_arprot[0]),
         .ip2hdm_aximm0_arqos               (mc_ip2hdm_arqos[0]),
         .ip2hdm_aximm0_arcache             (mc_ip2hdm_arcache[0]),
         .ip2hdm_aximm0_arlock              (mc_ip2hdm_arlock[0]),
         .hdm2ip_aximm0_arready             (mc_hdm2ip_arready[0]),
         .hdm2ip_aximm0_rvalid              (mc_hdm2ip_rvalid[0]),
         .hdm2ip_aximm0_rlast               (mc_hdm2ip_rlast[0]),
         .hdm2ip_aximm0_rid                 (mc_hdm2ip_rid[0]),
         .hdm2ip_aximm0_rdata               (mc_hdm2ip_rdata[0]),
         .hdm2ip_aximm0_ruser               (mc_hdm2ip_ruser[0]),
         .hdm2ip_aximm0_rresp               (mc_hdm2ip_rresp[0]),
         .ip2hdm_aximm0_rready              (mc_ip2hdm_rready[0]),

         // HDM AXI4 channel 1 uses the same secured wrapper-local path.
         .ip2hdm_aximm1_awvalid             (mc_ip2hdm_awvalid[1]),
         .ip2hdm_aximm1_awid                (mc_ip2hdm_awid[1]),
         .ip2hdm_aximm1_awaddr              (mc_ip2hdm_awaddr[1]),
         .ip2hdm_aximm1_awlen               (mc_ip2hdm_awlen[1]),
         .ip2hdm_aximm1_awregion            (mc_ip2hdm_awregion[1]),
         .ip2hdm_aximm1_awuser              (mc_ip2hdm_awuser[1]),
         .ip2hdm_aximm1_awsize              (mc_ip2hdm_awsize[1]),
         .ip2hdm_aximm1_awburst             (mc_ip2hdm_awburst[1]),
         .ip2hdm_aximm1_awprot              (mc_ip2hdm_awprot[1]),
         .ip2hdm_aximm1_awqos               (mc_ip2hdm_awqos[1]),
         .ip2hdm_aximm1_awcache             (mc_ip2hdm_awcache[1]),
         .ip2hdm_aximm1_awlock              (mc_ip2hdm_awlock[1]),
         .hdm2ip_aximm1_awready             (mc_hdm2ip_awready[1]),
         .ip2hdm_aximm1_wvalid              (mc_ip2hdm_wvalid[1]),
         .ip2hdm_aximm1_wdata               (mc_ip2hdm_wdata[1]),
         .ip2hdm_aximm1_wstrb               (mc_ip2hdm_wstrb[1]),
         .ip2hdm_aximm1_wlast               (mc_ip2hdm_wlast[1]),
         .ip2hdm_aximm1_wuser               (mc_ip2hdm_wuser[1]),
         .hdm2ip_aximm1_wready              (mc_hdm2ip_wready[1]),
         .hdm2ip_aximm1_bvalid              (mc_hdm2ip_bvalid[1]),
         .hdm2ip_aximm1_bid                 (mc_hdm2ip_bid[1]),
         .hdm2ip_aximm1_buser               (mc_hdm2ip_buser[1]),
         .hdm2ip_aximm1_bresp               (mc_hdm2ip_bresp[1]),
         .ip2hdm_aximm1_bready              (mc_ip2hdm_bready[1]),
         .ip2hdm_aximm1_arvalid             (mc_ip2hdm_arvalid[1]),
         .ip2hdm_aximm1_arid                (mc_ip2hdm_arid[1]),
         .ip2hdm_aximm1_araddr              (mc_ip2hdm_araddr[1]),
         .ip2hdm_aximm1_arlen               (mc_ip2hdm_arlen[1]),
         .ip2hdm_aximm1_arregion            (mc_ip2hdm_arregion[1]),
         .ip2hdm_aximm1_aruser              (mc_ip2hdm_aruser[1]),
         .ip2hdm_aximm1_arsize              (mc_ip2hdm_arsize[1]),
         .ip2hdm_aximm1_arburst             (mc_ip2hdm_arburst[1]),
         .ip2hdm_aximm1_arprot              (mc_ip2hdm_arprot[1]),
         .ip2hdm_aximm1_arqos               (mc_ip2hdm_arqos[1]),
         .ip2hdm_aximm1_arcache             (mc_ip2hdm_arcache[1]),
         .ip2hdm_aximm1_arlock              (mc_ip2hdm_arlock[1]),
         .hdm2ip_aximm1_arready             (mc_hdm2ip_arready[1]),
         .hdm2ip_aximm1_rvalid              (mc_hdm2ip_rvalid[1]),
         .hdm2ip_aximm1_rlast               (mc_hdm2ip_rlast[1]),
         .hdm2ip_aximm1_rid                 (mc_hdm2ip_rid[1]),
         .hdm2ip_aximm1_rdata               (mc_hdm2ip_rdata[1]),
         .hdm2ip_aximm1_ruser               (mc_hdm2ip_ruser[1]),
         .hdm2ip_aximm1_rresp               (mc_hdm2ip_rresp[1]),
         .ip2hdm_aximm1_rready              (mc_ip2hdm_rready[1]),

         // Physical DDR4 pins are owned by wrapper-local mc_emif_avmm.
         .mem_refclk                        (mem_refclk),
         .mem_ck                            (mem_ck),
         .mem_ck_n                          (mem_ck_n),
         .mem_a                             (mem_a),
         .mem_act_n                         (mem_act_n),
         .mem_ba                            (mem_ba),
         .mem_bg                            (mem_bg),
         .mem_cke                           (mem_cke),
         .mem_cs_n                          (mem_cs_n),
         .mem_odt                           (mem_odt),
         .mem_reset_n                       (mem_reset_n),
         .mem_par                           (mem_par),
         .mem_oct_rzqin                     (mem_oct_rzqin),
         .mem_alert_n                       (mem_alert_n),
         .mem_dqs                           (mem_dqs),
         .mem_dqs_n                         (mem_dqs_n),
         .mem_dq                            (mem_dq)
`ifdef ENABLE_DDR_DBI_PINS
         , .mem_dbi_n                       (mem_dbi_n)
`endif
    );

     // ========================================================================
     // HDM data path: host CXL.mem is backed by the IA-780i DDR4 controllers.
     // GPU pull remains disabled until a separate post-boot crypto/P2P path is
     // added; it must not be the backing store for the advertised CXL.mem HDM.
     // ========================================================================
     logic iopmp_write_grant_cxl, iopmp_write_deny_cxl;
     logic iopmp_read_grant_cxl, iopmp_read_deny_cxl;

     assign pull_stream_valid = 1'b0;
    assign pull_stream_data  = 64'h0;

`ifdef CXLTEE_NATIVE_HDM0
    logic [1:0] native_ingress_write_pending, native_ingress_read_pending;
    logic [1:0] native_rd_arvalid;
    logic [1:0] native_rd_arready;
    logic [1:0][7:0] native_rd_arid;
    logic [1:0][51:0] native_rd_araddr;
    logic [1:0][9:0] native_rd_arlen;
    logic [1:0][3:0] native_rd_arregion;
    logic [1:0] native_rd_aruser;
    logic [1:0][2:0] native_rd_arsize;
    logic [1:0][1:0] native_rd_arburst;
    logic [1:0][2:0] native_rd_arprot;
    logic [1:0][3:0] native_rd_arqos;
    logic [1:0][3:0] native_rd_arcache;
    logic [1:0][1:0] native_rd_arlock;
    logic [1:0] native_rd_rready;
    logic [1:0] native_rd_rvalid;
    logic [1:0][7:0] native_rd_rid;
    logic [1:0][511:0] native_rd_rdata;
    logic [1:0][1:0] native_rd_rresp;
    logic [1:0] native_rd_rlast;
    logic [1:0] native_rd_ruser;
    logic [7:0] native_mc_awid;
    logic [51:0] native_mc_awaddr;
    logic [9:0] native_mc_awlen;
    logic [2:0] native_mc_awsize;
    logic [1:0] native_mc_awburst;
    logic native_mc_awvalid;
    logic native_mc_awready;
    logic [511:0] native_mc_wdata;
    logic [63:0] native_mc_wstrb;
    logic native_mc_wlast;
    logic native_mc_wvalid;
    logic native_mc_wready;
    logic [7:0] native_mc_bid;
    logic [1:0] native_mc_bresp;
    logic native_mc_bvalid;
    logic native_mc_bready;
    logic native_endpoint_busy, native_mc_busy, native_mc_protocol_error;
`endif
    cxltee_axi_admission_gate u_hdm0_admission (
        .clk                     (ip2hdm_clk),
        .rst_n                  (hdm0_guard_rst_n_sync),
        .write_decision_valid     (iopmp_write_decision_valid_cxl),
        .write_decision_grant     (iopmp_write_grant_cxl),
        .read_decision_valid      (iopmp_read_decision_valid_cxl),
        .read_decision_grant      (iopmp_read_grant_cxl),
        .s_awvalid               (hdm0_awvalid),
        .s_awready               (hdm0_awready),
        .s_awid                  (hdm0_awid),
        .s_awaddr                (hdm0_awaddr),
        .s_awlen                 (hdm0_awlen),
        .s_awsize                (hdm0_awsize),
        .s_awburst               (hdm0_awburst),
        .s_awprot                (hdm0_awprot),
        .s_awqos                 (hdm0_awqos),
        .s_awcache               (hdm0_awcache),
        .s_awlock                (hdm0_awlock),
        .s_awregion              (hdm0_awregion),
        .s_awuser                (hdm0_awuser),
        .s_wvalid                (hdm0_wvalid),
        .s_wready                (hdm0_wready),
        .s_wdata                 (hdm0_wdata),
        .s_wstrb                 (hdm0_wstrb),
        .s_wlast                 (hdm0_wlast),
        .s_wuser                 (hdm0_wuser),
        .s_bvalid                (hdm0_bvalid),
        .s_bready                (hdm0_bready),
        .s_bid                   (hdm0_bid),
        .s_bresp                 (hdm0_bresp),
        .s_buser                 (hdm0_buser),
        .s_arvalid               (hdm0_arvalid),
        .s_arready               (hdm0_arready),
        .s_arid                  (hdm0_arid),
        .s_araddr                (hdm0_araddr),
        .s_arlen                 (hdm0_arlen),
        .s_arsize                (hdm0_arsize),
        .s_arburst               (hdm0_arburst),
        .s_arprot                (hdm0_arprot),
        .s_arqos                 (hdm0_arqos),
        .s_arcache               (hdm0_arcache),
        .s_arlock                (hdm0_arlock),
        .s_arregion              (hdm0_arregion),
        .s_aruser                (hdm0_aruser),
        .s_rvalid                (hdm0_rvalid),
        .s_rready                (hdm0_rready),
        .s_rid                   (hdm0_rid),
        .s_rdata                 (hdm0_rdata),
        .s_rresp                 (hdm0_rresp),
        .s_rlast                 (hdm0_rlast),
        .s_ruser                 (hdm0_ruser),
        .m_awvalid               (secure_wr_awvalid),
        .m_awready               (secure_wr_awready),
        .m_awid                  (secure_wr_awid),
        .m_awaddr                (secure_wr_awaddr),
        .m_awlen                 (secure_wr_awlen),
        .m_awsize                (secure_wr_awsize),
        .m_awburst               (secure_wr_awburst),
        .m_awprot                (secure_wr_awprot),
        .m_awqos                 (secure_wr_awqos),
        .m_awcache               (secure_wr_awcache),
        .m_awlock                (secure_wr_awlock),
        .m_awregion              (secure_wr_awregion),
        .m_awuser                (secure_wr_awuser),
        .m_wvalid                (secure_wr_wvalid),
        .m_wready                (secure_wr_wready),
        .m_wdata                 (secure_wr_wdata),
        .m_wstrb                 (secure_wr_wstrb),
        .m_wlast                 (secure_wr_wlast),
        .m_wuser                 (secure_wr_wuser),
        .m_bvalid                (secure_wr_bvalid),
        .m_bready                (secure_wr_bready),
        .m_bid                   (secure_wr_bid),
        .m_bresp                 (secure_wr_bresp),
        .m_buser                 (secure_wr_buser),
`ifdef CXLTEE_NATIVE_HDM0
        .m_arvalid               (native_rd_arvalid[0]),
        .m_arready               (native_rd_arready[0]),
        .m_arid                  (native_rd_arid[0]),
        .m_araddr                (native_rd_araddr[0]),
        .m_arlen                 (native_rd_arlen[0]),
        .m_arsize                (native_rd_arsize[0]),
        .m_arburst               (native_rd_arburst[0]),
        .m_arprot                (native_rd_arprot[0]),
        .m_arqos                 (native_rd_arqos[0]),
        .m_arcache               (native_rd_arcache[0]),
        .m_arlock                (native_rd_arlock[0]),
        .m_arregion              (native_rd_arregion[0]),
        .m_aruser                (native_rd_aruser[0]),
        .m_rvalid                (native_rd_rvalid[0]),
        .m_rready                (native_rd_rready[0]),
        .m_rid                   (native_rd_rid[0]),
        .m_rdata                 (native_rd_rdata[0]),
        .m_rresp                 (native_rd_rresp[0]),
        .m_rlast                 (native_rd_rlast[0]),
        .m_ruser                 (native_rd_ruser[0]),
`else
        .m_arvalid               (mc_ip2hdm_arvalid[0]),
        .m_arready               (mc_hdm2ip_arready[0]),
        .m_arid                  (mc_ip2hdm_arid[0]),
        .m_araddr                (mc_ip2hdm_araddr[0]),
        .m_arlen                 (mc_ip2hdm_arlen[0]),
        .m_arsize                (mc_ip2hdm_arsize[0]),
        .m_arburst               (mc_ip2hdm_arburst[0]),
        .m_arprot                (mc_ip2hdm_arprot[0]),
        .m_arqos                 (mc_ip2hdm_arqos[0]),
        .m_arcache               (mc_ip2hdm_arcache[0]),
        .m_arlock                (mc_ip2hdm_arlock[0]),
        .m_arregion              (mc_ip2hdm_arregion[0]),
        .m_aruser                (mc_ip2hdm_aruser[0]),
        .m_rvalid                (mc_hdm2ip_rvalid[0]),
        .m_rready                (mc_ip2hdm_rready[0]),
        .m_rid                   (mc_hdm2ip_rid[0]),
        .m_rdata                 (mc_hdm2ip_rdata[0]),
        .m_rresp                 (mc_hdm2ip_rresp[0]),
        .m_rlast                 (mc_hdm2ip_rlast[0]),
        .m_ruser                 (mc_hdm2ip_ruser[0]),
`endif
`ifdef CXLTEE_NATIVE_HDM0
        .write_busy              (native_ingress_write_pending[0]),
`else
        .write_busy              (),
`endif
`ifdef CXLTEE_NATIVE_HDM0
        .read_busy               (native_ingress_read_pending[0])
`else
        .read_busy               ()
`endif
    );

    // Slice 1 is a real HDM data port, not a training-time stub.  Its
    // registered gate preserves the same rule as slice 0: CXL configuration
    // can enumerate before a session, but data is DECERR-completed until the
    // Rocket-installed policy and keys grant this transaction.
    cxltee_axi_admission_gate u_hdm1_admission (
        .clk                     (ip2hdm_clk),
        .rst_n                  (hdm1_guard_rst_n_sync),
        .write_decision_valid    (iopmp1_write_decision_valid_cxl),
        .write_decision_grant    (iopmp1_write_grant_cxl),
        .read_decision_valid     (iopmp1_read_decision_valid_cxl),
        .read_decision_grant     (iopmp1_read_grant_cxl),
        .s_awvalid               (hdm1_awvalid),
        .s_awready               (hdm1_awready),
        .s_awid                  (hdm1_awid),
        .s_awaddr                (hdm1_awaddr),
        .s_awlen                 (hdm1_awlen),
        .s_awsize                (hdm1_awsize),
        .s_awburst               (hdm1_awburst),
        .s_awprot                (hdm1_awprot),
        .s_awqos                 (hdm1_awqos),
        .s_awcache               (hdm1_awcache),
        .s_awlock                (hdm1_awlock),
        .s_awregion              (hdm1_awregion),
        .s_awuser                (hdm1_awuser),
        .s_wvalid                (hdm1_wvalid),
        .s_wready                (hdm1_wready),
        .s_wdata                 (hdm1_wdata),
        .s_wstrb                 (hdm1_wstrb),
        .s_wlast                 (hdm1_wlast),
        .s_wuser                 (hdm1_wuser),
        .s_bvalid                (hdm1_bvalid),
        .s_bready                (hdm1_bready),
        .s_bid                   (hdm1_bid),
        .s_bresp                 (hdm1_bresp),
        .s_buser                 (hdm1_buser),
        .s_arvalid               (hdm1_arvalid),
        .s_arready               (hdm1_arready),
        .s_arid                  (hdm1_arid),
        .s_araddr                (hdm1_araddr),
        .s_arlen                 (hdm1_arlen),
        .s_arsize                (hdm1_arsize),
        .s_arburst               (hdm1_arburst),
        .s_arprot                (hdm1_arprot),
        .s_arqos                 (hdm1_arqos),
        .s_arcache               (hdm1_arcache),
        .s_arlock                (hdm1_arlock),
        .s_arregion              (hdm1_arregion),
        .s_aruser                (hdm1_aruser),
        .s_rvalid                (hdm1_rvalid),
        .s_rready                (hdm1_rready),
        .s_rid                   (hdm1_rid),
        .s_rdata                 (hdm1_rdata),
        .s_rresp                 (hdm1_rresp),
        .s_rlast                 (hdm1_rlast),
        .s_ruser                 (hdm1_ruser),
        .m_awvalid               (secure_wr1_awvalid),
        .m_awready               (secure_wr1_awready),
        .m_awid                  (secure_wr1_awid),
        .m_awaddr                (secure_wr1_awaddr),
        .m_awlen                 (secure_wr1_awlen),
        .m_awsize                (secure_wr1_awsize),
        .m_awburst               (secure_wr1_awburst),
        .m_awprot                (secure_wr1_awprot),
        .m_awqos                 (secure_wr1_awqos),
        .m_awcache               (secure_wr1_awcache),
        .m_awlock                (secure_wr1_awlock),
        .m_awregion              (secure_wr1_awregion),
        .m_awuser                (secure_wr1_awuser),
        .m_wvalid                (secure_wr1_wvalid),
        .m_wready                (secure_wr1_wready),
        .m_wdata                 (secure_wr1_wdata),
        .m_wstrb                 (secure_wr1_wstrb),
        .m_wlast                 (secure_wr1_wlast),
        .m_wuser                 (secure_wr1_wuser),
        .m_bvalid                (secure_wr1_bvalid),
        .m_bready                (secure_wr1_bready),
        .m_bid                   (secure_wr1_bid),
        .m_bresp                 (secure_wr1_bresp),
        .m_buser                 (secure_wr1_buser),
`ifdef CXLTEE_NATIVE_HDM0
        .m_arvalid               (native_rd_arvalid[1]),
        .m_arready               (native_rd_arready[1]),
        .m_arid                  (native_rd_arid[1]),
        .m_araddr                (native_rd_araddr[1]),
        .m_arlen                 (native_rd_arlen[1]),
        .m_arsize                (native_rd_arsize[1]),
        .m_arburst               (native_rd_arburst[1]),
        .m_arprot                (native_rd_arprot[1]),
        .m_arqos                 (native_rd_arqos[1]),
        .m_arcache               (native_rd_arcache[1]),
        .m_arlock                (native_rd_arlock[1]),
        .m_arregion              (native_rd_arregion[1]),
        .m_aruser                (native_rd_aruser[1]),
        .m_rvalid                (native_rd_rvalid[1]),
        .m_rready                (native_rd_rready[1]),
        .m_rid                   (native_rd_rid[1]),
        .m_rdata                 (native_rd_rdata[1]),
        .m_rresp                 (native_rd_rresp[1]),
        .m_rlast                 (native_rd_rlast[1]),
        .m_ruser                 (native_rd_ruser[1]),
`else
        .m_arvalid               (mc_ip2hdm_arvalid[1]),
        .m_arready               (mc_hdm2ip_arready[1]),
        .m_arid                  (mc_ip2hdm_arid[1]),
        .m_araddr                (mc_ip2hdm_araddr[1]),
        .m_arlen                 (mc_ip2hdm_arlen[1]),
        .m_arsize                (mc_ip2hdm_arsize[1]),
        .m_arburst               (mc_ip2hdm_arburst[1]),
        .m_arprot                (mc_ip2hdm_arprot[1]),
        .m_arqos                 (mc_ip2hdm_arqos[1]),
        .m_arcache               (mc_ip2hdm_arcache[1]),
        .m_arlock                (mc_ip2hdm_arlock[1]),
        .m_arregion              (mc_ip2hdm_arregion[1]),
        .m_aruser                (mc_ip2hdm_aruser[1]),
        .m_rvalid                (mc_hdm2ip_rvalid[1]),
        .m_rready                (mc_ip2hdm_rready[1]),
        .m_rid                   (mc_hdm2ip_rid[1]),
        .m_rdata                 (mc_hdm2ip_rdata[1]),
        .m_rresp                 (mc_hdm2ip_rresp[1]),
        .m_rlast                 (mc_hdm2ip_rlast[1]),
        .m_ruser                 (mc_hdm2ip_ruser[1]),
`endif
`ifdef CXLTEE_NATIVE_HDM0
        .write_busy              (native_ingress_write_pending[1]),
        .read_busy               (native_ingress_read_pending[1])
`else
        .write_busy              (),
        .read_busy               ()
`endif
    );

`ifdef LEGACY_DIRECT_MC_TOP
    // Retained only as an opt-in bring-up reference. The active IA-780i image
    // leaves this block undefined so the wrapper-local controller is the sole
    // owner of the physical DDR pins and HDM storage path.
    assign mc_emifclk[0]             = emif0_usr_clk;
    assign mc_emifresetn[0]          = emif0_usr_reset_n;
    assign mc_emif_pll_locked[0]     = emif0_reset_done;
    assign mc_emif_reset_done[0]     = emif0_reset_done;
    assign mc_emif_cal_success[0]    = emif_cal_success;
    assign mc_emif_cal_fail[0]       = emif_cal_fail;
    assign mc_emif_ready[0]          = emif0_amm_ready;
    assign mc_emif_readdata[0]       = emif0_amm_readdata;
    assign mc_emif_readdatavalid[0]  = emif0_amm_readdatavalid;
    assign emif0_amm_writedata       = mc_emif_writedata[0];
    assign emif0_amm_byteenable      = mc_emif_byteenable[0];
    assign emif0_amm_address         = mc_emif_address[0][ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH-1:0];
    assign emif0_amm_write           = mc_emif_write[0];
    assign emif0_amm_read            = mc_emif_read[0];
    assign emif0_amm_burstcount      = {{ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_BURST_WIDTH-1{1'b0}}, 1'b1};
`ifndef ENABLE_1_SLICE
    assign mc_emifclk[1]             = emif1_usr_clk;
    assign mc_emifresetn[1]          = emif1_usr_reset_n;
    assign mc_emif_pll_locked[1]     = emif1_reset_done;
    assign mc_emif_reset_done[1]     = emif1_reset_done;
    assign mc_emif_cal_success[1]    = emif1_cal_success;
    assign mc_emif_cal_fail[1]       = emif1_cal_fail;
    assign mc_emif_ready[1]          = emif1_amm_ready;
    assign mc_emif_readdata[1]       = emif1_amm_readdata;
    assign mc_emif_readdatavalid[1]  = emif1_amm_readdatavalid;
    assign emif1_amm_writedata       = mc_emif_writedata[1];
    assign emif1_amm_byteenable      = mc_emif_byteenable[1];
    assign emif1_amm_address         = mc_emif_address[1][ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH-1:0];
    assign emif1_amm_write           = mc_emif_write[1];
    assign emif1_amm_read            = mc_emif_read[1];
    assign emif1_amm_burstcount      = {{ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_BURST_WIDTH-1{1'b0}}, 1'b1};
`endif

    mc_top u_mc_top (
        .ipclk                           (ip2hdm_clk),
        .ipresetn                        (cxl_rst_n_sync),
        .emif_avmm_1_axi_0               (1'b1),
        .mc_sr_status_ipclk              (mc_status),
        .mc_err_cnt_ipclk                (mc_err_cnt),

        .ip2hdm_aximm_awvalid            (mc_ip2hdm_awvalid),
        .ip2hdm_aximm_awid               (mc_ip2hdm_awid),
        .ip2hdm_aximm_awaddr             (mc_ip2hdm_awaddr),
        .ip2hdm_aximm_awlen              (mc_ip2hdm_awlen),
        .ip2hdm_aximm_awregion           (mc_ip2hdm_awregion),
        .ip2hdm_aximm_awuser             (mc_ip2hdm_awuser),
        .ip2hdm_aximm_awsize             (mc_ip2hdm_awsize),
        .ip2hdm_aximm_awburst            (mc_ip2hdm_awburst),
        .ip2hdm_aximm_awprot             (mc_ip2hdm_awprot),
        .ip2hdm_aximm_awqos              (mc_ip2hdm_awqos),
        .ip2hdm_aximm_awcache            (mc_ip2hdm_awcache),
        .ip2hdm_aximm_awlock             (mc_ip2hdm_awlock),
        .hdm2ip_aximm_awready            (mc_hdm2ip_awready),
        .ip2hdm_aximm_wvalid             (mc_ip2hdm_wvalid),
        .ip2hdm_aximm_wdata              (mc_ip2hdm_wdata),
        .ip2hdm_aximm_wstrb              (mc_ip2hdm_wstrb),
        .ip2hdm_aximm_wlast              (mc_ip2hdm_wlast),
        .ip2hdm_aximm_wuser              (mc_ip2hdm_wuser),
        .hdm2ip_aximm_wready             (mc_hdm2ip_wready),
        .hdm2ip_aximm_bvalid             (mc_hdm2ip_bvalid),
        .hdm2ip_aximm_bid                (mc_hdm2ip_bid),
        .hdm2ip_aximm_buser              (mc_hdm2ip_buser),
        .hdm2ip_aximm_bresp              (mc_hdm2ip_bresp),
        .ip2hdm_aximm_bready             (mc_ip2hdm_bready),
        .ip2hdm_aximm_arvalid            (mc_ip2hdm_arvalid),
        .ip2hdm_aximm_arid               (mc_ip2hdm_arid),
        .ip2hdm_aximm_araddr             (mc_ip2hdm_araddr),
        .ip2hdm_aximm_arlen              (mc_ip2hdm_arlen),
        .ip2hdm_aximm_arregion           (mc_ip2hdm_arregion),
        .ip2hdm_aximm_aruser             (mc_ip2hdm_aruser),
        .ip2hdm_aximm_arsize             (mc_ip2hdm_arsize),
        .ip2hdm_aximm_arburst            (mc_ip2hdm_arburst),
        .ip2hdm_aximm_arprot             (mc_ip2hdm_arprot),
        .ip2hdm_aximm_arqos              (mc_ip2hdm_arqos),
        .ip2hdm_aximm_arcache            (mc_ip2hdm_arcache),
        .ip2hdm_aximm_arlock             (mc_ip2hdm_arlock),
        .hdm2ip_aximm_arready            (mc_hdm2ip_arready),
        .hdm2ip_aximm_rvalid             (mc_hdm2ip_rvalid),
        .hdm2ip_aximm_rlast              (mc_hdm2ip_rlast),
        .hdm2ip_aximm_rid                (mc_hdm2ip_rid),
        .hdm2ip_aximm_rdata              (mc_hdm2ip_rdata),
        .hdm2ip_aximm_ruser              (mc_hdm2ip_ruser),
        .hdm2ip_aximm_rresp              (mc_hdm2ip_rresp),
        .ip2hdm_aximm_rready             (mc_ip2hdm_rready),

        .emifclk                         (mc_emifclk),
        .emifresetn                      (mc_emifresetn),
        .emif_pll_locked                 (mc_emif_pll_locked),
        .emif_reset_done                 (mc_emif_reset_done),
        .emif_cal_success                (mc_emif_cal_success),
        .emif_cal_fail                   (mc_emif_cal_fail),
        .emif2hdm_avmm_ready_emifclk     (mc_emif_ready),
        .hdm2emif_avmm_byteenable_emifclk(mc_emif_byteenable),
        .hdm2emif_avmm_writedata_emifclk (mc_emif_writedata),
        .hdm2emif_avmm_address_emifclk   (mc_emif_address),
        .hdm2emif_avmm_write_emifclk     (mc_emif_write),
        .hdm2emif_avmm_read_emifclk      (mc_emif_read),
        .emif2hdm_avmm_readdatavalid_emifclk(mc_emif_readdatavalid),
        .emif2hdm_avmm_readdata_emifclk  (mc_emif_readdata),

        .noc2hdm_aximm_awready_emifclk   ('0),
        .hdm2noc_aximm_awlen_emifclk     (),
        .hdm2noc_aximm_awregion_emifclk  (),
        .hdm2noc_aximm_awtop_emifclk     (),
        .hdm2noc_aximm_awburst_emifclk   (),
        .hdm2noc_aximm_awcache_emifclk   (),
        .hdm2noc_aximm_awlock_emifclk    (),
        .hdm2noc_aximm_awprot_emifclk    (),
        .hdm2noc_aximm_awqos_emifclk     (),
        .hdm2noc_aximm_awsize_emifclk    (),
        .hdm2noc_aximm_awaddr_emifclk    (),
        .hdm2noc_aximm_awid_emifclk      (),
        .hdm2noc_aximm_awuser_emifclk    (),
        .hdm2noc_aximm_awvalid_emifclk   (),
        .noc2hdm_aximm_wready_emifclk    ('0),
        .hdm2noc_aximm_wdata_emifclk     (),
        .hdm2noc_aximm_wlast_emifclk     (),
        .hdm2noc_aximm_wstrb_emifclk     (),
        .hdm2noc_aximm_wuser_emifclk     (),
        .hdm2noc_aximm_wvalid_emifclk    (),
        .noc2hdm_aximm_arready_emifclk   ('0),
        .hdm2noc_aximm_arlen_emifclk     (),
        .hdm2noc_aximm_arregion_emifclk  (),
        .hdm2noc_aximm_arburst_emifclk   (),
        .hdm2noc_aximm_arcache_emifclk   (),
        .hdm2noc_aximm_arlock_emifclk    (),
        .hdm2noc_aximm_arprot_emifclk    (),
        .hdm2noc_aximm_arqos_emifclk     (),
        .hdm2noc_aximm_arsize_emifclk    (),
        .hdm2noc_aximm_araddr_emifclk    (),
        .hdm2noc_aximm_arid_emifclk      (),
        .hdm2noc_aximm_aruser_emifclk    (),
        .hdm2noc_aximm_arvalid_emifclk   (),
        .hdm2noc_aximm_bready_emifclk    (),
        .noc2hdm_aximm_bresp_emifclk     ('0),
        .noc2hdm_aximm_bid_emifclk       ('0),
        .noc2hdm_aximm_buser_emifclk     ('0),
        .noc2hdm_aximm_bvalid_emifclk    ('0),
        .hdm2noc_aximm_rready_emifclk    (),
        .noc2hdm_aximm_rresp_emifclk     ('0),
        .noc2hdm_aximm_rdata_emifclk     ('0),
        .noc2hdm_aximm_rid_emifclk       ('0),
        .noc2hdm_aximm_rlast_emifclk     ('0),
        .noc2hdm_aximm_ruser_emifclk     ('0),
        .noc2hdm_aximm_rvalid_emifclk    ('0)
    );

    // DDR4 EMIF Channel 0
    emif_ddr4 u_emif_0 (
        .local_reset_req      (1'b0),
        .local_reset_done     (emif0_reset_done),
        .pll_ref_clk          (mem_refclk[0]),
        .oct_rzqin            (mem_oct_rzqin[0]),
        .mem_ck               (mem_ck[0]),
        .mem_ck_n             (mem_ck_n[0]),
        .mem_a                (mem_a[0]),
        .mem_act_n            (mem_act_n[0]),
        .mem_ba               (mem_ba[0]),
        .mem_bg               (mem_bg[0]),
        .mem_cke              (mem_cke[0]),
        .mem_cs_n             (mem_cs_n[0]),
        .mem_odt              (mem_odt[0]),
        .mem_reset_n          (mem_reset_n[0]),
        .mem_par              (mem_par[0]),
        .mem_alert_n          (mem_alert_n[0]),
        .mem_dqs              (mem_dqs[0]),
        .mem_dqs_n            (mem_dqs_n[0]),
        .mem_dq               (mem_dq[0]),
        .mem_dbi_n            (mem_dbi_n[0]),
        .local_cal_success    (emif_cal_success),
        .local_cal_fail       (emif_cal_fail),
        .emif_usr_reset_n     (emif0_usr_reset_n),
        .emif_usr_clk         (emif0_usr_clk),
        .amm_ready_0          (emif0_amm_ready),
        .amm_read_0           (emif0_amm_read),
        .amm_write_0          (emif0_amm_write),
        .amm_address_0        (emif0_amm_address),
        .amm_readdata_0       (emif0_amm_readdata),
        .amm_writedata_0      (emif0_amm_writedata),
        .amm_burstcount_0     (emif0_amm_burstcount),
        .amm_byteenable_0     (emif0_amm_byteenable),
        .amm_readdatavalid_0  (emif0_amm_readdatavalid),
        .calbus_read          (calbus0_read),
        .calbus_write         (calbus0_write),
        .calbus_address       (calbus0_address),
        .calbus_wdata         (calbus0_wdata),
        .calbus_rdata         (calbus0_rdata),
        .calbus_seq_param_tbl (calbus0_seq_param_tbl),
        .calbus_clk           (calbus0_clk)
    );

`ifdef ENABLE_1_SLICE
    // The one-slice top exposes only channel 0. Channel 1 is absent from the
    // elaborated port list, so Quartus cannot auto-place dormant DDR signals
    // onto unrelated package pins.
    emif_cal u_emif_cal (
        .calbus_clk             (calbus0_clk),
        .calbus_read_0          (calbus0_read),
        .calbus_write_0         (calbus0_write),
        .calbus_address_0       (calbus0_address),
        .calbus_wdata_0         (calbus0_wdata),
        .calbus_rdata_0         (calbus0_rdata),
        .calbus_seq_param_tbl_0 (calbus0_seq_param_tbl)
    );
`else
    // DDR4 EMIF Channel 1
    emif_ddr4 u_emif_1 (
        .local_reset_req      (1'b0),
        .local_reset_done     (emif1_reset_done),
        .pll_ref_clk          (mem_refclk[1]),
        .oct_rzqin            (mem_oct_rzqin[1]),
        .mem_ck               (mem_ck[1]),
        .mem_ck_n             (mem_ck_n[1]),
        .mem_a                (mem_a[1]),
        .mem_act_n            (mem_act_n[1]),
        .mem_ba               (mem_ba[1]),
        .mem_bg               (mem_bg[1]),
        .mem_cke              (mem_cke[1]),
        .mem_cs_n             (mem_cs_n[1]),
        .mem_odt              (mem_odt[1]),
        .mem_reset_n          (mem_reset_n[1]),
        .mem_par              (mem_par[1]),
        .mem_alert_n          (mem_alert_n[1]),
        .mem_dqs              (mem_dqs[1]),
        .mem_dqs_n            (mem_dqs_n[1]),
        .mem_dq               (mem_dq[1]),
        .mem_dbi_n            (mem_dbi_n[1]),
        .local_cal_success    (emif1_cal_success),
        .local_cal_fail       (emif1_cal_fail),
        .emif_usr_reset_n     (emif1_usr_reset_n),
        .emif_usr_clk         (emif1_usr_clk),
        .amm_ready_0          (emif1_amm_ready),
        .amm_read_0           (emif1_amm_read),
        .amm_write_0          (emif1_amm_write),
        .amm_address_0        (emif1_amm_address),
        .amm_readdata_0       (emif1_amm_readdata),
        .amm_writedata_0      (emif1_amm_writedata),
        .amm_burstcount_0     (emif1_amm_burstcount),
        .amm_byteenable_0     (emif1_amm_byteenable),
        .amm_readdatavalid_0  (emif1_amm_readdatavalid),
        .calbus_read          (calbus1_read),
        .calbus_write         (calbus1_write),
        .calbus_address       (calbus1_address),
        .calbus_wdata         (calbus1_wdata),
        .calbus_rdata         (calbus1_rdata),
        .calbus_seq_param_tbl (calbus1_seq_param_tbl),
        .calbus_clk           (calbus0_clk)
    );

    // One calibration IP services both DDR4 channels; two separate one-channel
    // instances create duplicate IOSSMs that contend for the same periphery site.
    emif_cal_two_ch u_emif_cal (
        .calbus_read_0          (calbus0_read),
        .calbus_write_0         (calbus0_write),
        .calbus_address_0       (calbus0_address),
        .calbus_wdata_0         (calbus0_wdata),
        .calbus_rdata_0         (calbus0_rdata),
        .calbus_seq_param_tbl_0 (calbus0_seq_param_tbl),
        .calbus_read_1          (calbus1_read),
        .calbus_write_1         (calbus1_write),
        .calbus_address_1       (calbus1_address),
        .calbus_wdata_1         (calbus1_wdata),
        .calbus_rdata_1         (calbus1_rdata),
        .calbus_seq_param_tbl_1 (calbus1_seq_param_tbl),
        .calbus_clk             (calbus0_clk)
    );
`endif

`endif // LEGACY_DIRECT_MC_TOP

    // u_cxl_ip receives mc_top status, so host CXL.mem enumeration waits for
    // real EMIF calibration and mc_top RAM initialization.

    // ========================================================================
    // RocketChip TEE SoC (AXI4-only, no TileLink SerDes)
    // ========================================================================

    // K1/K2 keys from rv64_cxl_top
    logic [255:0] k1_aes_key, k2_aes_key;
    logic         secure_bulk_data_enable;
    logic         secure_control_plane_enable;
    logic         secure_zeroize;
    logic [63:0]  secure_session_id;
    logic [31:0]  secure_session_epoch;
    logic         secure_session_direction;
    logic [15:0]  secure_session_stream_id;
    logic [63:0]  secure_session_initial_sequence;
    logic         secure_session_commit;
    logic         secure_session_revoke;
    logic         secure_session_lease_refresh;
    logic         trusted_policy_run;
    logic         trusted_attestation_authorized;
    logic [63:0]  trusted_authorized_session_id;
    logic         trusted_root_evidence_live;
    logic         secure_session_transport_ready;
    logic         secure_session_cdc_ready;
    logic         secure_session_crypto_ready_cxl;
    logic         secure_session1_crypto_ready_cxl;
    logic         secure_session_crypto_ready_meta_sys;
    logic         secure_session_crypto_ready_sys;
    logic         secure_session_context_live_meta_sys;
    logic         secure_session_context_live_sys;
    logic         secure_session_accepted;
    logic         secure_session_valid_cxl;
    logic         secure_session_update_cxl;
    logic         secure_session_revoke_cxl;
    logic [63:0]  secure_session_id_cxl;
    logic [31:0]  secure_session_epoch_cxl;
    logic         secure_session_direction_cxl;
    logic [15:0]  secure_session_stream_id_cxl;
    logic [63:0]  secure_session_initial_sequence_cxl;
    logic [255:0] secure_session_k1_cxl;
    logic [255:0] secure_session_k2_cxl;
    logic         secure_writer_busy_cxl;
    logic         secure_writer1_busy_cxl;
    logic         secure_writer_busy_meta_sys;
    logic         secure_writer_busy_sys;
    logic         secure_writer_security_error;
    logic [23:0]  secure_writer_error_status;
    logic         iopmp_mirror_cfg_write_sys;
    logic [1:0]   iopmp_mirror_cfg_index_sys;
    logic         iopmp_mirror_entry_enable_sys;
    logic         iopmp_mirror_allow_read_sys;
    logic         iopmp_mirror_allow_write_sys;
    logic [63:0]  iopmp_mirror_base_sys;
    logic [63:0]  iopmp_mirror_limit_sys;
    logic [15:0]  iopmp_mirror_source_mask_sys;
    logic         iopmp_mirror_lock_sys;
    logic         iopmp_mirror_ready_sys, iopmp_mirror_overflow_sys;
    logic         iopmp_cfg_write_cxl, iopmp_cfg_lock_cxl;
    logic [1:0]   iopmp_cfg_index_cxl;
    logic         iopmp_entry_enable_cxl;
    logic         iopmp_allow_read_cxl, iopmp_allow_write_cxl;
    logic [63:0]  iopmp_base_cxl, iopmp_limit_cxl;
    logic [15:0]  iopmp_source_mask_cxl;
    logic         iopmp_mirror_overflow_cxl;
    logic         iopmp_write_locked_cxl, iopmp_read_locked_cxl;
    logic         iopmp_write_config_error_cxl, iopmp_read_config_error_cxl;
    logic [31:0]  hdm0_write_length_bytes, hdm0_read_length_bytes;
    logic [31:0]  hdm1_write_length_bytes, hdm1_read_length_bytes;
    logic [11:0]  attest_host_address_sys;
    logic         attest_host_write_sys, attest_host_read_sys;
    logic [63:0]  attest_host_writedata_sys;
    logic [7:0]   attest_host_byteenable_sys;
    logic         attest_host_waitrequest_sys;
    logic [63:0]  attest_host_readdata_sys;
    logic         attest_host_readdatavalid_sys;

    // Retained PF1 application-level teardown.  The controller lives in the
    // CXL domain; each destination closes on active OR epoch mismatch and
    // returns an epoch-qualified aggregate acknowledgement.
    logic session_reset_request_pf1, session_reset_request_cxl_meta;
    logic session_reset_request_cxl;
    logic session_reset_accepted_cxl, session_reset_accepted_pf1;
    logic session_reset_transport_ready_pf1;
    logic teardown_active_cxl, clean_for_new_session_cxl;
    logic session_dependent_close_cxl, teardown_epoch_cxl;
    logic [5:0] teardown_cause_cxl;
    logic protocol_fault_cxl;
    (* keep *) logic [3:0] pf0_bulk_open_cxl;
    logic pre_reset_fault_cxl, post_reset_fault_cxl;
    logic [1:0] fault_phase_cxl;
    logic [3:0] teardown_state_cxl;
    logic [63:0] teardown_count_cxl, teardown_last_cycles_cxl;
    logic fw_quiesce_request_cxl, rocket_stop_new_axi_cxl;
    logic rocket_local_reset_request_cxl, private_scrub_request_cxl;
    logic restart_release_request_cxl;

    logic teardown_active_pf1_meta, teardown_active_pf1;
    logic teardown_epoch_pf1_meta, teardown_epoch_pf1;
    logic teardown_active_sys_meta, teardown_active_sys;
    logic teardown_epoch_sys_meta, teardown_epoch_sys;
    logic fw_quiesce_request_sys_meta, fw_quiesce_request_sys;
    logic rocket_stop_new_axi_sys_meta, rocket_stop_new_axi_sys;
    logic rocket_local_reset_request_sys_meta, rocket_local_reset_request_sys;
    logic private_scrub_request_sys_meta, private_scrub_request_sys;
    logic restart_release_request_sys_meta, restart_release_request_sys;
    logic pre_reset_fault_sys_meta, pre_reset_fault_sys;
    logic post_reset_fault_sys_meta, post_reset_fault_sys;
    (* keep *) logic pf1_local_close;
    logic sys_local_close, cxl_local_close;
    logic native_admission_open_cxl, native_lifecycle_close_cxl;

    logic kim_scrub_done, kim_scrub_ack_epoch;
    logic pull_scrub_done, pull_scrub_ack_epoch;
    logic attest_cdc_m_flush_done, attest_cdc_m_flush_ack_epoch;
    logic attest_cdc_s_flush_done, attest_cdc_s_flush_ack_epoch;
    logic session_cdc_src_flush_done, session_cdc_src_flush_ack_epoch;
    logic session_cdc_dst_flush_done, session_cdc_dst_flush_ack_epoch;
    logic writer0_lifecycle_done, writer0_lifecycle_ack_epoch;
    logic writer1_lifecycle_done, writer1_lifecycle_ack_epoch;
    logic pf1_done, pf1_ack_epoch;
    logic sys_done_local, sys_ack_epoch_local, sys_done, sys_ack_epoch;
    logic cxl_done, cxl_ack_epoch;
    logic pf1_done_cxl_meta, pf1_done_cxl;
    logic pf1_ack_epoch_cxl_meta, pf1_ack_epoch_cxl;
    logic sys_done_cxl_meta, sys_done_cxl;
    logic sys_ack_epoch_cxl_meta, sys_ack_epoch_cxl;

    logic active_session_snapshot_valid_cxl;
    logic [63:0] active_session_id_snapshot_cxl;
    logic [31:0] active_session_epoch_snapshot_cxl;
    logic firmware_quiesced_ack_sys, firmware_quiesced_ack_epoch_sys;
    logic rocket_initial_drain_done_sys, rocket_initial_drain_ack_epoch_sys;
    logic rocket_local_reset_observed_sys, rocket_local_reset_ack_epoch_sys;
    logic restart_locked_ready_sys, restart_locked_ready_epoch_sys;
    logic restart_drain_done_sys, restart_drain_ack_epoch_sys;
    logic runtime_reload_request_sys, runtime_reload_authorized_sys;
    logic runtime_reload_unlocked_sys;
    logic runtime_reload_lock_rearmed_sys;
    logic candidate_source_clean, candidate_source_clean_epoch;
    logic lease_source_clean, lease_source_clean_epoch;
    logic candidate_protocol_fault, pf1_status_known;
    logic secure_session_source_idle_sys;
    logic [31:0] security_island_boot_generation_sys;
    logic fresh_root_generation_valid_sys;
    logic [31:0] fresh_root_generation_sys;
    logic root_refresh_pending_sys;

    logic firmware_quiesced_ack_cxl_meta, firmware_quiesced_ack_cxl;
    logic firmware_quiesced_epoch_cxl_meta, firmware_quiesced_epoch_cxl;
    logic rocket_drain_done_cxl_meta, rocket_drain_done_cxl;
    logic rocket_drain_epoch_cxl_meta, rocket_drain_epoch_cxl;
    logic rocket_reset_observed_cxl_meta, rocket_reset_observed_cxl;
    logic rocket_reset_epoch_cxl_meta, rocket_reset_epoch_cxl;
    logic restart_locked_ready_cxl_meta, restart_locked_ready_cxl;
    logic restart_locked_epoch_cxl_meta, restart_locked_epoch_cxl;
    logic restart_drain_done_cxl_meta, restart_drain_done_cxl;
    logic restart_drain_epoch_cxl_meta, restart_drain_epoch_cxl;

    logic teardown_status_update_pf1, teardown_status_active_pf1;
    logic teardown_status_clean_pf1, teardown_status_fault_pf1;
    logic [1:0] teardown_status_fault_phase_pf1;
    logic teardown_status_epoch_pf1;
    logic [5:0] teardown_status_cause_pf1;
    logic [63:0] teardown_status_count_pf1;
    logic [63:0] teardown_status_last_cycles_pf1;
    logic [63:0] teardown_status_readdata_pf1;
    logic pf1_teardown_status_hit;

    // DMA MMIO interface
    logic        dma_mmio_wr_en;
    logic [5:0]  dma_mmio_addr;
    logic [63:0] dma_mmio_wr_data;
    logic        dma_mmio_rd_en;
    logic [63:0] dma_mmio_rd_data;
    logic        dma_mmio_rd_valid;

    // (m_axi_* wires removed in Task 5: RocketChip AXI master severed from R-Tile)

    logic [31:0] transaction_count;
    logic [31:0] error_count;

    // ========================================================================
    // CDC: Independent clock domains
    // sys_clk  = refclk4 (156.25 MHz) — Rocket + crypto
    // ip2hdm_clk (250 MHz) — CXL IP + P2P DMA
    // ========================================================================
    logic sys_clk;
    logic sys_rst_n_sync;

    assign sys_clk = refclk4;

    // Signals previously exposed as top-level ports with VIRTUAL_PIN ON.
    // IA-780i has no dedicated pins for these and virtualization ties active-
    // low inputs to GND — which permanently asserts sys_resetn (Rocket stuck
    // in reset), halts jtag_tck (debug module dead), and drives uart_rx to '0'
    // (UART idle is HIGH, so receiver sees a permanent start bit). Drive them
    // internally instead. JTAG/UART are placeholder tie-offs until an SDM JTAG
    // bridge / BMC UART tunnel is wired up.
    wire jtag_tck = 1'b0;
    wire jtag_tms = 1'b1;     // JTAG idle = TMS high
    wire jtag_tdi = 1'b0;
    wire jtag_tdo;            // sub-module drives; left unconnected
    wire uart_rx  = 1'b1;     // UART idle = HIGH
    wire uart_tx;             // sub-module drives; left unconnected

    // sys_resetn is no longer a port. Downstream logic uses ip2hdm_reset_n from
    // the R-Tile (asserts after the CXL link is ready) via reset_sync below.
    reset_sync u_rst_sync_sys (
        .clk        (sys_clk),
        .rst_n_async(ip2hdm_reset_n),
        .rst_n_sync (sys_rst_n_sync)
    );

    reset_sync u_rst_sync_cxl (
        .clk        (ip2hdm_clk),
        .rst_n_async(ip2hdm_reset_n),
        .rst_n_sync (cxl_rst_n_sync)
    );

    // Local synchronizer for the HDM0 protection ring (IOPMPs + admission):
    // the shared u_rst_sync_cxl chain drove distant async reset pins and the
    // recovery arc was route-dominated (STA recovery -0.228). Same raw reset
    // and identical 3-cycle lockstep release; the synchronizer lands with its
    // consumer region.
    reset_sync u_rst_sync_hdm0_guard (
        .clk        (ip2hdm_clk),
        .rst_n_async(ip2hdm_reset_n),
        .rst_n_sync (hdm0_guard_rst_n_sync)
    );

    // Same treatment for the HDM1 protection ring: its admission and read
    // IOPMP took the shared chain's async reset across the die and the
    // recovery arc failed there (sync_chain[2] -> w_data_q/req_address_q).
    reset_sync u_rst_sync_hdm1_guard (
        .clk        (ip2hdm_clk),
        .rst_n_async(ip2hdm_reset_n),
        .rst_n_sync (hdm1_guard_rst_n_sync)
    );

    reset_sync u_rst_sync_secure_writer (
        .clk        (ip2hdm_clk),
        .rst_n_async(ip2hdm_reset_n),
        .rst_n_sync (secure_writer_rst_n_sync)
    );

    // The real top and Task 7 bench share this production integration shell.
    // It owns source retention/zeroization, all three close/ack domains, the
    // session CDC capture handshake, and the sole teardown boundary instance.
    cxltee_pf1_teardown_integration u_pf1_teardown_integration (
        .cxl_clk(ip2hdm_clk), .cxl_reset_n(cxl_rst_n_sync),
        .sys_clk(sys_clk), .sys_reset_n(sys_rst_n_sync),
        .pf1_clk(ip2csr_avmm_clk), .pf1_reset_n(ip2csr_avmm_rstn),
        .session_reset_request_pf1(session_reset_request_pf1),
        .session_reset_accepted_pf1(session_reset_accepted_pf1),
        .session_reset_transport_ready_pf1(
            session_reset_transport_ready_pf1),
        .pf1_memory_access_en(pf1_memory_access_en),
        .pf1_bus_master_en(pf1_bus_master_en),
        .candidate_request_sys(secure_session_commit),
        .candidate_session_id_in_sys(secure_session_id),
        .candidate_session_epoch_in_sys(secure_session_epoch),
        .candidate_policy_run_in_sys(trusted_policy_run),
        .candidate_attestation_authorized_in_sys(
            trusted_attestation_authorized),
        .candidate_root_evidence_live_in_sys(trusted_root_evidence_live),
        .candidate_direction_in_sys(secure_session_direction),
        .candidate_stream_id_in_sys(secure_session_stream_id),
        .candidate_initial_sequence_in_sys(
            secure_session_initial_sequence),
        .candidate_k1_key_in_sys(k1_aes_key),
        .candidate_k2_key_in_sys(k2_aes_key),
        .lease_request_sys(secure_session_lease_refresh),
        .trusted_policy_run_sys(trusted_policy_run),
        .trusted_authorized_session_id_sys(
            trusted_authorized_session_id),
        .trusted_root_evidence_live_sys(trusted_root_evidence_live),
        .session_revoke_sys(secure_session_revoke),
        .firmware_quiesced_ack_sys(firmware_quiesced_ack_sys),
        .firmware_quiesced_ack_epoch_sys(
            firmware_quiesced_ack_epoch_sys),
        .rocket_initial_drain_done_sys(rocket_initial_drain_done_sys),
        .rocket_initial_drain_ack_epoch_sys(
            rocket_initial_drain_ack_epoch_sys),
        .rocket_local_reset_observed_sys(
            rocket_local_reset_observed_sys),
        .rocket_local_reset_ack_epoch_sys(
            rocket_local_reset_ack_epoch_sys),
        .restart_locked_ready_sys(restart_locked_ready_sys),
        .restart_locked_ready_epoch_sys(restart_locked_ready_epoch_sys),
        .restart_drain_done_sys(restart_drain_done_sys),
        .restart_drain_ack_epoch_sys(restart_drain_ack_epoch_sys),
        .runtime_reload_request_sys(runtime_reload_request_sys),
        .runtime_reload_unlocked_sys(runtime_reload_unlocked_sys),
        .runtime_reload_lock_rearmed_sys(
            runtime_reload_lock_rearmed_sys),
        .kim_scrub_done_pf1(kim_scrub_done),
        .kim_scrub_ack_epoch_pf1(kim_scrub_ack_epoch),
        .pull_scrub_done_pf1(pull_scrub_done),
        .pull_scrub_ack_epoch_pf1(pull_scrub_ack_epoch),
        .attest_m_flush_done_pf1(attest_cdc_m_flush_done),
        .attest_m_flush_ack_epoch_pf1(attest_cdc_m_flush_ack_epoch),
        .security_scrub_done_sys(sys_done_local),
        .security_scrub_ack_epoch_sys(sys_ack_epoch_local),
        .attest_s_flush_done_sys(attest_cdc_s_flush_done),
        .attest_s_flush_ack_epoch_sys(attest_cdc_s_flush_ack_epoch),
        .writer0_lifecycle_done_cxl(writer0_lifecycle_done),
        .writer0_lifecycle_ack_epoch_cxl(
            writer0_lifecycle_ack_epoch),
        .writer1_lifecycle_done_cxl(writer1_lifecycle_done),
        .writer1_lifecycle_ack_epoch_cxl(
            writer1_lifecycle_ack_epoch),
        .pf1_local_close(pf1_local_close),
        .sys_local_close(sys_local_close),
        .cxl_local_close(cxl_local_close),
        .pf1_status_known(pf1_status_known),
        .teardown_active_pf1(teardown_active_pf1),
        .teardown_epoch_pf1(teardown_epoch_pf1),
        .teardown_active_sys(teardown_active_sys),
        .teardown_epoch_sys(teardown_epoch_sys),
        .fw_quiesce_request_sys(fw_quiesce_request_sys),
        .rocket_stop_new_axi_sys(rocket_stop_new_axi_sys),
        .rocket_local_reset_request_sys(
            rocket_local_reset_request_sys),
        .private_scrub_request_sys(private_scrub_request_sys),
        .restart_release_request_sys(restart_release_request_sys),
        .pre_reset_fault_sys(pre_reset_fault_sys),
        .post_reset_fault_sys(post_reset_fault_sys),
        .runtime_reload_authorized_sys(
            runtime_reload_authorized_sys),
        .candidate_source_clean(candidate_source_clean),
        .candidate_source_clean_epoch(candidate_source_clean_epoch),
        .lease_source_clean(lease_source_clean),
        .lease_source_clean_epoch(lease_source_clean_epoch),
        .candidate_protocol_fault(candidate_protocol_fault),
        .secure_session_source_idle_sys(secure_session_source_idle_sys),
        .pf0_bulk_open_cxl(pf0_bulk_open_cxl),
        .native_admission_open_cxl(native_admission_open_cxl),
        .native_lifecycle_close_cxl(native_lifecycle_close_cxl),
        .secure_session_cdc_ready_sys(secure_session_cdc_ready),
        .secure_session_cdc_accepted_sys(secure_session_accepted),
        .secure_session_valid_cxl(secure_session_valid_cxl),
        .secure_session_update_cxl(secure_session_update_cxl),
        .secure_session_revoke_cxl(secure_session_revoke_cxl),
        .secure_session_id_cxl(secure_session_id_cxl),
        .secure_session_epoch_cxl(secure_session_epoch_cxl),
        .secure_session_direction_cxl(secure_session_direction_cxl),
        .secure_session_stream_id_cxl(secure_session_stream_id_cxl),
        .secure_session_initial_sequence_cxl(
            secure_session_initial_sequence_cxl),
        .secure_session_k1_cxl(secure_session_k1_cxl),
        .secure_session_k2_cxl(secure_session_k2_cxl),
        .teardown_active_cxl(teardown_active_cxl),
        .clean_for_new_session_cxl(clean_for_new_session_cxl),
        .session_dependent_close_cxl(session_dependent_close_cxl),
        .teardown_epoch_cxl(teardown_epoch_cxl),
        .teardown_cause_cxl(teardown_cause_cxl),
        .protocol_fault_cxl(protocol_fault_cxl),
        .pre_reset_fault_cxl(pre_reset_fault_cxl),
        .post_reset_fault_cxl(post_reset_fault_cxl),
        .fault_phase_cxl(fault_phase_cxl),
        .teardown_state_cxl(teardown_state_cxl),
        .teardown_count_cxl(teardown_count_cxl),
        .teardown_last_cycles_cxl(teardown_last_cycles_cxl),
        .active_session_snapshot_valid_cxl(
            active_session_snapshot_valid_cxl),
        .active_session_id_snapshot_cxl(
            active_session_id_snapshot_cxl),
        .active_session_epoch_snapshot_cxl(
            active_session_epoch_snapshot_cxl),
        .pf1_done(pf1_done), .pf1_ack_epoch(pf1_ack_epoch),
        .sys_done(sys_done), .sys_ack_epoch(sys_ack_epoch),
        .cxl_done(cxl_done), .cxl_ack_epoch(cxl_ack_epoch)
    );
    cxltee_teardown_status_cdc u_pf1_teardown_status_cdc (
        .src_clk(ip2hdm_clk), .src_rst_n(cxl_rst_n_sync),
        .src_status_update(1'b1), .src_active(teardown_active_cxl),
        .src_clean(clean_for_new_session_cxl),
        .src_fault(pre_reset_fault_cxl || post_reset_fault_cxl ||
                   protocol_fault_cxl),
        .src_fault_phase(fault_phase_cxl), .src_epoch(teardown_epoch_cxl),
        .src_cause(teardown_cause_cxl), .src_count(teardown_count_cxl),
        .src_last_cycles(teardown_last_cycles_cxl), .src_busy(),
        .dst_clk(ip2csr_avmm_clk), .dst_rst_n(ip2csr_avmm_rstn),
        .dst_ready(1'b1), .dst_status_update(teardown_status_update_pf1),
        .dst_active(teardown_status_active_pf1),
        .dst_clean(teardown_status_clean_pf1),
        .dst_fault(teardown_status_fault_pf1),
        .dst_fault_phase(teardown_status_fault_phase_pf1),
        .dst_epoch(teardown_status_epoch_pf1),
        .dst_cause(teardown_status_cause_pf1),
        .dst_count(teardown_status_count_pf1),
        .dst_last_cycles(teardown_status_last_cycles_pf1)
    );

    // Reuse the proven held-bundle CDC for public boot diagnostics. All
    // unused fields are constant; the source count field carries status only.
    logic [63:0] boot_diagnostic_sys, boot_diagnostic_pf1;
    logic boot_diagnostic_update_pf1, boot_diagnostic_known_pf1;
    cxltee_teardown_status_cdc u_pf1_boot_diagnostic_cdc (
        .src_clk(sys_clk), .src_rst_n(sys_rst_n_sync),
        .src_status_update(1'b1), .src_active(1'b0), .src_clean(1'b0),
        .src_fault(1'b0), .src_fault_phase(2'b0), .src_epoch(1'b0),
        .src_cause(6'b0), .src_count(boot_diagnostic_sys),
        .src_last_cycles(64'b0), .src_busy(),
        .dst_clk(ip2csr_avmm_clk), .dst_rst_n(ip2csr_avmm_rstn),
        .dst_ready(1'b1), .dst_status_update(boot_diagnostic_update_pf1),
        .dst_active(), .dst_clean(), .dst_fault(), .dst_fault_phase(),
        .dst_epoch(), .dst_cause(), .dst_count(boot_diagnostic_pf1),
        .dst_last_cycles()
    );
    always_ff @(posedge ip2csr_avmm_clk or negedge ip2csr_avmm_rstn) begin
        if (!ip2csr_avmm_rstn) boot_diagnostic_known_pf1 <= 1'b0;
        else if (boot_diagnostic_update_pf1) boot_diagnostic_known_pf1 <= 1'b1;
    end

    logic native_cfg_write,native_cfg_read,native_cfg_ready;
    logic [11:0] native_cfg_address;
    logic [31:0] native_cfg_writedata,native_cfg_readdata;
    logic [3:0] native_cfg_byteenable;
`ifdef CXLTEE_NATIVE_BOARD_MMIO
    localparam bit NATIVE_MMIO_ENABLED=1'b1;
`else
    localparam bit NATIVE_MMIO_ENABLED=1'b0;
    assign native_cfg_ready=1'b1;
    assign native_cfg_readdata=32'b0;
`endif
`ifdef CXLTEE_NATIVE_BOARD_SIM
 `ifdef CXLTEE_NATIVE_BOARD_MMIO
    CXLTEE_NATIVE_BOARD_SIM_AND_MMIO_ARE_MUTUALLY_EXCLUSIVE invalid_native_profile();
 `endif
`endif
    rv64_cxl_top #(.NATIVE_MMIO_ENABLE(NATIVE_MMIO_ENABLED)) u_rocket_tee (
        .boot_diagnostic_status(boot_diagnostic_sys),
        .native_cfg_write(native_cfg_write),.native_cfg_read(native_cfg_read),
        .native_cfg_address(native_cfg_address),.native_cfg_writedata(native_cfg_writedata),
        .native_cfg_byteenable(native_cfg_byteenable),.native_cfg_ready(native_cfg_ready),
        .native_cfg_readdata(native_cfg_readdata),
        // sys_clk domain (refclk4, 156.25 MHz)
        .sys_clk                (sys_clk),
        .sys_rst_n              (sys_rst_n_sync),
        .cxl_clk                (sys_clk),
        .cxl_rst_n              (sys_rst_n_sync),

        // AXI4 Master — severed (Task 5)
        // Rocket is TEE key authority; AXI master path unused in TEE flow.
        .m_axi_awvalid          (),
        .m_axi_awready          (),
        .m_axi_awid             (),
        .m_axi_awaddr           (),
        .m_axi_awlen            (),
        .m_axi_awsize           (),
        .m_axi_awburst          (),
        .m_axi_awlock           (),
        .m_axi_awcache          (),
        .m_axi_awprot           (),
        .m_axi_awqos            (),
        .m_axi_awregion         (),
        .m_axi_awuser           (),

        .m_axi_wvalid           (),
        .m_axi_wready           (),
        .m_axi_wdata            (),
        .m_axi_wstrb            (),
        .m_axi_wlast            (),

        .m_axi_bvalid           (),
        .m_axi_bready           (),
        .m_axi_bid              (),
        .m_axi_bresp            (),

        .m_axi_arvalid          (),
        .m_axi_arready          (),
        .m_axi_arid             (),
        .m_axi_araddr           (),
        .m_axi_arlen            (),
        .m_axi_arsize           (),
        .m_axi_arburst          (),
        .m_axi_arlock           (),
        .m_axi_arcache          (),
        .m_axi_arprot           (),
        .m_axi_arqos            (),
        .m_axi_arregion         (),
        .m_axi_aruser           (),

        .m_axi_rvalid           (),
        .m_axi_rready           (),
        .m_axi_rid              (),
        .m_axi_rdata            (),
        .m_axi_rresp            (),
        .m_axi_rlast            (),

        // JTAG - directly exposed
        .jtag_tck               (jtag_tck),
        .jtag_tms               (jtag_tms),
        .jtag_tdi               (jtag_tdi),
        .jtag_tdo               (jtag_tdo),

        // TEE Key status (key loaded internally via MMIO)
        .tee_key_ready          (tee_key_ready),

        // UART - directly exposed
        .uart_tx                (uart_tx),
        .uart_rx                (uart_rx),

        // Status
        .debug_dmactive         (debug_dmactive),
        .crypto_ready           (crypto_ready),
        .crypto_error           (crypto_error),
        .transaction_count      (transaction_count),
        .error_count            (error_count),

        // K1/K2 keys for P2P DMA
        .k1_aes_key             (k1_aes_key),
        .k1_aes_iv_base         (),
        .k2_aes_key             (k2_aes_key),
        .k2_aes_iv_base         (),
        .keys_valid_out         (),
        .bulk_data_enable        (secure_bulk_data_enable),
        .control_plane_enable    (secure_control_plane_enable),
        .security_zeroize        (secure_zeroize),
        .secure_session_id      (secure_session_id),
        .secure_session_epoch   (secure_session_epoch),
        .secure_session_direction(secure_session_direction),
        .secure_session_stream_id(secure_session_stream_id),
        .secure_session_initial_sequence(secure_session_initial_sequence),
        .secure_session_commit  (secure_session_commit),
        .secure_session_revoke  (secure_session_revoke),
        .secure_session_lease_refresh(secure_session_lease_refresh),
        .trusted_policy_run(trusted_policy_run),
        .trusted_attestation_authorized(trusted_attestation_authorized),
        .trusted_authorized_session_id(trusted_authorized_session_id),
        .trusted_root_evidence_live(trusted_root_evidence_live),
        .secure_session_transport_ready(secure_session_transport_ready),
        .secure_session_lease_transport_ready(secure_session_source_idle_sys),
        .secure_session_crypto_ready(secure_session_crypto_ready_sys),
        .secure_session_context_live(secure_session_context_live_sys),
        .iopmp_mirror_cfg_write(iopmp_mirror_cfg_write_sys),
        .iopmp_mirror_cfg_index(iopmp_mirror_cfg_index_sys),
        .iopmp_mirror_entry_enable(iopmp_mirror_entry_enable_sys),
        .iopmp_mirror_allow_read(iopmp_mirror_allow_read_sys),
        .iopmp_mirror_allow_write(iopmp_mirror_allow_write_sys),
        .iopmp_mirror_base(iopmp_mirror_base_sys),
        .iopmp_mirror_limit(iopmp_mirror_limit_sys),
        .iopmp_mirror_source_mask(iopmp_mirror_source_mask_sys),
        .iopmp_mirror_lock(iopmp_mirror_lock_sys),

        // SDM TRNG (sys_clk domain, directly to sdm_mailbox)
        .sdm_avmm_address       (sdm_avmm_address),
        .sdm_avmm_write         (sdm_avmm_write),
        .sdm_avmm_read          (sdm_avmm_read),
        .sdm_avmm_writedata     (sdm_avmm_writedata),
        .sdm_avmm_readdata      (sdm_avmm_readdata),
        .sdm_avmm_readdatavalid (sdm_avmm_readdatavalid),
        .sdm_avmm_waitrequest   (sdm_avmm_waitrequest),

        // BAR page 2 attestation courier, already crossed into sys_clk.
        .attest_host_address    (attest_host_address_sys),
        .attest_host_write      (attest_host_write_sys),
        .attest_host_read       (attest_host_read_sys),
        .attest_host_writedata  (attest_host_writedata_sys),
        .attest_host_byteenable (attest_host_byteenable_sys),
        .attest_host_waitrequest(attest_host_waitrequest_sys),
        .attest_host_readdata   (attest_host_readdata_sys),
        .attest_host_readdatavalid(attest_host_readdatavalid_sys),

        // key_install_mailbox interface (sys_clk-synced from AVMM domain)
        .kim_msg_ready          (kim_msg_ready_sys),
        .kim_msg_data           (kim_msg_data_sys),
        .kim_msg_consume        (kim_msg_consume_sys),

        // Memory fence — not used; host DDR4 access control deferred to CXL drivers
        .mem_fence_enable       (),
        .mem_cfg_window         (),

        .security_scrub_request (sys_local_close),
        .security_scrub_epoch   (teardown_epoch_sys),
        .security_clients_scrub_done(),
        .security_clients_scrub_ack_epoch(),
        .teardown_epoch         (teardown_epoch_sys),
        .fw_quiesce_request     (fw_quiesce_request_sys),
        .rocket_stop_new_axi    (rocket_stop_new_axi_sys),
        .rocket_local_reset_request(rocket_local_reset_request_sys),
        .private_scrub_request  (private_scrub_request_sys),
        .restart_release_request(restart_release_request_sys),
        .pre_reset_fault        (pre_reset_fault_sys),
        .post_reset_fault       (post_reset_fault_sys),
        .candidate_protocol_fault(candidate_protocol_fault),
        .runtime_reload_enable  (runtime_reload_authorized_sys),
        .firmware_quiesced_ack  (firmware_quiesced_ack_sys),
        .firmware_quiesced_ack_epoch(firmware_quiesced_ack_epoch_sys),
        .rocket_initial_drain_done(rocket_initial_drain_done_sys),
        .rocket_initial_drain_ack_epoch(rocket_initial_drain_ack_epoch_sys),
        .rocket_local_reset_observed(rocket_local_reset_observed_sys),
        .rocket_local_reset_ack_epoch(rocket_local_reset_ack_epoch_sys),
        .sys_scrub_done         (sys_done_local),
        .sys_scrub_ack_epoch    (sys_ack_epoch_local),
        .restart_locked_ready   (restart_locked_ready_sys),
        .restart_locked_ready_epoch(restart_locked_ready_epoch_sys),
        .restart_drain_done     (restart_drain_done_sys),
        .restart_drain_ack_epoch(restart_drain_ack_epoch_sys),
        .runtime_reload_request (runtime_reload_request_sys),
        .runtime_reload_unlocked_state(runtime_reload_unlocked_sys),
        .runtime_reload_lock_rearmed(runtime_reload_lock_rearmed_sys),
        .security_island_boot_generation(security_island_boot_generation_sys),
        .fresh_root_generation_valid(fresh_root_generation_valid_sys),
        .fresh_root_generation (fresh_root_generation_sys),
        .root_refresh_pending   (root_refresh_pending_sys)
    );

    // ========================================================================
    // AXI4 Async Bridge (u_axi_cdc) and protocol adapter removed in Task 5.
    // RocketChip AXI master path is severed; bridge_* / axi_* wires deleted.
    // ========================================================================

    cxltee_iopmp_policy_cdc #(
        .INDEX_WIDTH(2), .SOURCE_COUNT(16)
    ) u_iopmp_policy_cdc (
        .src_clk                (sys_clk),
        .src_rst_n              (sys_rst_n_sync),
        .src_cfg_write          (iopmp_mirror_cfg_write_sys),
        .src_cfg_index          (iopmp_mirror_cfg_index_sys),
        .src_entry_enable       (iopmp_mirror_entry_enable_sys),
        .src_allow_read         (iopmp_mirror_allow_read_sys),
        .src_allow_write        (iopmp_mirror_allow_write_sys),
        .src_base               (iopmp_mirror_base_sys),
        .src_limit              (iopmp_mirror_limit_sys),
        .src_source_mask        (iopmp_mirror_source_mask_sys),
        .src_lock               (iopmp_mirror_lock_sys),
        .src_ready              (iopmp_mirror_ready_sys),
        .src_overflow           (iopmp_mirror_overflow_sys),
        .dst_clk                (ip2hdm_clk),
        .dst_rst_n              (cxl_rst_n_sync),
        .dst_cfg_write          (iopmp_cfg_write_cxl),
        .dst_cfg_index          (iopmp_cfg_index_cxl),
        .dst_entry_enable       (iopmp_entry_enable_cxl),
        .dst_allow_read         (iopmp_allow_read_cxl),
        .dst_allow_write        (iopmp_allow_write_cxl),
        .dst_base               (iopmp_base_cxl),
        .dst_limit              (iopmp_limit_cxl),
        .dst_source_mask        (iopmp_source_mask_cxl),
        .dst_lock               (iopmp_cfg_lock_cxl),
        .dst_overflow           (iopmp_mirror_overflow_cxl)
    );

    always_comb begin
        hdm0_write_length_bytes =
            ({22'h0, hdm0_awlen} + 32'd1) << hdm0_awsize;
        hdm0_read_length_bytes =
            ({22'h0, hdm0_arlen} + 32'd1) << hdm0_arsize;
        hdm1_write_length_bytes =
            ({22'h0, hdm1_awlen} + 32'd1) << hdm1_awsize;
        hdm1_read_length_bytes =
            ({22'h0, hdm1_arlen} + 32'd1) << hdm1_arsize;
    end

    // Address handshakes are generated solely from the admission gate's
    // registered local-capacity state. The IOPMP snapshots the corresponding
    // address metadata and trust predicates on this pulse.
    assign iopmp_write_req_valid_cxl = hdm0_awvalid && hdm0_awready;
    assign iopmp_read_req_valid_cxl  = hdm0_arvalid && hdm0_arready;
    assign iopmp1_write_req_valid_cxl = hdm1_awvalid && hdm1_awready;
    assign iopmp1_read_req_valid_cxl  = hdm1_arvalid && hdm1_arready;

    // Separate read/write evaluators allow simultaneous AXI address channels
    // while preserving the same locked Stage-1 policy image.  AXI ID[3:0] is
    // the current R-Tile requester/source label contract; policy addresses are
    // DPA offsets in the HDM decoder's address space.
    logic hdm0_profile_keyed;
`ifdef CXLTEE_NATIVE_HDM0
    assign hdm0_profile_keyed = native_board_authority;
`else
    assign hdm0_profile_keyed = secure_session_crypto_ready_cxl &&
                                secure_session1_crypto_ready_cxl;
`endif

    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_hdm0_write_iopmp
    cxltee_iopmp #(
        .ENTRY_COUNT(4), .SOURCE_WIDTH(4), .ENTRY_INDEX_WIDTH(2)
    ) u_hdm0_write_iopmp (
        .clk                    (ip2hdm_clk),
        .rst_n                  (hdm0_guard_rst_n_sync),
        .cfg_write              (iopmp_cfg_write_cxl),
        .cfg_index              (iopmp_cfg_index_cxl),
        .cfg_entry_enable       (iopmp_entry_enable_cxl),
        .cfg_allow_read         (iopmp_allow_read_cxl),
        .cfg_allow_write        (iopmp_allow_write_cxl),
        .cfg_base               (iopmp_base_cxl),
        .cfg_limit              (iopmp_limit_cxl),
        .cfg_source_mask        (iopmp_source_mask_cxl),
        .cfg_lock               (iopmp_cfg_lock_cxl),
        .policy_locked          (iopmp_write_locked_cxl),
        .config_error           (iopmp_write_config_error_cxl),
        .bulk_data_enable       (secure_bulk_enable_cxl &&
                                 secure_session_valid_cxl &&
                                 !secure_zeroize_cxl &&
                                 pf0_bulk_open_cxl[0] &&
                                 !iopmp_mirror_overflow_cxl),
        .keyed                  (hdm0_profile_keyed),
        .req_valid              (iopmp_write_req_valid_cxl),
        .req_write              (1'b1),
        .req_source             (hdm0_awid[3:0]),
        .req_address            ({12'h0, hdm0_awaddr}),
        .req_length_bytes       (hdm0_write_length_bytes),
        .decision_valid         (iopmp_write_decision_valid_cxl),
        .grant                  (iopmp_write_grant_cxl),
        .deny                   (iopmp_write_deny_cxl)
    );

    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_hdm0_read_iopmp
    cxltee_iopmp #(
        .ENTRY_COUNT(4), .SOURCE_WIDTH(4), .ENTRY_INDEX_WIDTH(2)
    ) u_hdm0_read_iopmp (
        .clk                    (ip2hdm_clk),
        .rst_n                  (hdm0_guard_rst_n_sync),
        .cfg_write              (iopmp_cfg_write_cxl),
        .cfg_index              (iopmp_cfg_index_cxl),
        .cfg_entry_enable       (iopmp_entry_enable_cxl),
        .cfg_allow_read         (iopmp_allow_read_cxl),
        .cfg_allow_write        (iopmp_allow_write_cxl),
        .cfg_base               (iopmp_base_cxl),
        .cfg_limit              (iopmp_limit_cxl),
        .cfg_source_mask        (iopmp_source_mask_cxl),
        .cfg_lock               (iopmp_cfg_lock_cxl),
        .policy_locked          (iopmp_read_locked_cxl),
        .config_error           (iopmp_read_config_error_cxl),
        .bulk_data_enable       (secure_bulk_enable_cxl &&
                                 secure_session_valid_cxl &&
                                 !secure_zeroize_cxl &&
                                 pf0_bulk_open_cxl[1] &&
                                 !iopmp_mirror_overflow_cxl),
        .keyed                  (hdm0_profile_keyed),
        .req_valid              (iopmp_read_req_valid_cxl),
        .req_write              (1'b0),
        .req_source             (hdm0_arid[3:0]),
        .req_address            ({12'h0, hdm0_araddr}),
        .req_length_bytes       (hdm0_read_length_bytes),
        .decision_valid         (iopmp_read_decision_valid_cxl),
        .grant                  (iopmp_read_grant_cxl),
        .deny                   (iopmp_read_deny_cxl)
    );

    // The policy image is mirrored once from Rocket, but each HDM channel has
    // independent captured-address evaluation. This keeps two simultaneous
    // requests transaction-boundary atomic and prevents slice 1 from sharing
    // a stale decision from slice 0.
    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_hdm1_write_iopmp
    cxltee_iopmp #(
        .ENTRY_COUNT(4), .SOURCE_WIDTH(4), .ENTRY_INDEX_WIDTH(2)
    ) u_hdm1_write_iopmp (
        .clk                    (ip2hdm_clk),
        .rst_n                  (hdm1_guard_rst_n_sync),
        .cfg_write              (iopmp_cfg_write_cxl),
        .cfg_index              (iopmp_cfg_index_cxl),
        .cfg_entry_enable       (iopmp_entry_enable_cxl),
        .cfg_allow_read         (iopmp_allow_read_cxl),
        .cfg_allow_write        (iopmp_allow_write_cxl),
        .cfg_base               (iopmp_base_cxl),
        .cfg_limit              (iopmp_limit_cxl),
        .cfg_source_mask        (iopmp_source_mask_cxl),
        .cfg_lock               (iopmp_cfg_lock_cxl),
        .policy_locked          (),
        .config_error           (),
        .bulk_data_enable       (secure_bulk_enable_cxl &&
                                 secure_session_valid_cxl &&
                                 !secure_zeroize_cxl &&
                                 pf0_bulk_open_cxl[2] &&
                                 !iopmp_mirror_overflow_cxl),
`ifdef CXLTEE_NATIVE_HDM0
        .keyed                  (hdm0_profile_keyed),
`else
        .keyed                  (secure_session_crypto_ready_cxl &&
                                 secure_session1_crypto_ready_cxl),
`endif
        .req_valid              (iopmp1_write_req_valid_cxl),
        .req_write              (1'b1),
        .req_source             (hdm1_awid[3:0]),
        .req_address            ({12'h0, hdm1_awaddr}),
        .req_length_bytes       (hdm1_write_length_bytes),
        .decision_valid         (iopmp1_write_decision_valid_cxl),
        .grant                  (iopmp1_write_grant_cxl),
        .deny                   ()
    );

    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_hdm1_read_iopmp
    cxltee_iopmp #(
        .ENTRY_COUNT(4), .SOURCE_WIDTH(4), .ENTRY_INDEX_WIDTH(2)
    ) u_hdm1_read_iopmp (
        .clk                    (ip2hdm_clk),
        .rst_n                  (hdm1_guard_rst_n_sync),
        .cfg_write              (iopmp_cfg_write_cxl),
        .cfg_index              (iopmp_cfg_index_cxl),
        .cfg_entry_enable       (iopmp_entry_enable_cxl),
        .cfg_allow_read         (iopmp_allow_read_cxl),
        .cfg_allow_write        (iopmp_allow_write_cxl),
        .cfg_base               (iopmp_base_cxl),
        .cfg_limit              (iopmp_limit_cxl),
        .cfg_source_mask        (iopmp_source_mask_cxl),
        .cfg_lock               (iopmp_cfg_lock_cxl),
        .policy_locked          (),
        .config_error           (),
        .bulk_data_enable       (secure_bulk_enable_cxl &&
                                 secure_session_valid_cxl &&
                                 !secure_zeroize_cxl &&
                                 pf0_bulk_open_cxl[3] &&
                                 !iopmp_mirror_overflow_cxl),
`ifdef CXLTEE_NATIVE_HDM0
        .keyed                  (hdm0_profile_keyed),
`else
        .keyed                  (secure_session_crypto_ready_cxl &&
                                 secure_session1_crypto_ready_cxl),
`endif
        .req_valid              (iopmp1_read_req_valid_cxl),
        .req_write              (1'b0),
        .req_source             (hdm1_arid[3:0]),
        .req_address            ({12'h0, hdm1_araddr}),
        .req_length_bytes       (hdm1_read_length_bytes),
        .decision_valid         (iopmp1_read_decision_valid_cxl),
        .grant                  (iopmp1_read_grant_cxl),
        .deny                   ()
    );

    // The trust-policy RUN/zeroize signals originate in sys_clk. Synchronize
    // them into the HDM transaction domain.  Crypto readiness and writer busy
    // return through a separate two-flop path; firmware may replace a session
    // snapshot only while the CDC and the authenticate-before-commit writer
    // are both idle.
    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge ip2hdm_clk or negedge cxl_rst_n_sync) begin
        if (!cxl_rst_n_sync) begin
            secure_bulk_enable_meta_cxl <= 1'b0;
            secure_bulk_enable_cxl <= 1'b0;
            secure_zeroize_meta_cxl <= 1'b1;
            secure_zeroize_cxl <= 1'b1;
        end else begin
            secure_bulk_enable_meta_cxl <= secure_bulk_data_enable;
            secure_bulk_enable_cxl <= secure_bulk_enable_meta_cxl;
            secure_zeroize_meta_cxl <= secure_zeroize;
            secure_zeroize_cxl <= secure_zeroize_meta_cxl;
        end
    end

    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) begin
            secure_session_crypto_ready_meta_sys <= 1'b0;
            secure_session_crypto_ready_sys <= 1'b0;
            secure_session_context_live_meta_sys <= 1'b0;
            secure_session_context_live_sys <= 1'b0;
            secure_writer_busy_meta_sys <= 1'b1;
            secure_writer_busy_sys <= 1'b1;
        end else begin
            secure_session_crypto_ready_meta_sys <=
                secure_session_crypto_ready_cxl &&
                secure_session1_crypto_ready_cxl;
            secure_session_crypto_ready_sys <=
                secure_session_crypto_ready_meta_sys;
            // Keep this receipt separate from raw crypto readiness. Native
            // K2 must make RUN possible before the session CDC accepts COMMIT.
            secure_session_context_live_meta_sys <= secure_session_valid_cxl &&
                !secure_zeroize_cxl && !cxl_local_close;
            secure_session_context_live_sys <= secure_session_context_live_meta_sys;
            secure_writer_busy_meta_sys <= secure_writer_busy_cxl ||
                                           secure_writer1_busy_cxl;
            secure_writer_busy_sys <= secure_writer_busy_meta_sys;
        end
    end

    assign secure_session_transport_ready = secure_session_source_idle_sys &&
                                            !secure_writer_busy_sys;
    // COMMIT still requires drained writers. REFRESH uses only the protected
    // control CDC readiness above; its destination independently validates the
    // live session, epoch and authority and retains the one-second deadline.

    // The secure writer is the only write path into the advertised HDM.  It
    // buffers a complete K2 ciphertext record on die and withholds the mc_top
    // AW until K1 authentication, replay checks, and re-encryption have all
    // completed. Reads return the already protected K2 record directly.
`ifdef CXLTEE_NATIVE_HDM0
    // Shared native context owns both protected striped channels. The default
    // legacy profile retains its independent writers and read wiring.
    logic native_board_authority, native_board_cleanup, native_board_auth;
    logic [7:0] native_board_error;
    logic [31:0] native_public_progress;
    logic native_board_revoke, native_board_admit;
    // Registered revoke for the crypto datapath: the combinational close/revoke
    // cone (teardown epoch/drain + MC error) must not gate far-apart endpoint
    // D pins at 400MHz. native_board_admit stays raw so new records cannot
    // start in the lag cycle; the close decision already waits for writer
    // drain, so nothing is in flight to publish during the lag. See the
    // abort-latency timing-fix proposal.
    logic native_board_revoke_q;
    if (ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL != 2) begin : g_bad_native_channel_count
        CXLTEE_NATIVE_REQUIRES_TWO_CHANNELS invalid_native_profile();
    end
    assign native_board_revoke = secure_session_revoke_cxl ||
        secure_zeroize_cxl || native_lifecycle_close_cxl || native_mc_protocol_error;
    assign native_board_admit = secure_bulk_enable_cxl &&
        secure_session_valid_cxl && !secure_zeroize_cxl &&
        native_admission_open_cxl && !iopmp_mirror_overflow_cxl;
    assign secure_session_crypto_ready_cxl = native_board_authority;
    assign secure_session1_crypto_ready_cxl = native_board_authority;
    assign secure_writer_busy_cxl = native_endpoint_busy || native_mc_busy ||
        (|native_ingress_write_pending) || (|native_ingress_read_pending);
    assign secure_writer1_busy_cxl = secure_writer_busy_cxl;
`ifdef CXLTEE_NATIVE_DEBUG_PROBE
    cxltee_native_public_probe u_native_public_probe (
        .clk(ip2hdm_clk), .rst_n(ip2hdm_reset_n),
        .event_cycles({native_mc_bvalid && native_mc_bready,
            native_mc_awvalid && native_mc_awready,
            (secure_wr_wvalid && secure_wr_wready) || (secure_wr1_wvalid && secure_wr1_wready),
            (secure_wr_awvalid && secure_wr_awready) || (secure_wr1_awvalid && secure_wr1_awready),
            hdm1_wvalid && hdm1_wready, hdm1_awvalid && hdm1_awready,
            hdm0_wvalid && hdm0_wready, hdm0_awvalid && hdm0_awready}),
        .flags({native_board_revoke,native_board_admit,native_board_authority,
            native_board_auth,native_endpoint_busy,native_mc_busy,
            secure_session_valid_cxl,native_board_cleanup}),
        .progress(native_public_progress)
    );
`endif
    assign secure_writer_error_status = {16'b0,
        (native_board_error | (native_mc_protocol_error ? 8'h20 : 8'h00))};
    assign secure_writer_security_error = |secure_writer_error_status;
    // Both lifecycle owners acknowledge only complete two-port drain/scrub.
    always_ff @(posedge ip2hdm_clk or negedge secure_writer_rst_n_sync) begin
        if (!secure_writer_rst_n_sync) begin
            writer0_lifecycle_done <= 1'b0;
            writer1_lifecycle_done <= 1'b0;
            writer0_lifecycle_ack_epoch <= 1'b0;
            writer1_lifecycle_ack_epoch <= 1'b0;
            native_board_revoke_q <= 1'b0;
        end else begin
            // Retain completion for the last acknowledged teardown epoch.
            // Epoch mismatch invalidates that token before new cleanup completes.
            if (writer0_lifecycle_ack_epoch != teardown_epoch_cxl)
                writer0_lifecycle_done <= 1'b0;
            if (writer1_lifecycle_ack_epoch != teardown_epoch_cxl)
                writer1_lifecycle_done <= 1'b0;
            native_board_revoke_q <= native_board_revoke;
            if (cxl_local_close && native_board_cleanup &&
                !secure_writer_busy_cxl && !native_board_authority) begin
                writer0_lifecycle_done <= 1'b1;
                writer1_lifecycle_done <= 1'b1;
                writer0_lifecycle_ack_epoch <= teardown_epoch_cxl;
                writer1_lifecycle_ack_epoch <= teardown_epoch_cxl;
            end
        end
    end
    assign secure_wr_buser = '0;
    assign secure_wr1_buser = '0;
    assign mc_ip2hdm_awprot = '0;
    assign mc_ip2hdm_awqos = '0;
    assign mc_ip2hdm_awcache = '0;
    assign mc_ip2hdm_awlock = '0;
    assign mc_ip2hdm_awregion = '0;
    assign mc_ip2hdm_awuser = '0;
    assign mc_ip2hdm_wuser = '0;
    cxltee_native_striped_hdm_endpoint u_hdm0_native_endpoint (
        .cfg_clk(sys_clk), .cfg_rst_n(sys_rst_n_sync),
        .hdm_clk(ip2hdm_clk), .hdm_rst_n(secure_writer_rst_n_sync),
        .external_revoke(native_board_revoke), .admission_enable(native_board_admit),
        .ingress_write_pending(native_ingress_write_pending),
        .transport_busy(native_mc_busy || (|native_ingress_read_pending)),
`ifdef CXLTEE_NATIVE_BOARD_MMIO
        .cfg_write(native_cfg_write), .cfg_read(native_cfg_read),
        .cfg_address(native_cfg_address), .cfg_writedata(native_cfg_writedata),
        .cfg_byteenable(native_cfg_byteenable), .cfg_ready(native_cfg_ready),
        .cfg_readdata(native_cfg_readdata),
`else
        .cfg_write(native_sim_cfg_write), .cfg_read(native_sim_cfg_read),
        .cfg_address(native_sim_cfg_address), .cfg_writedata(native_sim_cfg_writedata),
        .cfg_byteenable(native_sim_cfg_byteenable), .cfg_ready(native_sim_cfg_ready),
        .cfg_readdata(native_sim_cfg_readdata),
`endif
        .authority_valid(native_board_authority),
`ifdef CXLTEE_NATIVE_BOARD_SIM
        .publication_valid(native_sim_publication_valid),
        .publication_reservation_id(native_sim_publication_reservation_id),
`else
        .publication_valid(), .publication_reservation_id(),
`endif
        .busy(native_endpoint_busy), .cleanup_done(native_board_cleanup),
`ifdef CXLTEE_NATIVE_BOARD_SIM
        .quarantined(native_sim_quarantined),
`else
        .quarantined(),
`endif
        .error_status(native_board_error),
        .public_progress(native_public_progress),
        .k1_authenticated(native_board_auth),
        .s_awvalid({secure_wr1_awvalid, secure_wr_awvalid}),
        .s_awready({secure_wr1_awready, secure_wr_awready}),
        .s_awid({secure_wr1_awid, secure_wr_awid}),
        .s_awaddr({secure_wr1_awaddr, secure_wr_awaddr}),
        .s_awlen({secure_wr1_awlen, secure_wr_awlen}),
        .s_awsize({secure_wr1_awsize, secure_wr_awsize}),
        .s_awburst({secure_wr1_awburst, secure_wr_awburst}),
        .s_wvalid({secure_wr1_wvalid, secure_wr_wvalid}),
        .s_wready({secure_wr1_wready, secure_wr_wready}),
        .s_wdata({secure_wr1_wdata, secure_wr_wdata}),
        .s_wstrb({secure_wr1_wstrb, secure_wr_wstrb}),
        .s_wlast({secure_wr1_wlast, secure_wr_wlast}),
        .s_bvalid({secure_wr1_bvalid, secure_wr_bvalid}),
        .s_bready({secure_wr1_bready, secure_wr_bready}),
        .s_bid({secure_wr1_bid, secure_wr_bid}),
        .s_bresp({secure_wr1_bresp, secure_wr_bresp}),
        .m_awvalid(native_mc_awvalid),
        .m_awready(native_mc_awready),
        .m_awid(native_mc_awid),
        .m_awaddr(native_mc_awaddr),
        .m_awlen(native_mc_awlen),
        .m_awsize(native_mc_awsize),
        .m_awburst(native_mc_awburst),
        .m_wvalid(native_mc_wvalid),
        .m_wready(native_mc_wready),
        .m_wdata(native_mc_wdata),
        .m_wstrb(native_mc_wstrb),
        .m_wlast(native_mc_wlast),
        .m_bvalid(native_mc_bvalid),
        .m_bready(native_mc_bready),
        .m_bid(native_mc_bid),
        .m_bresp(native_mc_bresp)
    );
    // This arbiter is the only native owner of both real MC request ports.
    cxltee_native_two_channel_mc u_native_two_channel_mc (
        .clk(ip2hdm_clk), .rst_n(secure_writer_rst_n_sync),
        .busy(native_mc_busy), .protocol_error(native_mc_protocol_error),
        .s_awid(native_mc_awid),
        .s_awaddr(native_mc_awaddr),
        .s_awlen(native_mc_awlen),
        .s_awsize(native_mc_awsize),
        .s_awburst(native_mc_awburst),
        .s_awvalid(native_mc_awvalid),
        .s_awready(native_mc_awready),
        .s_wdata(native_mc_wdata),
        .s_wstrb(native_mc_wstrb),
        .s_wlast(native_mc_wlast),
        .s_wvalid(native_mc_wvalid),
        .s_wready(native_mc_wready),
        .s_bid(native_mc_bid),
        .s_bresp(native_mc_bresp),
        .s_bvalid(native_mc_bvalid),
        .s_bready(native_mc_bready),
        .r_arvalid(native_rd_arvalid),
        .r_arready(native_rd_arready),
        .r_arid(native_rd_arid),
        .r_araddr(native_rd_araddr),
        .r_arlen(native_rd_arlen),
        .r_arregion(native_rd_arregion),
        .r_aruser(native_rd_aruser),
        .r_arsize(native_rd_arsize),
        .r_arburst(native_rd_arburst),
        .r_arprot(native_rd_arprot),
        .r_arqos(native_rd_arqos),
        .r_arcache(native_rd_arcache),
        .r_arlock(native_rd_arlock),
        .r_rready(native_rd_rready),
        .r_rvalid(native_rd_rvalid),
        .r_rid(native_rd_rid),
        .r_rdata(native_rd_rdata),
        .r_rresp(native_rd_rresp),
        .r_rlast(native_rd_rlast),
        .r_ruser(native_rd_ruser),
        .m_awid(mc_ip2hdm_awid),
        .m_awaddr(mc_ip2hdm_awaddr),
        .m_awlen(mc_ip2hdm_awlen),
        .m_awsize(mc_ip2hdm_awsize),
        .m_awburst(mc_ip2hdm_awburst),
        .m_awvalid(mc_ip2hdm_awvalid),
        .m_awready(mc_hdm2ip_awready),
        .m_wdata(mc_ip2hdm_wdata),
        .m_wstrb(mc_ip2hdm_wstrb),
        .m_wlast(mc_ip2hdm_wlast),
        .m_wvalid(mc_ip2hdm_wvalid),
        .m_wready(mc_hdm2ip_wready),
        .m_bid(mc_hdm2ip_bid),
        .m_bresp(mc_hdm2ip_bresp),
        .m_bvalid(mc_hdm2ip_bvalid),
        .m_bready(mc_ip2hdm_bready),
        .m_arvalid(mc_ip2hdm_arvalid),
        .m_arready(mc_hdm2ip_arready),
        .m_arid(mc_ip2hdm_arid),
        .m_araddr(mc_ip2hdm_araddr),
        .m_arlen(mc_ip2hdm_arlen),
        .m_arregion(mc_ip2hdm_arregion),
        .m_aruser(mc_ip2hdm_aruser),
        .m_arsize(mc_ip2hdm_arsize),
        .m_arburst(mc_ip2hdm_arburst),
        .m_arprot(mc_ip2hdm_arprot),
        .m_arqos(mc_ip2hdm_arqos),
        .m_arcache(mc_ip2hdm_arcache),
        .m_arlock(mc_ip2hdm_arlock),
        .m_rready(mc_ip2hdm_rready),
        .m_rvalid(mc_hdm2ip_rvalid),
        .m_rid(mc_hdm2ip_rid),
        .m_rdata(mc_hdm2ip_rdata),
        .m_rresp(mc_hdm2ip_rresp),
        .m_rlast(mc_hdm2ip_rlast),
        .m_ruser(mc_hdm2ip_ruser)
    );

`else
    cxltee_hdm_record_axi_writer #(
        .MAX_RECORD_BYTES(4096),
        .ADDR_WIDTH(52), .ID_WIDTH(8), .LEN_WIDTH(10), .USER_WIDTH(1)
    ) u_hdm0_secure_writer (
        .clk                    (ip2hdm_clk),
        .rst_n                  (secure_writer_rst_n_sync),
        .keys_valid             (secure_session_valid_cxl &&
                                 !secure_zeroize_cxl && !cxl_local_close),
        .k1_key                 (secure_session_k1_cxl),
        .k2_key                 (secure_session_k2_cxl),
        .session_valid          (secure_session_valid_cxl &&
                                 !secure_zeroize_cxl && !cxl_local_close),
        .session_update         (secure_session_update_cxl),
        .session_revoke         (secure_session_revoke_cxl ||
                                 secure_zeroize_cxl || cxl_local_close),
        .crypto_session_ready   (secure_session_crypto_ready_cxl),
        .session_id             (secure_session_id_cxl),
        .epoch                  (secure_session_epoch_cxl),
        .direction              (secure_session_direction_cxl),
        .stream_id              (secure_session_stream_id_cxl),
        .initial_sequence       (secure_session_initial_sequence_cxl),
        .busy                   (secure_writer_busy_cxl),
        .security_error         (secure_writer_security_error),
        .translator_error_status(secure_writer_error_status),

        .s_awvalid              (secure_wr_awvalid),
        .s_awready              (secure_wr_awready),
        .s_awid                 (secure_wr_awid),
        .s_awaddr               (secure_wr_awaddr),
        .s_awlen                (secure_wr_awlen),
        .s_awsize               (secure_wr_awsize),
        .s_awburst              (secure_wr_awburst),
        .s_awprot               (secure_wr_awprot),
        .s_awqos                (secure_wr_awqos),
        .s_awcache              (secure_wr_awcache),
        .s_awlock               (secure_wr_awlock),
        .s_awregion             (secure_wr_awregion),
        .s_awuser               (secure_wr_awuser),
        .s_wvalid               (secure_wr_wvalid),
        .s_wready               (secure_wr_wready),
        .s_wdata                (secure_wr_wdata),
        .s_wstrb                (secure_wr_wstrb),
        .s_wlast                (secure_wr_wlast),
        .s_wuser                (secure_wr_wuser),
        .s_bvalid               (secure_wr_bvalid),
        .s_bready               (secure_wr_bready),
        .s_bid                  (secure_wr_bid),
        .s_bresp                (secure_wr_bresp),
        .s_buser                (secure_wr_buser),

        .m_awvalid              (mc_ip2hdm_awvalid[0]),
        .m_awready              (mc_hdm2ip_awready[0]),
        .m_awid                 (mc_ip2hdm_awid[0]),
        .m_awaddr               (mc_ip2hdm_awaddr[0]),
        .m_awlen                (mc_ip2hdm_awlen[0]),
        .m_awsize               (mc_ip2hdm_awsize[0]),
        .m_awburst              (mc_ip2hdm_awburst[0]),
        .m_awprot               (mc_ip2hdm_awprot[0]),
        .m_awqos                (mc_ip2hdm_awqos[0]),
        .m_awcache              (mc_ip2hdm_awcache[0]),
        .m_awlock               (mc_ip2hdm_awlock[0]),
        .m_awregion             (mc_ip2hdm_awregion[0]),
        .m_awuser               (mc_ip2hdm_awuser[0]),
        .m_wvalid               (mc_ip2hdm_wvalid[0]),
        .m_wready               (mc_hdm2ip_wready[0]),
        .m_wdata                (mc_ip2hdm_wdata[0]),
        .m_wstrb                (mc_ip2hdm_wstrb[0]),
        .m_wlast                (mc_ip2hdm_wlast[0]),
        .m_wuser                (mc_ip2hdm_wuser[0]),
        .m_bvalid               (mc_hdm2ip_bvalid[0]),
        .m_bready               (mc_ip2hdm_bready[0]),
        .m_bid                  (mc_hdm2ip_bid[0]),
        .m_bresp                (mc_hdm2ip_bresp[0]),
        .m_buser                (mc_hdm2ip_buser[0]),
        .scrub_request          (cxl_local_close),
        .scrub_epoch            (teardown_epoch_cxl),
        .scrub_done             (writer0_lifecycle_done),
        .scrub_ack_epoch        (writer0_lifecycle_ack_epoch)
    );

`endif

`ifndef CXLTEE_NATIVE_HDM0
    cxltee_hdm_record_axi_writer #(
        .MAX_RECORD_BYTES(4096),
        .ADDR_WIDTH(52), .ID_WIDTH(8), .LEN_WIDTH(10), .USER_WIDTH(1)
    ) u_hdm1_secure_writer (
        .clk                    (ip2hdm_clk),
        .rst_n                  (secure_writer_rst_n_sync),
        .keys_valid             (secure_session_valid_cxl &&
                                 !secure_zeroize_cxl && !cxl_local_close),
        .k1_key                 (secure_session_k1_cxl),
        .k2_key                 (secure_session_k2_cxl),
        .session_valid          (secure_session_valid_cxl &&
                                 !secure_zeroize_cxl && !cxl_local_close),
        .session_update         (secure_session_update_cxl),
        .session_revoke         (secure_session_revoke_cxl ||
                                 secure_zeroize_cxl || cxl_local_close),
        .crypto_session_ready   (secure_session1_crypto_ready_cxl),
        .session_id             (secure_session_id_cxl),
        .epoch                  (secure_session_epoch_cxl),
        .direction              (secure_session_direction_cxl),
        .stream_id              (secure_session_stream_id_cxl),
        .initial_sequence       (secure_session_initial_sequence_cxl),
        .busy                   (secure_writer1_busy_cxl),
        .security_error         (),
        .translator_error_status(),

        .s_awvalid              (secure_wr1_awvalid),
        .s_awready              (secure_wr1_awready),
        .s_awid                 (secure_wr1_awid),
        .s_awaddr               (secure_wr1_awaddr),
        .s_awlen                (secure_wr1_awlen),
        .s_awsize               (secure_wr1_awsize),
        .s_awburst              (secure_wr1_awburst),
        .s_awprot                (secure_wr1_awprot),
        .s_awqos                 (secure_wr1_awqos),
        .s_awcache               (secure_wr1_awcache),
        .s_awlock                (secure_wr1_awlock),
        .s_awregion              (secure_wr1_awregion),
        .s_awuser                (secure_wr1_awuser),
        .s_wvalid                (secure_wr1_wvalid),
        .s_wready                (secure_wr1_wready),
        .s_wdata                 (secure_wr1_wdata),
        .s_wstrb                 (secure_wr1_wstrb),
        .s_wlast                 (secure_wr1_wlast),
        .s_wuser                 (secure_wr1_wuser),
        .s_bvalid                (secure_wr1_bvalid),
        .s_bready                (secure_wr1_bready),
        .s_bid                   (secure_wr1_bid),
        .s_bresp                 (secure_wr1_bresp),
        .s_buser                 (secure_wr1_buser),

        .m_awvalid              (mc_ip2hdm_awvalid[1]),
        .m_awready              (mc_hdm2ip_awready[1]),
        .m_awid                 (mc_ip2hdm_awid[1]),
        .m_awaddr               (mc_ip2hdm_awaddr[1]),
        .m_awlen                (mc_ip2hdm_awlen[1]),
        .m_awsize               (mc_ip2hdm_awsize[1]),
        .m_awburst              (mc_ip2hdm_awburst[1]),
        .m_awprot                (mc_ip2hdm_awprot[1]),
        .m_awqos                 (mc_ip2hdm_awqos[1]),
        .m_awcache               (mc_ip2hdm_awcache[1]),
        .m_awlock                (mc_ip2hdm_awlock[1]),
        .m_awregion              (mc_ip2hdm_awregion[1]),
        .m_awuser                (mc_ip2hdm_awuser[1]),
        .m_wvalid                (mc_ip2hdm_wvalid[1]),
        .m_wready                (mc_hdm2ip_wready[1]),
        .m_wdata                 (mc_ip2hdm_wdata[1]),
        .m_wstrb                 (mc_ip2hdm_wstrb[1]),
        .m_wlast                 (mc_ip2hdm_wlast[1]),
        .m_wuser                 (mc_ip2hdm_wuser[1]),
        .m_bvalid                (mc_hdm2ip_bvalid[1]),
        .m_bready                (mc_ip2hdm_bready[1]),
        .m_bid                   (mc_hdm2ip_bid[1]),
        .m_bresp                 (mc_hdm2ip_bresp[1]),
        .m_buser                 (mc_hdm2ip_buser[1]),
        .scrub_request           (cxl_local_close),
        .scrub_epoch             (teardown_epoch_cxl),
        .scrub_done              (writer1_lifecycle_done),
        .scrub_ack_epoch         (writer1_lifecycle_ack_epoch)
    );
`endif

    // ========================================================================
    // Control Signals
    // ========================================================================

    // PF1 CSR AVMM responses are driven by the CXLTEE control mux below.

    // Quiesce handling and CXL reset handshake are now driven inside
    // ed_top_wrapper_typ2_inst (the example design). Removed in Task 4.

    // CSR configuration — DVSEC Flexbus registers fed back to CXL IP.
    // Now driven by ed_top_wrapper_typ2_inst (via cafu_csr0_wrapper inside).
    // The wrapper's POR value mirrors what we used to drive manually here:
    //   96'hc2df0000_00000000_00000006
    // (Task 4: replaced manual assign with wrapper-driven net.)

    // Status outputs
    assign heartbeat = transaction_count;
    assign rocket_active = 1'b0;  // AXI master severed (Task 5); signal stays low

    // ========================================================================
    // P2P DMA Re-Encryption Engine
    // Reads K1 ciphertext from DDR4, re-encrypts to K2, writes to GPU BAR
    // Uses aximm1: read (target_hdm=1 → DDR4), write (target_hdm=0 → GPU)
    // ========================================================================

    // ========================================================================
    // PF1 AVMM — security/control only. PF0 CAFU remains wrapper-owned.
    // ========================================================================
    logic [2:0] pf1_backend_read, pf1_backend_write;
    logic pf1_request_valid;
    logic pf1_bar_key_hit;
    logic pf1_bar_control_hit;
    logic pf1_bar_attest_hit;
    logic pf1_bar_reserved;

    assign pf1_teardown_status_hit = pf1_bar_control_hit &&
        (ip2csr_avmm_address[11:0] >= 12'h028) &&
        (ip2csr_avmm_address[11:0] <= 12'h050) &&
        (ip2csr_avmm_address[2:0] == 3'b000);
    always_comb begin
        teardown_status_readdata_pf1 = 64'b0;
        if (ip2csr_avmm_address[11:0] == 12'h050) begin
            teardown_status_readdata_pf1 = boot_diagnostic_known_pf1 ?
                boot_diagnostic_pf1 : 64'h000000005331ffff;
        end else if (!pf1_status_known) begin
            // PF1 reset loses its status-CDC observation.  Until the current
            // CXL active+epoch snapshot has reconverged, publish an explicit
            // fail-closed/unknown status rather than the CDC reset's clean
            // placeholder.
            if (ip2csr_avmm_address[11:0] == 12'h028)
                teardown_status_readdata_pf1 = 64'h79;
        end else case (ip2csr_avmm_address[11:0])
            12'h028: teardown_status_readdata_pf1 = {
                56'b0,
                teardown_status_clean_pf1 && !teardown_status_fault_pf1,
                !teardown_status_clean_pf1,
                teardown_status_fault_phase_pf1,
                teardown_status_fault_pf1,
                teardown_status_count_pf1 != 0,
                teardown_status_clean_pf1,
                teardown_status_active_pf1
            };
            12'h030: teardown_status_readdata_pf1 =
                teardown_status_count_pf1;
            12'h038: teardown_status_readdata_pf1 =
                teardown_status_last_cycles_pf1;
            12'h040: teardown_status_readdata_pf1 =
                {63'b0, teardown_status_epoch_pf1};
            12'h048: teardown_status_readdata_pf1 =
                {58'b0, teardown_status_cause_pf1};
            default: teardown_status_readdata_pf1 = 64'b0;
        endcase
    end

    assign pf1_request_valid = !ip2csr_avmm_poison;
    assign pf1_bar_key_hit = pf1_request_valid &&
        (ip2csr_avmm_address[21:12] == 10'h000);
    assign pf1_bar_control_hit = pf1_request_valid &&
        (ip2csr_avmm_address[21:12] == 10'h001);
    assign pf1_bar_attest_hit = pf1_request_valid &&
        (ip2csr_avmm_address[21:12] == 10'h002);
    assign pf1_bar_reserved = !(pf1_bar_key_hit ||
                                pf1_bar_control_hit ||
                                pf1_bar_attest_hit);

    // Attestation mailbox CDC: PF1 BAR page 2 -> Rocket/sys_clk. The bridge
    // permits one outstanding transaction, matching the mailbox contract.
    logic attest_cdc_ready;
    logic [63:0] attest_cdc_readdata;
    logic attest_cdc_readdatavalid;
    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_attestation_cdc
    avmm_cdc_bridge #(
        .ADDR_W(12), .DATA_W(64), .BE_W(8), .BURST_W(1)
    ) u_attestation_cdc (
        .m_clk(ip2csr_avmm_clk), .m_rst_n(ip2csr_avmm_rstn),
        .m_read(pf1_backend_read[2]),
        .m_write(pf1_backend_write[2]),
        .m_address(ip2csr_avmm_address[11:0]),
        .m_writedata(ip2csr_avmm_writedata),
        .m_byteenable(ip2csr_avmm_byteenable), .m_burstcount(1'b1),
        .m_ready(attest_cdc_ready), .m_readdata(attest_cdc_readdata),
        .m_readdatavalid(attest_cdc_readdatavalid),
        .m_flush_active(pf1_local_close),
        .m_flush_epoch(teardown_epoch_pf1),
        .m_flush_done(attest_cdc_m_flush_done),
        .m_flush_ack_epoch(attest_cdc_m_flush_ack_epoch),
        .s_clk(sys_clk), .s_rst_n(sys_rst_n_sync),
        .s_read(attest_host_read_sys), .s_write(attest_host_write_sys),
        .s_address(attest_host_address_sys),
        .s_writedata(attest_host_writedata_sys),
        .s_byteenable(attest_host_byteenable_sys), .s_burstcount(),
        .s_ready(!attest_host_waitrequest_sys),
        .s_readdata(attest_host_readdata_sys),
        .s_readdatavalid(attest_host_readdatavalid_sys),
        .s_flush_active(sys_local_close),
        .s_flush_epoch(teardown_epoch_sys),
        .s_flush_done(attest_cdc_s_flush_done),
        .s_flush_ack_epoch(attest_cdc_s_flush_ack_epoch)
    );

    // ========================================================================
    // SDM Mailbox Client IP for documented SDM commands.
    // Generated by gen_sdm_mailbox.tcl and connected to the Agilex 7 SDM hard
    // block.  This interface is neither an entropy source nor proof that the
    // loaded configuration was authenticated; those require separate,
    // fail-closed providers.
    // ========================================================================
    sdm_mailbox_hw u_sdm_mbox (
        .clk_clk                (sys_clk),
        .reset_reset            (!sys_rst_n_sync),
        .avmm_address           (sdm_avmm_address),
        .avmm_write             (sdm_avmm_write),
        .avmm_read              (sdm_avmm_read),
        .avmm_writedata         (sdm_avmm_writedata),
        .avmm_readdata          (sdm_avmm_readdata),
        .avmm_readdatavalid     (sdm_avmm_readdatavalid),
        .avmm_waitrequest       (sdm_avmm_waitrequest),
        .irq_irq                ()
    );

    // ========================================================================
    // key_install_mailbox — host writes 152-byte HMAC-authenticated install msg
    // via CXL.io BAR; Rocket reads payload via TEE_CSR MMIO.
    // ========================================================================
    //
    // Mailbox is clocked on ip2csr_avmm_clk (PF1). msg_* outputs
    // are CDC'd to sys_clk for the Rocket to consume.
    //
    // BAR address decode (within ip2csr_avmm_address):
    //   addr[11:0] ∈ [0x000, 0xFFF]  → key_install_mailbox (payload + status)
    //   anything else                → return 0, no waitrequest
    // (Future: addr[12]+ → stream_router OUT_BAR window in Phase 4c)

    logic        kim_avmm_waitrequest;
    logic [63:0] kim_avmm_readdata;
    logic        kim_avmm_readdatavalid;

    logic              kim_msg_ready_avmm;
    logic [18:0][63:0] kim_msg_data_avmm;     // packed: 19 × 64-bit
    logic              kim_msg_consume_avmm;

    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_key_install_mbox
    key_install_mailbox u_key_install_mbox (
        .clk            (ip2csr_avmm_clk),
        .rst_n          (ip2csr_avmm_rstn),
        .avmm_address   (ip2csr_avmm_address),
        .avmm_write     (pf1_backend_write[0]),
        .avmm_read      (pf1_backend_read[0]),
        .avmm_writedata (ip2csr_avmm_writedata),
        .avmm_byteenable(ip2csr_avmm_byteenable),
        .avmm_waitrequest    (kim_avmm_waitrequest),
        .avmm_readdata       (kim_avmm_readdata),
        .avmm_readdatavalid  (kim_avmm_readdatavalid),
        .msg_ready      (kim_msg_ready_avmm),
        .msg_data       (kim_msg_data_avmm),
        .msg_consume    (kim_msg_consume_avmm),
        .scrub_request  (pf1_local_close),
        .scrub_epoch    (teardown_epoch_pf1),
        .scrub_done     (kim_scrub_done),
        .scrub_ack_epoch(kim_scrub_ack_epoch)
    );

    // CDC msg_ready: ip2csr_avmm_clk -> sys_clk (2-FF synchronizer).
    // msg_data is held stable on the AVMM side from at least 2 cycles before
    // msg_ready asserts until msg_consume clears it, so a simple 2-FF on
    // msg_ready is sufficient (Rocket reads msg_data combinationally only
    // after observing msg_ready_sys=1, with another cycle of margin).
    logic [1:0] kim_msg_ready_sync;
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) kim_msg_ready_sync <= 2'b00;
        else                 kim_msg_ready_sync <= {kim_msg_ready_sync[0], kim_msg_ready_avmm};
    end
    assign kim_msg_ready_sys = kim_msg_ready_sync[1];

    // CDC msg_data: cross from AVMM domain to sys_clk via 2-FF pipeline.
    // Safe because msg_data is stable while msg_ready=1; we delay 2 cycles
    // behind msg_ready so the data has settled by the time Rocket reads.
    logic [18:0][63:0] kim_msg_data_pipe;
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) begin
            kim_msg_data_pipe <= '0;
            kim_msg_data_sys  <= '0;
        end else begin
            kim_msg_data_pipe <= kim_msg_data_avmm;
            kim_msg_data_sys  <= kim_msg_data_pipe;
        end
    end

    // CDC msg_consume: sys_clk -> ip2csr_avmm_clk via toggle handshake.
    logic        kim_consume_toggle_sys;
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync)        kim_consume_toggle_sys <= 1'b0;
        else if (kim_msg_consume_sys) kim_consume_toggle_sys <= ~kim_consume_toggle_sys;
    end
    logic [2:0] kim_consume_sync_avmm;
    always_ff @(posedge ip2csr_avmm_clk or negedge ip2csr_avmm_rstn) begin
        if (!ip2csr_avmm_rstn) kim_consume_sync_avmm <= 3'b0;
        else                    kim_consume_sync_avmm <= {kim_consume_sync_avmm[1:0], kim_consume_toggle_sys};
    end
    assign kim_msg_consume_avmm = kim_consume_sync_avmm[2] ^ kim_consume_sync_avmm[1];

    // CXL.io GPU pull aperture. Default fixed-pattern mode lets software prove
    // GPU reads from the FPGA BAR before the HDM crypto stream is connected.
    logic        pull_avmm_waitrequest;
    logic [63:0] pull_avmm_readdata;
    logic        pull_avmm_readdatavalid;
    logic [21:0] pull_avmm_address;
    logic [31:0] pull_fifo_credits;
    logic [31:0] pull_fifo_fill;
    logic [7:0]  pull_error_status;
    logic        pf1_session_reset_write;

    assign pull_avmm_address = {10'h0, ip2csr_avmm_address[11:0]};
    assign pf1_session_reset_write = ip2csr_avmm_write &&
        pf1_bar_control_hit &&
        (ip2csr_avmm_address[11:0] == 12'h020);

    (* preserve, dont_merge *) // CXLTEE_NETLIST_PROOF_PRESERVE:u_gpu_pull_window
    cxl_gpu_pull_window u_gpu_pull_window (
        .clk                 (ip2csr_avmm_clk),
        .rst_n               (ip2csr_avmm_rstn),
        .avmm_address        (pull_avmm_address),
        .avmm_write          (pf1_backend_write[1]),
        .avmm_read           (pf1_backend_read[1]),
        .avmm_writedata      (ip2csr_avmm_writedata),
        .avmm_byteenable     (ip2csr_avmm_byteenable),
        .avmm_waitrequest    (pull_avmm_waitrequest),
        .avmm_readdata       (pull_avmm_readdata),
        .avmm_readdatavalid  (pull_avmm_readdatavalid),
        .stream_valid        (pull_stream_valid),
        .stream_ready        (pull_stream_ready),
        .stream_data         (pull_stream_data),
        .fifo_credits        (pull_fifo_credits),
        .fifo_fill           (pull_fifo_fill),
        .error_status        (pull_error_status),
        .session_reset_request(session_reset_request_pf1),
        .session_reset_accepted(session_reset_accepted_pf1),
        .scrub_request       (pf1_local_close),
        .scrub_epoch         (teardown_epoch_pf1),
        .scrub_done          (pull_scrub_done),
        .scrub_ack_epoch     (pull_scrub_ack_epoch)
    );

    assign cafu2ip_avmm_waitrequest = wrapper_cafu2ip_avmm_waitrequest;
    assign cafu2ip_avmm_readdata = wrapper_cafu2ip_avmm_readdata;
    assign cafu2ip_avmm_readdatavalid = wrapper_cafu2ip_avmm_readdatavalid;

    cxltee_pf1_response_router u_pf1_response_router (
        .clk(ip2csr_avmm_clk), .rst_n(ip2csr_avmm_rstn),
        .host_read(ip2csr_avmm_read), .host_write(ip2csr_avmm_write),
        .key_hit(pf1_bar_key_hit), .control_hit(pf1_bar_control_hit),
        .attest_hit(pf1_bar_attest_hit), .status_hit(pf1_teardown_status_hit),
        .reset_write(pf1_session_reset_write),
        .reset_ready(session_reset_transport_ready_pf1),
        .local_close(pf1_local_close),
        .status_data(teardown_status_readdata_pf1),
        .backend_wait({!attest_cdc_ready, pull_avmm_waitrequest,
                       kim_avmm_waitrequest}),
        .backend_valid({attest_cdc_readdatavalid, pull_avmm_readdatavalid,
                        kim_avmm_readdatavalid}),
        .backend_data({attest_cdc_readdata, pull_avmm_readdata,
                       kim_avmm_readdata}),
        .backend_read(pf1_backend_read), .backend_write(pf1_backend_write),
        .host_wait(csr2ip_avmm_waitrequest),
        .host_valid(csr2ip_avmm_readdatavalid), .host_data(csr2ip_avmm_readdata)
    );

endmodule

`ifdef CXLTEE_NATIVE_HDM0
 `undef CXLTEE_NATIVE_HDM0
`endif
