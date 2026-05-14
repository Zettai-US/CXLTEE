// rv64_cxl_fpga_top.sv - Full CXL FPGA Integration
// Architecture: DigitalTop (Rocket+L2) -> AXI4 Width Conv -> Intel R-Tile CXL IP
//
// This module integrates our RocketChip with Intel CXL R-Tile IP.
// All 512-bit AXI buses are INTERNAL - only ~100 pins exposed externally.

module rv64_cxl_fpga_top (
    // ========================================================================
    // External clocks and resets (minimal external pins)
    // ========================================================================
    input  logic        refclk0,           // 100 MHz reference clock
    input  logic        refclk1,           // 100 MHz reference clock
    input  logic        refclk4,           // 156.25 MHz reference clock
    input  logic        resetn,            // PCIe PERST# (matches ia780i_pinout.tcl PIN_L31)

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
    input  [1:0]        mem_refclk,         // EMIF PLL reference clock
    output [1:0][0:0]   mem_ck,             // DDR4 differential clock
    output [1:0][0:0]   mem_ck_n,
    output [1:0][16:0]  mem_a,              // Address
    output [1:0]        mem_act_n,          // Activate
    output [1:0][1:0]   mem_ba,             // Bank address
    output [1:0][1:0]   mem_bg,             // Bank group
    output [1:0][0:0]   mem_cke,            // Clock enable
    output [1:0][0:0]   mem_cs_n,           // Chip select
    output [1:0][0:0]   mem_odt,            // On-die termination
    output [1:0]        mem_reset_n,        // DDR4 reset (NOT PCIe PERST#)
    output [1:0]        mem_par,            // Parity
    input  [1:0]        mem_alert_n,
    input  [1:0]        mem_oct_rzqin,      // On-chip termination reference
    inout  [1:0][71:0]  mem_dq,             // 72-bit: 64 data + 8 ECC
    inout  [1:0][8:0]   mem_dqs,            // 9 byte lanes
    inout  [1:0][8:0]   mem_dqs_n,
    inout  [1:0][8:0]   mem_dbi_n,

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
    logic nInit_done;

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
    // Intel Reset Release IP — proper FPGA configuration done sequencing.
    // nInit_done is active-low: 0 = fabric ready, 1 = still initializing.
    // The hard macro correctly sequences with the Agilex config controller,
    // which the R-Tile requires for link training.
    // ==========================================================================
    intel_reset_release u_reset_release (
        .ninit_done (nInit_done)
    );

    // Internal AXI4 signals (512-bit, internal to FPGA)
    logic        axi_awvalid;
    logic        axi_awready;
    logic [11:0] axi_awid;
    logic [63:0] axi_awaddr;
    logic [9:0]  axi_awlen;
    logic [2:0]  axi_awsize;
    logic [1:0]  axi_awburst;
    logic [2:0]  axi_awprot;
    logic [3:0]  axi_awqos;
    logic [6:0]  axi_awuser;
    logic [3:0]  axi_awcache;
    logic [1:0]  axi_awlock;
    logic [3:0]  axi_awregion;
    logic [5:0]  axi_awatop;

    logic [511:0] axi_wdata;
    logic [63:0]  axi_wstrb;
    logic         axi_wlast;
    logic         axi_wuser;
    logic         axi_wvalid;
    logic         axi_wready;

    logic [11:0] axi_bid;
    logic [1:0]  axi_bresp;
    logic [3:0]  axi_buser;
    logic        axi_bvalid;
    logic        axi_bready;

    logic [11:0] axi_arid;
    logic [63:0] axi_araddr;
    logic [9:0]  axi_arlen;
    logic [2:0]  axi_arsize;
    logic [1:0]  axi_arburst;
    logic [2:0]  axi_arprot;
    logic [3:0]  axi_arqos;
    logic [5:0]  axi_aruser;
    logic        axi_arvalid;
    logic [3:0]  axi_arcache;
    logic [1:0]  axi_arlock;
    logic [3:0]  axi_arregion;
    logic        axi_arready;

    logic [11:0]  axi_rid;
    logic [511:0] axi_rdata;
    logic [1:0]   axi_rresp;
    logic         axi_rlast;
    logic         axi_ruser;
    logic         axi_rvalid;
    logic         axi_rready;

    // UIO TLP TX credit init loopback wires
    logic [2:0]  tx_hcrdt_init;
    logic [2:0]  tx_dcrdt_init;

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

        // Memory size config (DDR4 capacity in bytes, from EMIF cal)
        // 2 channels, each 2^ADDR_WIDTH * 64 bytes (64B per Avalon word)
        .mc2ip_memsize                     (64'((2**(ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH)) << 6) * 2),

        // CXL physical interface
        .cxl_rx_n                          (cxl_rx_n),
        .cxl_rx_p                          (cxl_rx_p),
        .cxl_tx_n                          (cxl_tx_n),
        .cxl_tx_p                          (cxl_tx_p),

        // Memory controller status (from EMIF calibration)
        // Pass through truthfully: MemHWInit must succeed so Phase 0 config
        // writes can reach DDR4.  Data-path security is handled by the memory
        // MemHWInit status from EMIF calibration.
        .mc2ip_0_sr_status                 ({3'b0, emif_cal_fail, emif_cal_success}),
        .mc2ip_1_sr_status                 (5'b0),  // Channel 1 unused (mirrors firesim_qts/rv64_cxl_full)

        // Quiesce
        .ip2cafu_quiesce_req               (ip2cafu_quiesce_req),
        .cafu2ip_quiesce_ack               (cafu2ip_quiesce_ack),

        // AXI4 Master Channel 0 (from RocketChip)
        .cafu2ip_aximm0_awid               (axi_awid),
        .cafu2ip_aximm0_awaddr             (axi_awaddr),
        .cafu2ip_aximm0_awlen              (axi_awlen),
        .cafu2ip_aximm0_awsize             (axi_awsize),
        .cafu2ip_aximm0_awburst            (axi_awburst),
        .cafu2ip_aximm0_awprot             (axi_awprot),
        .cafu2ip_aximm0_awqos              (axi_awqos),
        .cafu2ip_aximm0_awuser             (axi_awuser),
        .cafu2ip_aximm0_awvalid            (axi_awvalid),
        .cafu2ip_aximm0_awcache            (axi_awcache),
        .cafu2ip_aximm0_awlock             (axi_awlock),
        .cafu2ip_aximm0_awregion           (axi_awregion),
        .cafu2ip_aximm0_awatop             (axi_awatop),
        .ip2cafu_aximm0_awready            (axi_awready),

        .cafu2ip_aximm0_wdata              (axi_wdata),
        .cafu2ip_aximm0_wstrb              (axi_wstrb),
        .cafu2ip_aximm0_wlast              (axi_wlast),
        .cafu2ip_aximm0_wuser              (axi_wuser),
        .cafu2ip_aximm0_wvalid             (axi_wvalid),
        .ip2cafu_aximm0_wready             (axi_wready),

        .ip2cafu_aximm0_bid                (axi_bid),
        .ip2cafu_aximm0_bresp              (axi_bresp),
        .ip2cafu_aximm0_buser              (axi_buser),
        .ip2cafu_aximm0_bvalid             (axi_bvalid),
        .cafu2ip_aximm0_bready             (axi_bready),

        .cafu2ip_aximm0_arid               (axi_arid),
        .cafu2ip_aximm0_araddr             (axi_araddr),
        .cafu2ip_aximm0_arlen              (axi_arlen),
        .cafu2ip_aximm0_arsize             (axi_arsize),
        .cafu2ip_aximm0_arburst            (axi_arburst),
        .cafu2ip_aximm0_arprot             (axi_arprot),
        .cafu2ip_aximm0_arqos              (axi_arqos),
        .cafu2ip_aximm0_aruser             (axi_aruser),
        .cafu2ip_aximm0_arvalid            (axi_arvalid),
        .cafu2ip_aximm0_arcache            (axi_arcache),
        .cafu2ip_aximm0_arlock             (axi_arlock),
        .cafu2ip_aximm0_arregion           (axi_arregion),
        .ip2cafu_aximm0_arready            (axi_arready),

        .ip2cafu_aximm0_rid                (axi_rid),
        .ip2cafu_aximm0_rdata              (axi_rdata),
        .ip2cafu_aximm0_rresp              (axi_rresp),
        .ip2cafu_aximm0_rlast              (axi_rlast),
        .ip2cafu_aximm0_ruser              (axi_ruser),
        .ip2cafu_aximm0_rvalid             (axi_rvalid),
        .cafu2ip_aximm0_rready             (axi_rready),

        // Channel 1 - P2P DMA Engine (read DDR4, write GPU BAR)
        .cafu2ip_aximm1_awid               (dma_awid),
        .cafu2ip_aximm1_awaddr             (dma_awaddr),
        .cafu2ip_aximm1_awlen              (dma_awlen),
        .cafu2ip_aximm1_awsize             (dma_awsize),
        .cafu2ip_aximm1_awburst            (dma_awburst),
        .cafu2ip_aximm1_awprot             (dma_awprot),
        .cafu2ip_aximm1_awqos              (dma_awqos),
        .cafu2ip_aximm1_awuser             (dma_awuser),
        .cafu2ip_aximm1_awvalid            (dma_awvalid),
        .cafu2ip_aximm1_awcache            (dma_awcache),
        .cafu2ip_aximm1_awlock             (dma_awlock),
        .cafu2ip_aximm1_awregion           (dma_awregion),
        .cafu2ip_aximm1_awatop             (dma_awatop),
        .ip2cafu_aximm1_awready            (dma_awready),
        .cafu2ip_aximm1_wdata              (dma_wdata),
        .cafu2ip_aximm1_wstrb              (dma_wstrb),
        .cafu2ip_aximm1_wlast              (dma_wlast),
        .cafu2ip_aximm1_wuser              (dma_wuser),
        .cafu2ip_aximm1_wvalid             (dma_wvalid),
        .ip2cafu_aximm1_wready             (dma_wready),
        .ip2cafu_aximm1_bid                (dma_bid),
        .ip2cafu_aximm1_bresp              (dma_bresp),
        .ip2cafu_aximm1_buser              (),
        .ip2cafu_aximm1_bvalid             (dma_bvalid),
        .cafu2ip_aximm1_bready             (dma_bready),
        .cafu2ip_aximm1_arid               (dma_arid),
        .cafu2ip_aximm1_araddr             (dma_araddr),
        .cafu2ip_aximm1_arlen              (dma_arlen),
        .cafu2ip_aximm1_arsize             (dma_arsize),
        .cafu2ip_aximm1_arburst            (dma_arburst),
        .cafu2ip_aximm1_arprot             (dma_arprot),
        .cafu2ip_aximm1_arqos              (dma_arqos),
        .cafu2ip_aximm1_aruser             (dma_aruser),
        .cafu2ip_aximm1_arvalid            (dma_arvalid),
        .cafu2ip_aximm1_arcache            (dma_arcache),
        .cafu2ip_aximm1_arlock             (dma_arlock),
        .cafu2ip_aximm1_arregion           (dma_arregion),
        .ip2cafu_aximm1_arready            (dma_arready),
        .ip2cafu_aximm1_rid                (dma_rid),
        .ip2cafu_aximm1_rdata              (dma_rdata),
        .ip2cafu_aximm1_rresp              (dma_rresp),
        .ip2cafu_aximm1_rlast              (dma_rlast),
        .ip2cafu_aximm1_ruser              (),
        .ip2cafu_aximm1_rvalid             (dma_rvalid),
        .cafu2ip_aximm1_rready             (dma_rready),

        // CSR configuration
        .cafu2ip_csr0_cfg_if               (cafu2ip_csr0_cfg_if),
        .ip2cafu_csr0_cfg_if               (ip2cafu_csr0_cfg_if),

        // CSR AVMM interface — respond to reads with zero data (prevent IP stall)
        .ip2csr_avmm_clk                   (csr_avmm_clk),
        .ip2csr_avmm_rstn                  (csr_avmm_rstn),
        .csr2ip_avmm_waitrequest           (1'b0),
        .csr2ip_avmm_readdata              (64'h0),
        .csr2ip_avmm_readdatavalid         (csr_avmm_rdvalid),
        .ip2csr_avmm_writedata             (),
        .ip2csr_avmm_poison                (),
        .ip2csr_avmm_address               (),
        .ip2csr_avmm_write                 (),
        .ip2csr_avmm_read                  (csr_avmm_read),
        .ip2csr_avmm_byteenable            (),

        // CAFU AVMM interface → DMA MMIO bridge (host-side control)
        .ip2cafu_avmm_clk                  (ip2cafu_avmm_clk),
        .ip2cafu_avmm_rstn                 (ip2cafu_avmm_rstn),
        .cafu2ip_avmm_waitrequest          (kim_avmm_waitrequest),
        .cafu2ip_avmm_readdata             (cafu_rd_data),
        .cafu2ip_avmm_readdatavalid        (cafu_rd_valid),
        .ip2cafu_avmm_burstcount           (),
        .ip2cafu_avmm_writedata            (cafu_avmm_writedata),
        .ip2cafu_avmm_poison               (),
        .ip2cafu_avmm_address              (cafu_avmm_address),
        .ip2cafu_avmm_write                (cafu_avmm_write),
        .ip2cafu_avmm_read                 (cafu_avmm_read),
        .ip2cafu_avmm_byteenable           (),

        // GPF Phase 2 — ack immediately (no persistent cache to flush)
        .ip2usr_gpf_ph2_req_o              (),
        .usr2ip_gpf_ph2_ack_i              (1'b1),

        // Cache eviction policy (00 = writeback, default)
        .usr2ip_cache_evict_policy         (2'b00),

        // QoS device load (no load reporting)
        .usr2ip_qos_devload                (2'b00),

        // AXI-ST coherency interface — accept all, no CXL.cache in this design
        .ip2cafu_axistd0_tvalid            (),
        .ip2cafu_axistd0_tdata             (),
        .ip2cafu_axistd0_tstrb             (),
        .ip2cafu_axistd0_tdest             (),
        .ip2cafu_axistd0_tkeep             (),
        .ip2cafu_axistd0_tlast             (),
        .ip2cafu_axistd0_tid               (),
        .ip2cafu_axistd0_tuser             (),
        .cafu2ip_axistd0_tready            (1'b1),
        .ip2cafu_axisth0_tvalid            (),
        .ip2cafu_axisth0_tdata             (),
        .ip2cafu_axisth0_tstrb             (),
        .ip2cafu_axisth0_tdest             (),
        .ip2cafu_axisth0_tkeep             (),
        .ip2cafu_axisth0_tlast             (),
        .ip2cafu_axisth0_tid               (),
        .ip2cafu_axisth0_tuser             (),
        .cafu2ip_axisth0_tready            (1'b1),

        // AFU configuration - defaults
        .ccv_afu_conf_base_addr_high       (),
        .ccv_afu_conf_base_addr_high_valid (),
        .ccv_afu_conf_base_addr_low        (),
        .ccv_afu_conf_base_addr_low_valid  (),

        // PCIe Device Serial Number (required for DVSEC population)
        .dev_serial_num                    (64'h0000_0001_0000_0001),
        .dev_serial_num_valid              (1'b1),

        // CXL Reset handshake — follow req with 1-cycle delay (per ed_top_wrapper)
        .usr2ip_cxlreset_initiate          (1'b0),
        .usr2ip_cxlreset_ack               (cxlreset_ack_r),
        .ip2usr_cxlreset_req               (cxlreset_req),
        .ip2usr_cxlreset_error             (),
        .ip2usr_cxlreset_complete          (),

        // UIO TLP TX credit init — loopback ack immediately
        .ip2uio_tx_st_Hcrdt_init           (tx_hcrdt_init),
        .uio2ip_tx_st_Hcrdt_init_ack       (tx_hcrdt_init),
        .ip2uio_tx_st_Hcrdt_update         (),
        .ip2uio_tx_st_Hcrdt_update_cnt     (),
        .ip2uio_tx_st_Dcrdt_init           (tx_dcrdt_init),
        .uio2ip_tx_st_Dcrdt_init_ack       (tx_dcrdt_init),
        .ip2uio_tx_st_Dcrdt_update         (),
        .ip2uio_tx_st_Dcrdt_update_cnt     (),

        // UIO TLP RX credits — advertise infinite (not using UIO path)
        .uio2ip_rx_st_Hcrdt_init           (3'b0),
        .uio2ip_rx_st_Hcrdt_update         (3'b0),
        .uio2ip_rx_st_Hcrdt_update_cnt     (6'b0),
        .uio2ip_rx_st_Dcrdt_init           (3'b0),
        .uio2ip_rx_st_Dcrdt_update         (3'b0),
        .uio2ip_rx_st_Dcrdt_update_cnt     (12'b0),

        // AXI-ST coherency channel 1 — accept all (no CXL.cache). Mirrors
        // firesim_qts/rv64_cxl_full; required so NUM_OF_SLICES=2 IP doesn't
        // float its slice-1 AXIS ports (gating link training).
        .ip2cafu_axistd1_tvalid            (),
        .ip2cafu_axistd1_tdata             (),
        .ip2cafu_axistd1_tstrb             (),
        .ip2cafu_axistd1_tdest             (),
        .ip2cafu_axistd1_tkeep             (),
        .ip2cafu_axistd1_tlast             (),
        .ip2cafu_axistd1_tid               (),
        .ip2cafu_axistd1_tuser             (),
        .cafu2ip_axistd1_tready            (1'b1),
        .ip2cafu_axisth1_tvalid            (),
        .ip2cafu_axisth1_tdata             (),
        .ip2cafu_axisth1_tstrb             (),
        .ip2cafu_axisth1_tdest             (),
        .ip2cafu_axisth1_tkeep             (),
        .ip2cafu_axisth1_tlast             (),
        .ip2cafu_axisth1_tid               (),
        .ip2cafu_axisth1_tuser             (),
        .cafu2ip_axisth1_tready            (1'b1),

        // PCIe config
        .pf0_max_payload_size              (),
        .pf0_max_read_request_size         (),
        .pf0_bus_master_en                 (),
        .pf0_memory_access_en              (),
        .pf1_max_payload_size              (),
        .pf1_max_read_request_size         (),
        .pf1_bus_master_en                 (),
        .pf1_memory_access_en              (),
        .pf0_msix_enable                   (),
        .pf0_msix_fn_mask                  (),
        .pf1_msix_enable                   (),
        .pf1_msix_fn_mask                  (),

        // HDM AXI4 Channel 0 (host CXL.mem → DDR4)
        .ip2hdm_aximm0_awvalid             (hdm0_awvalid),
        .ip2hdm_aximm0_awid                (hdm0_awid),
        .ip2hdm_aximm0_awaddr              (hdm0_awaddr),
        .ip2hdm_aximm0_awlen               (hdm0_awlen),
        .ip2hdm_aximm0_awsize              (hdm0_awsize),
        .ip2hdm_aximm0_awburst             (hdm0_awburst),
        .ip2hdm_aximm0_awprot              (),
        .ip2hdm_aximm0_awqos               (),
        .ip2hdm_aximm0_awcache             (),
        .ip2hdm_aximm0_awlock              (),
        .ip2hdm_aximm0_awregion            (),
        .ip2hdm_aximm0_awuser              (),
        .hdm2ip_aximm0_awready             (hdm0_awready),
        .ip2hdm_aximm0_wvalid              (hdm0_wvalid),
        .ip2hdm_aximm0_wdata               (hdm0_wdata),
        .ip2hdm_aximm0_wstrb               (hdm0_wstrb),
        .ip2hdm_aximm0_wlast               (hdm0_wlast),
        .ip2hdm_aximm0_wuser               (),
        .hdm2ip_aximm0_wready              (hdm0_wready),
        .hdm2ip_aximm0_bvalid              (hdm0_bvalid),
        .hdm2ip_aximm0_bid                 (hdm0_bid),
        .hdm2ip_aximm0_bresp               (hdm0_bresp),
        .hdm2ip_aximm0_buser               (1'b0),
        .ip2hdm_aximm0_bready              (hdm0_bready),
        .ip2hdm_aximm0_arvalid             (hdm0_arvalid),
        .ip2hdm_aximm0_arid                (hdm0_arid),
        .ip2hdm_aximm0_araddr              (hdm0_araddr),
        .ip2hdm_aximm0_arlen               (hdm0_arlen),
        .ip2hdm_aximm0_arsize              (hdm0_arsize),
        .ip2hdm_aximm0_arburst             (hdm0_arburst),
        .ip2hdm_aximm0_arprot              (),
        .ip2hdm_aximm0_arqos               (),
        .ip2hdm_aximm0_arcache             (),
        .ip2hdm_aximm0_arlock              (),
        .ip2hdm_aximm0_arregion            (),
        .ip2hdm_aximm0_aruser              (),
        .hdm2ip_aximm0_arready             (hdm0_arready),
        .hdm2ip_aximm0_rvalid              (hdm0_rvalid),
        .hdm2ip_aximm0_rid                 (hdm0_rid),
        .hdm2ip_aximm0_rdata               (hdm0_rdata),
        .hdm2ip_aximm0_rresp               (hdm0_rresp),
        .hdm2ip_aximm0_rlast               (hdm0_rlast),
        .hdm2ip_aximm0_ruser               (1'b0),
        .ip2hdm_aximm0_rready              (hdm0_rready),

        // HDM AXI4 Channel 1 — IP has NUM_OF_SLICES=2 so slice-1 HDM ports
        // must be connected. hdm1_* nets are declared but undriven downstream
        // (emif_1 consumer not present); the IP just needs a clean hookup so
        // its slice-1 state machine doesn't block link training.
        .ip2hdm_aximm1_awvalid             (hdm1_awvalid),
        .ip2hdm_aximm1_awid                (hdm1_awid),
        .ip2hdm_aximm1_awaddr              (hdm1_awaddr),
        .ip2hdm_aximm1_awlen               (hdm1_awlen),
        .ip2hdm_aximm1_awsize              (hdm1_awsize),
        .ip2hdm_aximm1_awburst             (hdm1_awburst),
        .ip2hdm_aximm1_awprot              (),
        .ip2hdm_aximm1_awqos               (),
        .ip2hdm_aximm1_awcache             (),
        .ip2hdm_aximm1_awlock              (),
        .ip2hdm_aximm1_awregion            (),
        .ip2hdm_aximm1_awuser              (),
        .hdm2ip_aximm1_awready             (hdm1_awready),
        .ip2hdm_aximm1_wvalid              (hdm1_wvalid),
        .ip2hdm_aximm1_wdata               (hdm1_wdata),
        .ip2hdm_aximm1_wstrb               (hdm1_wstrb),
        .ip2hdm_aximm1_wlast               (hdm1_wlast),
        .ip2hdm_aximm1_wuser               (),
        .hdm2ip_aximm1_wready              (hdm1_wready),
        .hdm2ip_aximm1_bvalid              (hdm1_bvalid),
        .hdm2ip_aximm1_bid                 (hdm1_bid),
        .hdm2ip_aximm1_bresp               (hdm1_bresp),
        .hdm2ip_aximm1_buser               (1'b0),
        .ip2hdm_aximm1_bready              (hdm1_bready),
        .ip2hdm_aximm1_arvalid             (hdm1_arvalid),
        .ip2hdm_aximm1_arid                (hdm1_arid),
        .ip2hdm_aximm1_araddr              (hdm1_araddr),
        .ip2hdm_aximm1_arlen               (hdm1_arlen),
        .ip2hdm_aximm1_arsize              (hdm1_arsize),
        .ip2hdm_aximm1_arburst             (hdm1_arburst),
        .ip2hdm_aximm1_arprot              (),
        .ip2hdm_aximm1_arqos               (),
        .ip2hdm_aximm1_arcache             (),
        .ip2hdm_aximm1_arlock              (),
        .ip2hdm_aximm1_arregion            (),
        .ip2hdm_aximm1_aruser              (),
        .hdm2ip_aximm1_arready             (hdm1_arready),
        .hdm2ip_aximm1_rvalid              (hdm1_rvalid),
        .hdm2ip_aximm1_rid                 (hdm1_rid),
        .hdm2ip_aximm1_rdata               (hdm1_rdata),
        .hdm2ip_aximm1_rresp               (hdm1_rresp),
        .hdm2ip_aximm1_rlast               (hdm1_rlast),
        .hdm2ip_aximm1_ruser               (1'b0),
        .ip2hdm_aximm1_rready              (hdm1_rready),

        // ====================================================================
        // PIPE PHY Interface (16 lanes, virtual pins for hardware)
        // ====================================================================
        .phy_sys_ial_0__pipe_Reset_l          (phy_sys_ial_0__pipe_Reset_l),
        .phy_sys_ial_1__pipe_Reset_l          (phy_sys_ial_1__pipe_Reset_l),
        .phy_sys_ial_2__pipe_Reset_l          (phy_sys_ial_2__pipe_Reset_l),
        .phy_sys_ial_3__pipe_Reset_l          (phy_sys_ial_3__pipe_Reset_l),
        .phy_sys_ial_4__pipe_Reset_l          (phy_sys_ial_4__pipe_Reset_l),
        .phy_sys_ial_5__pipe_Reset_l          (phy_sys_ial_5__pipe_Reset_l),
        .phy_sys_ial_6__pipe_Reset_l          (phy_sys_ial_6__pipe_Reset_l),
        .phy_sys_ial_7__pipe_Reset_l          (phy_sys_ial_7__pipe_Reset_l),
        .phy_sys_ial_8__pipe_Reset_l          (phy_sys_ial_8__pipe_Reset_l),
        .phy_sys_ial_9__pipe_Reset_l          (phy_sys_ial_9__pipe_Reset_l),
        .phy_sys_ial_10__pipe_Reset_l          (phy_sys_ial_10__pipe_Reset_l),
        .phy_sys_ial_11__pipe_Reset_l          (phy_sys_ial_11__pipe_Reset_l),
        .phy_sys_ial_12__pipe_Reset_l          (phy_sys_ial_12__pipe_Reset_l),
        .phy_sys_ial_13__pipe_Reset_l          (phy_sys_ial_13__pipe_Reset_l),
        .phy_sys_ial_14__pipe_Reset_l          (phy_sys_ial_14__pipe_Reset_l),
        .phy_sys_ial_15__pipe_Reset_l          (phy_sys_ial_15__pipe_Reset_l),
        .o_phy_0_pipe_TxDataValid          (o_phy_0_pipe_TxDataValid),
        .o_phy_0_pipe_TxData               (o_phy_0_pipe_TxData),
        .o_phy_0_pipe_TxDetRxLpbk          (o_phy_0_pipe_TxDetRxLpbk),
        .o_phy_0_pipe_TxElecIdle           (o_phy_0_pipe_TxElecIdle),
        .o_phy_0_pipe_PowerDown            (o_phy_0_pipe_PowerDown),
        .o_phy_0_pipe_Rate                 (o_phy_0_pipe_Rate),
        .o_phy_0_pipe_PclkChangeAck        (o_phy_0_pipe_PclkChangeAck),
        .o_phy_0_pipe_PCLKRate             (o_phy_0_pipe_PCLKRate),
        .o_phy_0_pipe_Width                (o_phy_0_pipe_Width),
        .o_phy_0_pipe_PCLK                 (o_phy_0_pipe_PCLK),
        .o_phy_0_pipe_rxelecidle_disable   (o_phy_0_pipe_rxelecidle_disable),
        .o_phy_0_pipe_txcmnmode_disable    (o_phy_0_pipe_txcmnmode_disable),
        .o_phy_0_pipe_srisenable           (o_phy_0_pipe_srisenable),
        .o_phy_0_pipe_RxStandby            (o_phy_0_pipe_RxStandby),
        .o_phy_0_pipe_RxTermination        (o_phy_0_pipe_RxTermination),
        .o_phy_0_pipe_RxWidth              (o_phy_0_pipe_RxWidth),
        .o_phy_0_pipe_M2P_MessageBus       (o_phy_0_pipe_M2P_MessageBus),
        .o_phy_0_pipe_rxbitslip_req        (o_phy_0_pipe_rxbitslip_req),
        .o_phy_0_pipe_rxbitslip_va         (o_phy_0_pipe_rxbitslip_va),
        .i_phy_0_pipe_RxClk               (i_phy_0_pipe_RxClk),
        .i_phy_0_pipe_RxValid             (i_phy_0_pipe_RxValid),
        .i_phy_0_pipe_RxData              (i_phy_0_pipe_RxData),
        .i_phy_0_pipe_RxElecIdle          (i_phy_0_pipe_RxElecIdle),
        .i_phy_0_pipe_RxStatus            (i_phy_0_pipe_RxStatus),
        .i_phy_0_pipe_RxStandbyStatus     (i_phy_0_pipe_RxStandbyStatus),
        .i_phy_0_pipe_PhyStatus           (i_phy_0_pipe_PhyStatus),
        .i_phy_0_pipe_PclkChangeOk        (i_phy_0_pipe_PclkChangeOk),
        .i_phy_0_pipe_P2M_MessageBus      (i_phy_0_pipe_P2M_MessageBus),
        .i_phy_0_pipe_RxBitSlip_Ack       (i_phy_0_pipe_RxBitSlip_Ack),
        .o_phy_1_pipe_TxDataValid          (o_phy_1_pipe_TxDataValid),
        .o_phy_1_pipe_TxData               (o_phy_1_pipe_TxData),
        .o_phy_1_pipe_TxDetRxLpbk          (o_phy_1_pipe_TxDetRxLpbk),
        .o_phy_1_pipe_TxElecIdle           (o_phy_1_pipe_TxElecIdle),
        .o_phy_1_pipe_PowerDown            (o_phy_1_pipe_PowerDown),
        .o_phy_1_pipe_Rate                 (o_phy_1_pipe_Rate),
        .o_phy_1_pipe_PclkChangeAck        (o_phy_1_pipe_PclkChangeAck),
        .o_phy_1_pipe_PCLKRate             (o_phy_1_pipe_PCLKRate),
        .o_phy_1_pipe_Width                (o_phy_1_pipe_Width),
        .o_phy_1_pipe_PCLK                 (o_phy_1_pipe_PCLK),
        .o_phy_1_pipe_rxelecidle_disable   (o_phy_1_pipe_rxelecidle_disable),
        .o_phy_1_pipe_txcmnmode_disable    (o_phy_1_pipe_txcmnmode_disable),
        .o_phy_1_pipe_srisenable           (o_phy_1_pipe_srisenable),
        .o_phy_1_pipe_RxStandby            (o_phy_1_pipe_RxStandby),
        .o_phy_1_pipe_RxTermination        (o_phy_1_pipe_RxTermination),
        .o_phy_1_pipe_RxWidth              (o_phy_1_pipe_RxWidth),
        .o_phy_1_pipe_M2P_MessageBus       (o_phy_1_pipe_M2P_MessageBus),
        .o_phy_1_pipe_rxbitslip_req        (o_phy_1_pipe_rxbitslip_req),
        .o_phy_1_pipe_rxbitslip_va         (o_phy_1_pipe_rxbitslip_va),
        .i_phy_1_pipe_RxClk               (i_phy_1_pipe_RxClk),
        .i_phy_1_pipe_RxValid             (i_phy_1_pipe_RxValid),
        .i_phy_1_pipe_RxData              (i_phy_1_pipe_RxData),
        .i_phy_1_pipe_RxElecIdle          (i_phy_1_pipe_RxElecIdle),
        .i_phy_1_pipe_RxStatus            (i_phy_1_pipe_RxStatus),
        .i_phy_1_pipe_RxStandbyStatus     (i_phy_1_pipe_RxStandbyStatus),
        .i_phy_1_pipe_PhyStatus           (i_phy_1_pipe_PhyStatus),
        .i_phy_1_pipe_PclkChangeOk        (i_phy_1_pipe_PclkChangeOk),
        .i_phy_1_pipe_P2M_MessageBus      (i_phy_1_pipe_P2M_MessageBus),
        .i_phy_1_pipe_RxBitSlip_Ack       (i_phy_1_pipe_RxBitSlip_Ack),
        .o_phy_2_pipe_TxDataValid          (o_phy_2_pipe_TxDataValid),
        .o_phy_2_pipe_TxData               (o_phy_2_pipe_TxData),
        .o_phy_2_pipe_TxDetRxLpbk          (o_phy_2_pipe_TxDetRxLpbk),
        .o_phy_2_pipe_TxElecIdle           (o_phy_2_pipe_TxElecIdle),
        .o_phy_2_pipe_PowerDown            (o_phy_2_pipe_PowerDown),
        .o_phy_2_pipe_Rate                 (o_phy_2_pipe_Rate),
        .o_phy_2_pipe_PclkChangeAck        (o_phy_2_pipe_PclkChangeAck),
        .o_phy_2_pipe_PCLKRate             (o_phy_2_pipe_PCLKRate),
        .o_phy_2_pipe_Width                (o_phy_2_pipe_Width),
        .o_phy_2_pipe_PCLK                 (o_phy_2_pipe_PCLK),
        .o_phy_2_pipe_rxelecidle_disable   (o_phy_2_pipe_rxelecidle_disable),
        .o_phy_2_pipe_txcmnmode_disable    (o_phy_2_pipe_txcmnmode_disable),
        .o_phy_2_pipe_srisenable           (o_phy_2_pipe_srisenable),
        .o_phy_2_pipe_RxStandby            (o_phy_2_pipe_RxStandby),
        .o_phy_2_pipe_RxTermination        (o_phy_2_pipe_RxTermination),
        .o_phy_2_pipe_RxWidth              (o_phy_2_pipe_RxWidth),
        .o_phy_2_pipe_M2P_MessageBus       (o_phy_2_pipe_M2P_MessageBus),
        .o_phy_2_pipe_rxbitslip_req        (o_phy_2_pipe_rxbitslip_req),
        .o_phy_2_pipe_rxbitslip_va         (o_phy_2_pipe_rxbitslip_va),
        .i_phy_2_pipe_RxClk               (i_phy_2_pipe_RxClk),
        .i_phy_2_pipe_RxValid             (i_phy_2_pipe_RxValid),
        .i_phy_2_pipe_RxData              (i_phy_2_pipe_RxData),
        .i_phy_2_pipe_RxElecIdle          (i_phy_2_pipe_RxElecIdle),
        .i_phy_2_pipe_RxStatus            (i_phy_2_pipe_RxStatus),
        .i_phy_2_pipe_RxStandbyStatus     (i_phy_2_pipe_RxStandbyStatus),
        .i_phy_2_pipe_PhyStatus           (i_phy_2_pipe_PhyStatus),
        .i_phy_2_pipe_PclkChangeOk        (i_phy_2_pipe_PclkChangeOk),
        .i_phy_2_pipe_P2M_MessageBus      (i_phy_2_pipe_P2M_MessageBus),
        .i_phy_2_pipe_RxBitSlip_Ack       (i_phy_2_pipe_RxBitSlip_Ack),
        .o_phy_3_pipe_TxDataValid          (o_phy_3_pipe_TxDataValid),
        .o_phy_3_pipe_TxData               (o_phy_3_pipe_TxData),
        .o_phy_3_pipe_TxDetRxLpbk          (o_phy_3_pipe_TxDetRxLpbk),
        .o_phy_3_pipe_TxElecIdle           (o_phy_3_pipe_TxElecIdle),
        .o_phy_3_pipe_PowerDown            (o_phy_3_pipe_PowerDown),
        .o_phy_3_pipe_Rate                 (o_phy_3_pipe_Rate),
        .o_phy_3_pipe_PclkChangeAck        (o_phy_3_pipe_PclkChangeAck),
        .o_phy_3_pipe_PCLKRate             (o_phy_3_pipe_PCLKRate),
        .o_phy_3_pipe_Width                (o_phy_3_pipe_Width),
        .o_phy_3_pipe_PCLK                 (o_phy_3_pipe_PCLK),
        .o_phy_3_pipe_rxelecidle_disable   (o_phy_3_pipe_rxelecidle_disable),
        .o_phy_3_pipe_txcmnmode_disable    (o_phy_3_pipe_txcmnmode_disable),
        .o_phy_3_pipe_srisenable           (o_phy_3_pipe_srisenable),
        .o_phy_3_pipe_RxStandby            (o_phy_3_pipe_RxStandby),
        .o_phy_3_pipe_RxTermination        (o_phy_3_pipe_RxTermination),
        .o_phy_3_pipe_RxWidth              (o_phy_3_pipe_RxWidth),
        .o_phy_3_pipe_M2P_MessageBus       (o_phy_3_pipe_M2P_MessageBus),
        .o_phy_3_pipe_rxbitslip_req        (o_phy_3_pipe_rxbitslip_req),
        .o_phy_3_pipe_rxbitslip_va         (o_phy_3_pipe_rxbitslip_va),
        .i_phy_3_pipe_RxClk               (i_phy_3_pipe_RxClk),
        .i_phy_3_pipe_RxValid             (i_phy_3_pipe_RxValid),
        .i_phy_3_pipe_RxData              (i_phy_3_pipe_RxData),
        .i_phy_3_pipe_RxElecIdle          (i_phy_3_pipe_RxElecIdle),
        .i_phy_3_pipe_RxStatus            (i_phy_3_pipe_RxStatus),
        .i_phy_3_pipe_RxStandbyStatus     (i_phy_3_pipe_RxStandbyStatus),
        .i_phy_3_pipe_PhyStatus           (i_phy_3_pipe_PhyStatus),
        .i_phy_3_pipe_PclkChangeOk        (i_phy_3_pipe_PclkChangeOk),
        .i_phy_3_pipe_P2M_MessageBus      (i_phy_3_pipe_P2M_MessageBus),
        .i_phy_3_pipe_RxBitSlip_Ack       (i_phy_3_pipe_RxBitSlip_Ack),
        .o_phy_4_pipe_TxDataValid          (o_phy_4_pipe_TxDataValid),
        .o_phy_4_pipe_TxData               (o_phy_4_pipe_TxData),
        .o_phy_4_pipe_TxDetRxLpbk          (o_phy_4_pipe_TxDetRxLpbk),
        .o_phy_4_pipe_TxElecIdle           (o_phy_4_pipe_TxElecIdle),
        .o_phy_4_pipe_PowerDown            (o_phy_4_pipe_PowerDown),
        .o_phy_4_pipe_Rate                 (o_phy_4_pipe_Rate),
        .o_phy_4_pipe_PclkChangeAck        (o_phy_4_pipe_PclkChangeAck),
        .o_phy_4_pipe_PCLKRate             (o_phy_4_pipe_PCLKRate),
        .o_phy_4_pipe_Width                (o_phy_4_pipe_Width),
        .o_phy_4_pipe_PCLK                 (o_phy_4_pipe_PCLK),
        .o_phy_4_pipe_rxelecidle_disable   (o_phy_4_pipe_rxelecidle_disable),
        .o_phy_4_pipe_txcmnmode_disable    (o_phy_4_pipe_txcmnmode_disable),
        .o_phy_4_pipe_srisenable           (o_phy_4_pipe_srisenable),
        .o_phy_4_pipe_RxStandby            (o_phy_4_pipe_RxStandby),
        .o_phy_4_pipe_RxTermination        (o_phy_4_pipe_RxTermination),
        .o_phy_4_pipe_RxWidth              (o_phy_4_pipe_RxWidth),
        .o_phy_4_pipe_M2P_MessageBus       (o_phy_4_pipe_M2P_MessageBus),
        .o_phy_4_pipe_rxbitslip_req        (o_phy_4_pipe_rxbitslip_req),
        .o_phy_4_pipe_rxbitslip_va         (o_phy_4_pipe_rxbitslip_va),
        .i_phy_4_pipe_RxClk               (i_phy_4_pipe_RxClk),
        .i_phy_4_pipe_RxValid             (i_phy_4_pipe_RxValid),
        .i_phy_4_pipe_RxData              (i_phy_4_pipe_RxData),
        .i_phy_4_pipe_RxElecIdle          (i_phy_4_pipe_RxElecIdle),
        .i_phy_4_pipe_RxStatus            (i_phy_4_pipe_RxStatus),
        .i_phy_4_pipe_RxStandbyStatus     (i_phy_4_pipe_RxStandbyStatus),
        .i_phy_4_pipe_PhyStatus           (i_phy_4_pipe_PhyStatus),
        .i_phy_4_pipe_PclkChangeOk        (i_phy_4_pipe_PclkChangeOk),
        .i_phy_4_pipe_P2M_MessageBus      (i_phy_4_pipe_P2M_MessageBus),
        .i_phy_4_pipe_RxBitSlip_Ack       (i_phy_4_pipe_RxBitSlip_Ack),
        .o_phy_5_pipe_TxDataValid          (o_phy_5_pipe_TxDataValid),
        .o_phy_5_pipe_TxData               (o_phy_5_pipe_TxData),
        .o_phy_5_pipe_TxDetRxLpbk          (o_phy_5_pipe_TxDetRxLpbk),
        .o_phy_5_pipe_TxElecIdle           (o_phy_5_pipe_TxElecIdle),
        .o_phy_5_pipe_PowerDown            (o_phy_5_pipe_PowerDown),
        .o_phy_5_pipe_Rate                 (o_phy_5_pipe_Rate),
        .o_phy_5_pipe_PclkChangeAck        (o_phy_5_pipe_PclkChangeAck),
        .o_phy_5_pipe_PCLKRate             (o_phy_5_pipe_PCLKRate),
        .o_phy_5_pipe_Width                (o_phy_5_pipe_Width),
        .o_phy_5_pipe_PCLK                 (o_phy_5_pipe_PCLK),
        .o_phy_5_pipe_rxelecidle_disable   (o_phy_5_pipe_rxelecidle_disable),
        .o_phy_5_pipe_txcmnmode_disable    (o_phy_5_pipe_txcmnmode_disable),
        .o_phy_5_pipe_srisenable           (o_phy_5_pipe_srisenable),
        .o_phy_5_pipe_RxStandby            (o_phy_5_pipe_RxStandby),
        .o_phy_5_pipe_RxTermination        (o_phy_5_pipe_RxTermination),
        .o_phy_5_pipe_RxWidth              (o_phy_5_pipe_RxWidth),
        .o_phy_5_pipe_M2P_MessageBus       (o_phy_5_pipe_M2P_MessageBus),
        .o_phy_5_pipe_rxbitslip_req        (o_phy_5_pipe_rxbitslip_req),
        .o_phy_5_pipe_rxbitslip_va         (o_phy_5_pipe_rxbitslip_va),
        .i_phy_5_pipe_RxClk               (i_phy_5_pipe_RxClk),
        .i_phy_5_pipe_RxValid             (i_phy_5_pipe_RxValid),
        .i_phy_5_pipe_RxData              (i_phy_5_pipe_RxData),
        .i_phy_5_pipe_RxElecIdle          (i_phy_5_pipe_RxElecIdle),
        .i_phy_5_pipe_RxStatus            (i_phy_5_pipe_RxStatus),
        .i_phy_5_pipe_RxStandbyStatus     (i_phy_5_pipe_RxStandbyStatus),
        .i_phy_5_pipe_PhyStatus           (i_phy_5_pipe_PhyStatus),
        .i_phy_5_pipe_PclkChangeOk        (i_phy_5_pipe_PclkChangeOk),
        .i_phy_5_pipe_P2M_MessageBus      (i_phy_5_pipe_P2M_MessageBus),
        .i_phy_5_pipe_RxBitSlip_Ack       (i_phy_5_pipe_RxBitSlip_Ack),
        .o_phy_6_pipe_TxDataValid          (o_phy_6_pipe_TxDataValid),
        .o_phy_6_pipe_TxData               (o_phy_6_pipe_TxData),
        .o_phy_6_pipe_TxDetRxLpbk          (o_phy_6_pipe_TxDetRxLpbk),
        .o_phy_6_pipe_TxElecIdle           (o_phy_6_pipe_TxElecIdle),
        .o_phy_6_pipe_PowerDown            (o_phy_6_pipe_PowerDown),
        .o_phy_6_pipe_Rate                 (o_phy_6_pipe_Rate),
        .o_phy_6_pipe_PclkChangeAck        (o_phy_6_pipe_PclkChangeAck),
        .o_phy_6_pipe_PCLKRate             (o_phy_6_pipe_PCLKRate),
        .o_phy_6_pipe_Width                (o_phy_6_pipe_Width),
        .o_phy_6_pipe_PCLK                 (o_phy_6_pipe_PCLK),
        .o_phy_6_pipe_rxelecidle_disable   (o_phy_6_pipe_rxelecidle_disable),
        .o_phy_6_pipe_txcmnmode_disable    (o_phy_6_pipe_txcmnmode_disable),
        .o_phy_6_pipe_srisenable           (o_phy_6_pipe_srisenable),
        .o_phy_6_pipe_RxStandby            (o_phy_6_pipe_RxStandby),
        .o_phy_6_pipe_RxTermination        (o_phy_6_pipe_RxTermination),
        .o_phy_6_pipe_RxWidth              (o_phy_6_pipe_RxWidth),
        .o_phy_6_pipe_M2P_MessageBus       (o_phy_6_pipe_M2P_MessageBus),
        .o_phy_6_pipe_rxbitslip_req        (o_phy_6_pipe_rxbitslip_req),
        .o_phy_6_pipe_rxbitslip_va         (o_phy_6_pipe_rxbitslip_va),
        .i_phy_6_pipe_RxClk               (i_phy_6_pipe_RxClk),
        .i_phy_6_pipe_RxValid             (i_phy_6_pipe_RxValid),
        .i_phy_6_pipe_RxData              (i_phy_6_pipe_RxData),
        .i_phy_6_pipe_RxElecIdle          (i_phy_6_pipe_RxElecIdle),
        .i_phy_6_pipe_RxStatus            (i_phy_6_pipe_RxStatus),
        .i_phy_6_pipe_RxStandbyStatus     (i_phy_6_pipe_RxStandbyStatus),
        .i_phy_6_pipe_PhyStatus           (i_phy_6_pipe_PhyStatus),
        .i_phy_6_pipe_PclkChangeOk        (i_phy_6_pipe_PclkChangeOk),
        .i_phy_6_pipe_P2M_MessageBus      (i_phy_6_pipe_P2M_MessageBus),
        .i_phy_6_pipe_RxBitSlip_Ack       (i_phy_6_pipe_RxBitSlip_Ack),
        .o_phy_7_pipe_TxDataValid          (o_phy_7_pipe_TxDataValid),
        .o_phy_7_pipe_TxData               (o_phy_7_pipe_TxData),
        .o_phy_7_pipe_TxDetRxLpbk          (o_phy_7_pipe_TxDetRxLpbk),
        .o_phy_7_pipe_TxElecIdle           (o_phy_7_pipe_TxElecIdle),
        .o_phy_7_pipe_PowerDown            (o_phy_7_pipe_PowerDown),
        .o_phy_7_pipe_Rate                 (o_phy_7_pipe_Rate),
        .o_phy_7_pipe_PclkChangeAck        (o_phy_7_pipe_PclkChangeAck),
        .o_phy_7_pipe_PCLKRate             (o_phy_7_pipe_PCLKRate),
        .o_phy_7_pipe_Width                (o_phy_7_pipe_Width),
        .o_phy_7_pipe_PCLK                 (o_phy_7_pipe_PCLK),
        .o_phy_7_pipe_rxelecidle_disable   (o_phy_7_pipe_rxelecidle_disable),
        .o_phy_7_pipe_txcmnmode_disable    (o_phy_7_pipe_txcmnmode_disable),
        .o_phy_7_pipe_srisenable           (o_phy_7_pipe_srisenable),
        .o_phy_7_pipe_RxStandby            (o_phy_7_pipe_RxStandby),
        .o_phy_7_pipe_RxTermination        (o_phy_7_pipe_RxTermination),
        .o_phy_7_pipe_RxWidth              (o_phy_7_pipe_RxWidth),
        .o_phy_7_pipe_M2P_MessageBus       (o_phy_7_pipe_M2P_MessageBus),
        .o_phy_7_pipe_rxbitslip_req        (o_phy_7_pipe_rxbitslip_req),
        .o_phy_7_pipe_rxbitslip_va         (o_phy_7_pipe_rxbitslip_va),
        .i_phy_7_pipe_RxClk               (i_phy_7_pipe_RxClk),
        .i_phy_7_pipe_RxValid             (i_phy_7_pipe_RxValid),
        .i_phy_7_pipe_RxData              (i_phy_7_pipe_RxData),
        .i_phy_7_pipe_RxElecIdle          (i_phy_7_pipe_RxElecIdle),
        .i_phy_7_pipe_RxStatus            (i_phy_7_pipe_RxStatus),
        .i_phy_7_pipe_RxStandbyStatus     (i_phy_7_pipe_RxStandbyStatus),
        .i_phy_7_pipe_PhyStatus           (i_phy_7_pipe_PhyStatus),
        .i_phy_7_pipe_PclkChangeOk        (i_phy_7_pipe_PclkChangeOk),
        .i_phy_7_pipe_P2M_MessageBus      (i_phy_7_pipe_P2M_MessageBus),
        .i_phy_7_pipe_RxBitSlip_Ack       (i_phy_7_pipe_RxBitSlip_Ack),
        .o_phy_8_pipe_TxDataValid          (o_phy_8_pipe_TxDataValid),
        .o_phy_8_pipe_TxData               (o_phy_8_pipe_TxData),
        .o_phy_8_pipe_TxDetRxLpbk          (o_phy_8_pipe_TxDetRxLpbk),
        .o_phy_8_pipe_TxElecIdle           (o_phy_8_pipe_TxElecIdle),
        .o_phy_8_pipe_PowerDown            (o_phy_8_pipe_PowerDown),
        .o_phy_8_pipe_Rate                 (o_phy_8_pipe_Rate),
        .o_phy_8_pipe_PclkChangeAck        (o_phy_8_pipe_PclkChangeAck),
        .o_phy_8_pipe_PCLKRate             (o_phy_8_pipe_PCLKRate),
        .o_phy_8_pipe_Width                (o_phy_8_pipe_Width),
        .o_phy_8_pipe_PCLK                 (o_phy_8_pipe_PCLK),
        .o_phy_8_pipe_rxelecidle_disable   (o_phy_8_pipe_rxelecidle_disable),
        .o_phy_8_pipe_txcmnmode_disable    (o_phy_8_pipe_txcmnmode_disable),
        .o_phy_8_pipe_srisenable           (o_phy_8_pipe_srisenable),
        .o_phy_8_pipe_RxStandby            (o_phy_8_pipe_RxStandby),
        .o_phy_8_pipe_RxTermination        (o_phy_8_pipe_RxTermination),
        .o_phy_8_pipe_RxWidth              (o_phy_8_pipe_RxWidth),
        .o_phy_8_pipe_M2P_MessageBus       (o_phy_8_pipe_M2P_MessageBus),
        .o_phy_8_pipe_rxbitslip_req        (o_phy_8_pipe_rxbitslip_req),
        .o_phy_8_pipe_rxbitslip_va         (o_phy_8_pipe_rxbitslip_va),
        .i_phy_8_pipe_RxClk               (i_phy_8_pipe_RxClk),
        .i_phy_8_pipe_RxValid             (i_phy_8_pipe_RxValid),
        .i_phy_8_pipe_RxData              (i_phy_8_pipe_RxData),
        .i_phy_8_pipe_RxElecIdle          (i_phy_8_pipe_RxElecIdle),
        .i_phy_8_pipe_RxStatus            (i_phy_8_pipe_RxStatus),
        .i_phy_8_pipe_RxStandbyStatus     (i_phy_8_pipe_RxStandbyStatus),
        .i_phy_8_pipe_PhyStatus           (i_phy_8_pipe_PhyStatus),
        .i_phy_8_pipe_PclkChangeOk        (i_phy_8_pipe_PclkChangeOk),
        .i_phy_8_pipe_P2M_MessageBus      (i_phy_8_pipe_P2M_MessageBus),
        .i_phy_8_pipe_RxBitSlip_Ack       (i_phy_8_pipe_RxBitSlip_Ack),
        .o_phy_9_pipe_TxDataValid          (o_phy_9_pipe_TxDataValid),
        .o_phy_9_pipe_TxData               (o_phy_9_pipe_TxData),
        .o_phy_9_pipe_TxDetRxLpbk          (o_phy_9_pipe_TxDetRxLpbk),
        .o_phy_9_pipe_TxElecIdle           (o_phy_9_pipe_TxElecIdle),
        .o_phy_9_pipe_PowerDown            (o_phy_9_pipe_PowerDown),
        .o_phy_9_pipe_Rate                 (o_phy_9_pipe_Rate),
        .o_phy_9_pipe_PclkChangeAck        (o_phy_9_pipe_PclkChangeAck),
        .o_phy_9_pipe_PCLKRate             (o_phy_9_pipe_PCLKRate),
        .o_phy_9_pipe_Width                (o_phy_9_pipe_Width),
        .o_phy_9_pipe_PCLK                 (o_phy_9_pipe_PCLK),
        .o_phy_9_pipe_rxelecidle_disable   (o_phy_9_pipe_rxelecidle_disable),
        .o_phy_9_pipe_txcmnmode_disable    (o_phy_9_pipe_txcmnmode_disable),
        .o_phy_9_pipe_srisenable           (o_phy_9_pipe_srisenable),
        .o_phy_9_pipe_RxStandby            (o_phy_9_pipe_RxStandby),
        .o_phy_9_pipe_RxTermination        (o_phy_9_pipe_RxTermination),
        .o_phy_9_pipe_RxWidth              (o_phy_9_pipe_RxWidth),
        .o_phy_9_pipe_M2P_MessageBus       (o_phy_9_pipe_M2P_MessageBus),
        .o_phy_9_pipe_rxbitslip_req        (o_phy_9_pipe_rxbitslip_req),
        .o_phy_9_pipe_rxbitslip_va         (o_phy_9_pipe_rxbitslip_va),
        .i_phy_9_pipe_RxClk               (i_phy_9_pipe_RxClk),
        .i_phy_9_pipe_RxValid             (i_phy_9_pipe_RxValid),
        .i_phy_9_pipe_RxData              (i_phy_9_pipe_RxData),
        .i_phy_9_pipe_RxElecIdle          (i_phy_9_pipe_RxElecIdle),
        .i_phy_9_pipe_RxStatus            (i_phy_9_pipe_RxStatus),
        .i_phy_9_pipe_RxStandbyStatus     (i_phy_9_pipe_RxStandbyStatus),
        .i_phy_9_pipe_PhyStatus           (i_phy_9_pipe_PhyStatus),
        .i_phy_9_pipe_PclkChangeOk        (i_phy_9_pipe_PclkChangeOk),
        .i_phy_9_pipe_P2M_MessageBus      (i_phy_9_pipe_P2M_MessageBus),
        .i_phy_9_pipe_RxBitSlip_Ack       (i_phy_9_pipe_RxBitSlip_Ack),
        .o_phy_10_pipe_TxDataValid          (o_phy_10_pipe_TxDataValid),
        .o_phy_10_pipe_TxData               (o_phy_10_pipe_TxData),
        .o_phy_10_pipe_TxDetRxLpbk          (o_phy_10_pipe_TxDetRxLpbk),
        .o_phy_10_pipe_TxElecIdle           (o_phy_10_pipe_TxElecIdle),
        .o_phy_10_pipe_PowerDown            (o_phy_10_pipe_PowerDown),
        .o_phy_10_pipe_Rate                 (o_phy_10_pipe_Rate),
        .o_phy_10_pipe_PclkChangeAck        (o_phy_10_pipe_PclkChangeAck),
        .o_phy_10_pipe_PCLKRate             (o_phy_10_pipe_PCLKRate),
        .o_phy_10_pipe_Width                (o_phy_10_pipe_Width),
        .o_phy_10_pipe_PCLK                 (o_phy_10_pipe_PCLK),
        .o_phy_10_pipe_rxelecidle_disable   (o_phy_10_pipe_rxelecidle_disable),
        .o_phy_10_pipe_txcmnmode_disable    (o_phy_10_pipe_txcmnmode_disable),
        .o_phy_10_pipe_srisenable           (o_phy_10_pipe_srisenable),
        .o_phy_10_pipe_RxStandby            (o_phy_10_pipe_RxStandby),
        .o_phy_10_pipe_RxTermination        (o_phy_10_pipe_RxTermination),
        .o_phy_10_pipe_RxWidth              (o_phy_10_pipe_RxWidth),
        .o_phy_10_pipe_M2P_MessageBus       (o_phy_10_pipe_M2P_MessageBus),
        .o_phy_10_pipe_rxbitslip_req        (o_phy_10_pipe_rxbitslip_req),
        .o_phy_10_pipe_rxbitslip_va         (o_phy_10_pipe_rxbitslip_va),
        .i_phy_10_pipe_RxClk               (i_phy_10_pipe_RxClk),
        .i_phy_10_pipe_RxValid             (i_phy_10_pipe_RxValid),
        .i_phy_10_pipe_RxData              (i_phy_10_pipe_RxData),
        .i_phy_10_pipe_RxElecIdle          (i_phy_10_pipe_RxElecIdle),
        .i_phy_10_pipe_RxStatus            (i_phy_10_pipe_RxStatus),
        .i_phy_10_pipe_RxStandbyStatus     (i_phy_10_pipe_RxStandbyStatus),
        .i_phy_10_pipe_PhyStatus           (i_phy_10_pipe_PhyStatus),
        .i_phy_10_pipe_PclkChangeOk        (i_phy_10_pipe_PclkChangeOk),
        .i_phy_10_pipe_P2M_MessageBus      (i_phy_10_pipe_P2M_MessageBus),
        .i_phy_10_pipe_RxBitSlip_Ack       (i_phy_10_pipe_RxBitSlip_Ack),
        .o_phy_11_pipe_TxDataValid          (o_phy_11_pipe_TxDataValid),
        .o_phy_11_pipe_TxData               (o_phy_11_pipe_TxData),
        .o_phy_11_pipe_TxDetRxLpbk          (o_phy_11_pipe_TxDetRxLpbk),
        .o_phy_11_pipe_TxElecIdle           (o_phy_11_pipe_TxElecIdle),
        .o_phy_11_pipe_PowerDown            (o_phy_11_pipe_PowerDown),
        .o_phy_11_pipe_Rate                 (o_phy_11_pipe_Rate),
        .o_phy_11_pipe_PclkChangeAck        (o_phy_11_pipe_PclkChangeAck),
        .o_phy_11_pipe_PCLKRate             (o_phy_11_pipe_PCLKRate),
        .o_phy_11_pipe_Width                (o_phy_11_pipe_Width),
        .o_phy_11_pipe_PCLK                 (o_phy_11_pipe_PCLK),
        .o_phy_11_pipe_rxelecidle_disable   (o_phy_11_pipe_rxelecidle_disable),
        .o_phy_11_pipe_txcmnmode_disable    (o_phy_11_pipe_txcmnmode_disable),
        .o_phy_11_pipe_srisenable           (o_phy_11_pipe_srisenable),
        .o_phy_11_pipe_RxStandby            (o_phy_11_pipe_RxStandby),
        .o_phy_11_pipe_RxTermination        (o_phy_11_pipe_RxTermination),
        .o_phy_11_pipe_RxWidth              (o_phy_11_pipe_RxWidth),
        .o_phy_11_pipe_M2P_MessageBus       (o_phy_11_pipe_M2P_MessageBus),
        .o_phy_11_pipe_rxbitslip_req        (o_phy_11_pipe_rxbitslip_req),
        .o_phy_11_pipe_rxbitslip_va         (o_phy_11_pipe_rxbitslip_va),
        .i_phy_11_pipe_RxClk               (i_phy_11_pipe_RxClk),
        .i_phy_11_pipe_RxValid             (i_phy_11_pipe_RxValid),
        .i_phy_11_pipe_RxData              (i_phy_11_pipe_RxData),
        .i_phy_11_pipe_RxElecIdle          (i_phy_11_pipe_RxElecIdle),
        .i_phy_11_pipe_RxStatus            (i_phy_11_pipe_RxStatus),
        .i_phy_11_pipe_RxStandbyStatus     (i_phy_11_pipe_RxStandbyStatus),
        .i_phy_11_pipe_PhyStatus           (i_phy_11_pipe_PhyStatus),
        .i_phy_11_pipe_PclkChangeOk        (i_phy_11_pipe_PclkChangeOk),
        .i_phy_11_pipe_P2M_MessageBus      (i_phy_11_pipe_P2M_MessageBus),
        .i_phy_11_pipe_RxBitSlip_Ack       (i_phy_11_pipe_RxBitSlip_Ack),
        .o_phy_12_pipe_TxDataValid          (o_phy_12_pipe_TxDataValid),
        .o_phy_12_pipe_TxData               (o_phy_12_pipe_TxData),
        .o_phy_12_pipe_TxDetRxLpbk          (o_phy_12_pipe_TxDetRxLpbk),
        .o_phy_12_pipe_TxElecIdle           (o_phy_12_pipe_TxElecIdle),
        .o_phy_12_pipe_PowerDown            (o_phy_12_pipe_PowerDown),
        .o_phy_12_pipe_Rate                 (o_phy_12_pipe_Rate),
        .o_phy_12_pipe_PclkChangeAck        (o_phy_12_pipe_PclkChangeAck),
        .o_phy_12_pipe_PCLKRate             (o_phy_12_pipe_PCLKRate),
        .o_phy_12_pipe_Width                (o_phy_12_pipe_Width),
        .o_phy_12_pipe_PCLK                 (o_phy_12_pipe_PCLK),
        .o_phy_12_pipe_rxelecidle_disable   (o_phy_12_pipe_rxelecidle_disable),
        .o_phy_12_pipe_txcmnmode_disable    (o_phy_12_pipe_txcmnmode_disable),
        .o_phy_12_pipe_srisenable           (o_phy_12_pipe_srisenable),
        .o_phy_12_pipe_RxStandby            (o_phy_12_pipe_RxStandby),
        .o_phy_12_pipe_RxTermination        (o_phy_12_pipe_RxTermination),
        .o_phy_12_pipe_RxWidth              (o_phy_12_pipe_RxWidth),
        .o_phy_12_pipe_M2P_MessageBus       (o_phy_12_pipe_M2P_MessageBus),
        .o_phy_12_pipe_rxbitslip_req        (o_phy_12_pipe_rxbitslip_req),
        .o_phy_12_pipe_rxbitslip_va         (o_phy_12_pipe_rxbitslip_va),
        .i_phy_12_pipe_RxClk               (i_phy_12_pipe_RxClk),
        .i_phy_12_pipe_RxValid             (i_phy_12_pipe_RxValid),
        .i_phy_12_pipe_RxData              (i_phy_12_pipe_RxData),
        .i_phy_12_pipe_RxElecIdle          (i_phy_12_pipe_RxElecIdle),
        .i_phy_12_pipe_RxStatus            (i_phy_12_pipe_RxStatus),
        .i_phy_12_pipe_RxStandbyStatus     (i_phy_12_pipe_RxStandbyStatus),
        .i_phy_12_pipe_PhyStatus           (i_phy_12_pipe_PhyStatus),
        .i_phy_12_pipe_PclkChangeOk        (i_phy_12_pipe_PclkChangeOk),
        .i_phy_12_pipe_P2M_MessageBus      (i_phy_12_pipe_P2M_MessageBus),
        .i_phy_12_pipe_RxBitSlip_Ack       (i_phy_12_pipe_RxBitSlip_Ack),
        .o_phy_13_pipe_TxDataValid          (o_phy_13_pipe_TxDataValid),
        .o_phy_13_pipe_TxData               (o_phy_13_pipe_TxData),
        .o_phy_13_pipe_TxDetRxLpbk          (o_phy_13_pipe_TxDetRxLpbk),
        .o_phy_13_pipe_TxElecIdle           (o_phy_13_pipe_TxElecIdle),
        .o_phy_13_pipe_PowerDown            (o_phy_13_pipe_PowerDown),
        .o_phy_13_pipe_Rate                 (o_phy_13_pipe_Rate),
        .o_phy_13_pipe_PclkChangeAck        (o_phy_13_pipe_PclkChangeAck),
        .o_phy_13_pipe_PCLKRate             (o_phy_13_pipe_PCLKRate),
        .o_phy_13_pipe_Width                (o_phy_13_pipe_Width),
        .o_phy_13_pipe_PCLK                 (o_phy_13_pipe_PCLK),
        .o_phy_13_pipe_rxelecidle_disable   (o_phy_13_pipe_rxelecidle_disable),
        .o_phy_13_pipe_txcmnmode_disable    (o_phy_13_pipe_txcmnmode_disable),
        .o_phy_13_pipe_srisenable           (o_phy_13_pipe_srisenable),
        .o_phy_13_pipe_RxStandby            (o_phy_13_pipe_RxStandby),
        .o_phy_13_pipe_RxTermination        (o_phy_13_pipe_RxTermination),
        .o_phy_13_pipe_RxWidth              (o_phy_13_pipe_RxWidth),
        .o_phy_13_pipe_M2P_MessageBus       (o_phy_13_pipe_M2P_MessageBus),
        .o_phy_13_pipe_rxbitslip_req        (o_phy_13_pipe_rxbitslip_req),
        .o_phy_13_pipe_rxbitslip_va         (o_phy_13_pipe_rxbitslip_va),
        .i_phy_13_pipe_RxClk               (i_phy_13_pipe_RxClk),
        .i_phy_13_pipe_RxValid             (i_phy_13_pipe_RxValid),
        .i_phy_13_pipe_RxData              (i_phy_13_pipe_RxData),
        .i_phy_13_pipe_RxElecIdle          (i_phy_13_pipe_RxElecIdle),
        .i_phy_13_pipe_RxStatus            (i_phy_13_pipe_RxStatus),
        .i_phy_13_pipe_RxStandbyStatus     (i_phy_13_pipe_RxStandbyStatus),
        .i_phy_13_pipe_PhyStatus           (i_phy_13_pipe_PhyStatus),
        .i_phy_13_pipe_PclkChangeOk        (i_phy_13_pipe_PclkChangeOk),
        .i_phy_13_pipe_P2M_MessageBus      (i_phy_13_pipe_P2M_MessageBus),
        .i_phy_13_pipe_RxBitSlip_Ack       (i_phy_13_pipe_RxBitSlip_Ack),
        .o_phy_14_pipe_TxDataValid          (o_phy_14_pipe_TxDataValid),
        .o_phy_14_pipe_TxData               (o_phy_14_pipe_TxData),
        .o_phy_14_pipe_TxDetRxLpbk          (o_phy_14_pipe_TxDetRxLpbk),
        .o_phy_14_pipe_TxElecIdle           (o_phy_14_pipe_TxElecIdle),
        .o_phy_14_pipe_PowerDown            (o_phy_14_pipe_PowerDown),
        .o_phy_14_pipe_Rate                 (o_phy_14_pipe_Rate),
        .o_phy_14_pipe_PclkChangeAck        (o_phy_14_pipe_PclkChangeAck),
        .o_phy_14_pipe_PCLKRate             (o_phy_14_pipe_PCLKRate),
        .o_phy_14_pipe_Width                (o_phy_14_pipe_Width),
        .o_phy_14_pipe_PCLK                 (o_phy_14_pipe_PCLK),
        .o_phy_14_pipe_rxelecidle_disable   (o_phy_14_pipe_rxelecidle_disable),
        .o_phy_14_pipe_txcmnmode_disable    (o_phy_14_pipe_txcmnmode_disable),
        .o_phy_14_pipe_srisenable           (o_phy_14_pipe_srisenable),
        .o_phy_14_pipe_RxStandby            (o_phy_14_pipe_RxStandby),
        .o_phy_14_pipe_RxTermination        (o_phy_14_pipe_RxTermination),
        .o_phy_14_pipe_RxWidth              (o_phy_14_pipe_RxWidth),
        .o_phy_14_pipe_M2P_MessageBus       (o_phy_14_pipe_M2P_MessageBus),
        .o_phy_14_pipe_rxbitslip_req        (o_phy_14_pipe_rxbitslip_req),
        .o_phy_14_pipe_rxbitslip_va         (o_phy_14_pipe_rxbitslip_va),
        .i_phy_14_pipe_RxClk               (i_phy_14_pipe_RxClk),
        .i_phy_14_pipe_RxValid             (i_phy_14_pipe_RxValid),
        .i_phy_14_pipe_RxData              (i_phy_14_pipe_RxData),
        .i_phy_14_pipe_RxElecIdle          (i_phy_14_pipe_RxElecIdle),
        .i_phy_14_pipe_RxStatus            (i_phy_14_pipe_RxStatus),
        .i_phy_14_pipe_RxStandbyStatus     (i_phy_14_pipe_RxStandbyStatus),
        .i_phy_14_pipe_PhyStatus           (i_phy_14_pipe_PhyStatus),
        .i_phy_14_pipe_PclkChangeOk        (i_phy_14_pipe_PclkChangeOk),
        .i_phy_14_pipe_P2M_MessageBus      (i_phy_14_pipe_P2M_MessageBus),
        .i_phy_14_pipe_RxBitSlip_Ack       (i_phy_14_pipe_RxBitSlip_Ack),
        .o_phy_15_pipe_TxDataValid          (o_phy_15_pipe_TxDataValid),
        .o_phy_15_pipe_TxData               (o_phy_15_pipe_TxData),
        .o_phy_15_pipe_TxDetRxLpbk          (o_phy_15_pipe_TxDetRxLpbk),
        .o_phy_15_pipe_TxElecIdle           (o_phy_15_pipe_TxElecIdle),
        .o_phy_15_pipe_PowerDown            (o_phy_15_pipe_PowerDown),
        .o_phy_15_pipe_Rate                 (o_phy_15_pipe_Rate),
        .o_phy_15_pipe_PclkChangeAck        (o_phy_15_pipe_PclkChangeAck),
        .o_phy_15_pipe_PCLKRate             (o_phy_15_pipe_PCLKRate),
        .o_phy_15_pipe_Width                (o_phy_15_pipe_Width),
        .o_phy_15_pipe_PCLK                 (o_phy_15_pipe_PCLK),
        .o_phy_15_pipe_rxelecidle_disable   (o_phy_15_pipe_rxelecidle_disable),
        .o_phy_15_pipe_txcmnmode_disable    (o_phy_15_pipe_txcmnmode_disable),
        .o_phy_15_pipe_srisenable           (o_phy_15_pipe_srisenable),
        .o_phy_15_pipe_RxStandby            (o_phy_15_pipe_RxStandby),
        .o_phy_15_pipe_RxTermination        (o_phy_15_pipe_RxTermination),
        .o_phy_15_pipe_RxWidth              (o_phy_15_pipe_RxWidth),
        .o_phy_15_pipe_M2P_MessageBus       (o_phy_15_pipe_M2P_MessageBus),
        .o_phy_15_pipe_rxbitslip_req        (o_phy_15_pipe_rxbitslip_req),
        .o_phy_15_pipe_rxbitslip_va         (o_phy_15_pipe_rxbitslip_va),
        .i_phy_15_pipe_RxClk               (i_phy_15_pipe_RxClk),
        .i_phy_15_pipe_RxValid             (i_phy_15_pipe_RxValid),
        .i_phy_15_pipe_RxData              (i_phy_15_pipe_RxData),
        .i_phy_15_pipe_RxElecIdle          (i_phy_15_pipe_RxElecIdle),
        .i_phy_15_pipe_RxStatus            (i_phy_15_pipe_RxStatus),
        .i_phy_15_pipe_RxStandbyStatus     (i_phy_15_pipe_RxStandbyStatus),
        .i_phy_15_pipe_PhyStatus           (i_phy_15_pipe_PhyStatus),
        .i_phy_15_pipe_PclkChangeOk        (i_phy_15_pipe_PclkChangeOk),
        .i_phy_15_pipe_P2M_MessageBus      (i_phy_15_pipe_P2M_MessageBus),
        .i_phy_15_pipe_RxBitSlip_Ack       (i_phy_15_pipe_RxBitSlip_Ack),

        // ====================================================================
        // UIO TLP Streaming — tied off (not using raw TLP path)
        // ====================================================================
        .ip2uio_tx_ready                   (),
        .ip2uio_bus_number                 (),
        .ip2uio_device_number              (),

        // UIO TX streams 0-3 (user→IP): tie all valid/sop/eop to 0
        .uio2ip_tx_st0_dvalid              (1'b0),
        .uio2ip_tx_st0_sop                 (1'b0),
        .uio2ip_tx_st0_eop                 (1'b0),
        .uio2ip_tx_st0_data                (256'h0),
        .uio2ip_tx_st0_data_parity         (8'h0),
        .uio2ip_tx_st0_hdr                 (128'h0),
        .uio2ip_tx_st0_hdr_parity          (4'h0),
        .uio2ip_tx_st0_hvalid              (1'b0),
        .uio2ip_tx_st0_prefix              (32'h0),
        .uio2ip_tx_st0_prefix_parity       (1'b0),
        .uio2ip_tx_st0_pvalid              (1'b0),
        .uio2ip_tx_st0_empty               (3'h0),
        .uio2ip_tx_st0_misc_parity         (1'b0),

        .uio2ip_tx_st1_dvalid              (1'b0),
        .uio2ip_tx_st1_sop                 (1'b0),
        .uio2ip_tx_st1_eop                 (1'b0),
        .uio2ip_tx_st1_data                (256'h0),
        .uio2ip_tx_st1_data_parity         (8'h0),
        .uio2ip_tx_st1_hdr                 (128'h0),
        .uio2ip_tx_st1_hdr_parity          (4'h0),
        .uio2ip_tx_st1_hvalid              (1'b0),
        .uio2ip_tx_st1_prefix              (32'h0),
        .uio2ip_tx_st1_prefix_parity       (1'b0),
        .uio2ip_tx_st1_pvalid              (1'b0),
        .uio2ip_tx_st1_empty               (3'h0),
        .uio2ip_tx_st1_misc_parity         (1'b0),

        .uio2ip_tx_st2_dvalid              (1'b0),
        .uio2ip_tx_st2_sop                 (1'b0),
        .uio2ip_tx_st2_eop                 (1'b0),
        .uio2ip_tx_st2_data                (256'h0),
        .uio2ip_tx_st2_data_parity         (8'h0),
        .uio2ip_tx_st2_hdr                 (128'h0),
        .uio2ip_tx_st2_hdr_parity          (4'h0),
        .uio2ip_tx_st2_hvalid              (1'b0),
        .uio2ip_tx_st2_prefix              (32'h0),
        .uio2ip_tx_st2_prefix_parity       (1'b0),
        .uio2ip_tx_st2_pvalid              (1'b0),
        .uio2ip_tx_st2_empty               (3'h0),
        .uio2ip_tx_st2_misc_parity         (1'b0),

        .uio2ip_tx_st3_dvalid              (1'b0),
        .uio2ip_tx_st3_sop                 (1'b0),
        .uio2ip_tx_st3_eop                 (1'b0),
        .uio2ip_tx_st3_data                (256'h0),
        .uio2ip_tx_st3_data_parity         (8'h0),
        .uio2ip_tx_st3_hdr                 (128'h0),
        .uio2ip_tx_st3_hdr_parity          (4'h0),
        .uio2ip_tx_st3_hvalid              (1'b0),
        .uio2ip_tx_st3_prefix              (32'h0),
        .uio2ip_tx_st3_prefix_parity       (1'b0),
        .uio2ip_tx_st3_pvalid              (1'b0),
        .uio2ip_tx_st3_empty               (3'h0),
        .uio2ip_tx_st3_misc_parity         (1'b0),

        // UIO RX streams 0-3 (IP→user): leave outputs unconnected
        .ip2uio_rx_st0_dvalid              (), .ip2uio_rx_st0_sop    (), .ip2uio_rx_st0_eop         (),
        .ip2uio_rx_st0_data                (), .ip2uio_rx_st0_data_parity (), .ip2uio_rx_st0_hdr    (),
        .ip2uio_rx_st0_hdr_parity          (), .ip2uio_rx_st0_hvalid (), .ip2uio_rx_st0_prefix      (),
        .ip2uio_rx_st0_prefix_parity       (), .ip2uio_rx_st0_pvalid (), .ip2uio_rx_st0_bar         (),
        .ip2uio_rx_st0_pfnum               (), .ip2uio_rx_st0_empty  (), .ip2uio_rx_st0_misc_parity (),
        .ip2uio_rx_st0_passthrough         (),

        .ip2uio_rx_st1_dvalid              (), .ip2uio_rx_st1_sop    (), .ip2uio_rx_st1_eop         (),
        .ip2uio_rx_st1_data                (), .ip2uio_rx_st1_data_parity (), .ip2uio_rx_st1_hdr    (),
        .ip2uio_rx_st1_hdr_parity          (), .ip2uio_rx_st1_hvalid (), .ip2uio_rx_st1_prefix      (),
        .ip2uio_rx_st1_prefix_parity       (), .ip2uio_rx_st1_pvalid (), .ip2uio_rx_st1_bar         (),
        .ip2uio_rx_st1_pfnum               (), .ip2uio_rx_st1_empty  (), .ip2uio_rx_st1_misc_parity (),
        .ip2uio_rx_st1_passthrough         (),

        .ip2uio_rx_st2_dvalid              (), .ip2uio_rx_st2_sop    (), .ip2uio_rx_st2_eop         (),
        .ip2uio_rx_st2_data                (), .ip2uio_rx_st2_data_parity (), .ip2uio_rx_st2_hdr    (),
        .ip2uio_rx_st2_hdr_parity          (), .ip2uio_rx_st2_hvalid (), .ip2uio_rx_st2_prefix      (),
        .ip2uio_rx_st2_prefix_parity       (), .ip2uio_rx_st2_pvalid (), .ip2uio_rx_st2_bar         (),
        .ip2uio_rx_st2_pfnum               (), .ip2uio_rx_st2_empty  (), .ip2uio_rx_st2_misc_parity (),
        .ip2uio_rx_st2_passthrough         (),

        .ip2uio_rx_st3_dvalid              (), .ip2uio_rx_st3_sop    (), .ip2uio_rx_st3_eop         (),
        .ip2uio_rx_st3_data                (), .ip2uio_rx_st3_data_parity (), .ip2uio_rx_st3_hdr    (),
        .ip2uio_rx_st3_hdr_parity          (), .ip2uio_rx_st3_hvalid (), .ip2uio_rx_st3_prefix      (),
        .ip2uio_rx_st3_prefix_parity       (), .ip2uio_rx_st3_pvalid (), .ip2uio_rx_st3_bar         (),
        .ip2uio_rx_st3_pfnum               (), .ip2uio_rx_st3_empty  (), .ip2uio_rx_st3_misc_parity (),
        .ip2uio_rx_st3_passthrough         (),

        // UIO RX credit acks (outputs, leave unconnected)
        .ip2uio_rx_st_Hcrdt_init_ack       (),
        .ip2uio_rx_st_Dcrdt_init_ack       (),

        // ====================================================================
        // AER Error Reporting — tied off
        // ====================================================================
        .usr2ip_app_err_valid              (1'b0),
        .usr2ip_app_err_hdr                (128'h0),
        .usr2ip_app_err_info               (16'h0),
        .usr2ip_app_err_func_num           (16'h0),
        .ip2usr_app_err_ready              (),
        .ip2usr_serr_out                   (),
        .ip2usr_aermsg_correctable_valid   (), .ip2usr_aermsg_uncorrectable_valid (),
        .ip2usr_aermsg_fmt                 (), .ip2usr_aermsg_type    (), .ip2usr_aermsg_length  (),
        .ip2usr_aermsg_tc                  (), .ip2usr_aermsg_td      (), .ip2usr_aermsg_ep      (),
        .ip2usr_aermsg_ro                  (), .ip2usr_aermsg_ns      (), .ip2usr_aermsg_ido     (),
        .ip2usr_aermsg_th                  (), .ip2usr_aermsg_fep     (),
        .ip2usr_aermsg_header              (),
        .ip2usr_aermsg_dlpes               (), .ip2usr_aermsg_sdes    (), .ip2usr_aermsg_tpbes   (),
        .ip2usr_aermsg_fcpes               (), .ip2usr_aermsg_cts     (), .ip2usr_aermsg_cas     (),
        .ip2usr_aermsg_ucs                 (), .ip2usr_aermsg_ros     (), .ip2usr_aermsg_mts     (),
        .ip2usr_aermsg_ees                 (), .ip2usr_aermsg_ures    (), .ip2usr_aermsg_avs     (),
        .ip2usr_aermsg_uies                (), .ip2usr_aermsg_cies    (), .ip2usr_aermsg_res     (),
        .ip2usr_aermsg_hlos                (), .ip2usr_aermsg_bds     (), .ip2usr_aermsg_pts     (),
        .ip2usr_aermsg_anes                (), .ip2usr_aermsg_rtts    (), .ip2usr_aermsg_und     (),
        .ip2usr_aermsg_bts                 (), .ip2usr_aermsg_at      (), .ip2usr_aermsg_rrs     (),
        .ip2usr_aermsg_aebs                (), .ip2usr_aermsg_anf     (), .ip2usr_aermsg_mbts    (),

        // ====================================================================
        // Debug AVMM — tied off
        // ====================================================================
        .usr2ip_debug_address              (20'h0),
        .usr2ip_debug_write                (1'b0),
        .usr2ip_debug_read                 (1'b0),
        .usr2ip_debug_writedata            (32'h0),
        .usr2ip_debug_byteenable           (4'hF),
        .ip2usr_debug_readdata             (),
        .ip2usr_debug_readdatavalid        (),
        .ip2usr_debug_waitrequest          ()
    );

    // ========================================================================
    // HDM AXI4 signals (from CXL IP ip2hdm ports)
    // ========================================================================
    // Channel 0
    logic        hdm0_awvalid, hdm0_awready, hdm0_wvalid, hdm0_wready;
    logic [7:0]  hdm0_awid, hdm0_bid, hdm0_arid, hdm0_rid;
    logic [51:0] hdm0_awaddr, hdm0_araddr;
    logic [9:0]  hdm0_awlen, hdm0_arlen;
    logic [2:0]  hdm0_awsize, hdm0_arsize;
    logic [1:0]  hdm0_awburst, hdm0_arburst;
    logic [511:0] hdm0_wdata, hdm0_rdata;
    logic [63:0] hdm0_wstrb;
    logic        hdm0_wlast, hdm0_bvalid, hdm0_bready;
    logic [1:0]  hdm0_bresp, hdm0_rresp;
    logic        hdm0_arvalid, hdm0_arready, hdm0_rvalid, hdm0_rready, hdm0_rlast;
    // Channel 1
    logic        hdm1_awvalid, hdm1_awready, hdm1_wvalid, hdm1_wready;
    logic [7:0]  hdm1_awid, hdm1_bid, hdm1_arid, hdm1_rid;
    logic [51:0] hdm1_awaddr, hdm1_araddr;
    logic [9:0]  hdm1_awlen, hdm1_arlen;
    logic [2:0]  hdm1_awsize, hdm1_arsize;
    logic [1:0]  hdm1_awburst, hdm1_arburst;
    logic [511:0] hdm1_wdata, hdm1_rdata;
    logic [63:0] hdm1_wstrb;
    logic        hdm1_wlast, hdm1_bvalid, hdm1_bready;
    logic [1:0]  hdm1_bresp, hdm1_rresp;
    logic        hdm1_arvalid, hdm1_arready, hdm1_rvalid, hdm1_rready, hdm1_rlast;

    // ========================================================================
    // DDR4 EMIF — 2 channels, each with dedicated AXI adapter
    // Channel 0: host CXL.mem → EMIF 0 → DDR4 SODIMM 0
    // Channel 1: DMA / host  → EMIF 1 → DDR4 SODIMM 1
    // ========================================================================

    // Adapter-side Avalon-MM (ip2hdm_clk domain)
    logic        adp0_amm_ready, adp0_amm_read, adp0_amm_write;
    logic [25:0] adp0_amm_address;
    logic [511:0] adp0_amm_writedata, adp0_amm_readdata;
    logic [63:0] adp0_amm_byteenable;
    logic [6:0]  adp0_amm_burstcount;
    logic        adp0_amm_readdatavalid;

    logic        adp1_amm_ready, adp1_amm_read, adp1_amm_write;
    logic [25:0] adp1_amm_address;
    logic [511:0] adp1_amm_writedata, adp1_amm_readdata;
    logic [63:0] adp1_amm_byteenable;
    logic [6:0]  adp1_amm_burstcount;
    logic        adp1_amm_readdatavalid;

    // EMIF-side Avalon-MM (emif_usr_clk domains)
    logic        emif0_amm_ready, emif0_amm_read, emif0_amm_write;
    logic [25:0] emif0_amm_address;
    logic [511:0] emif0_amm_writedata, emif0_amm_readdata;
    logic [63:0] emif0_amm_byteenable;
    logic [6:0]  emif0_amm_burstcount;
    logic        emif0_amm_readdatavalid;
    logic        emif0_usr_clk, emif0_usr_reset_n;
    logic        emif_cal_success, emif_cal_fail;

    logic        emif1_amm_ready, emif1_amm_read, emif1_amm_write;
    logic [25:0] emif1_amm_address;
    logic [511:0] emif1_amm_writedata, emif1_amm_readdata;
    logic [63:0] emif1_amm_byteenable;
    logic [6:0]  emif1_amm_burstcount;
    logic        emif1_amm_readdatavalid;
    logic        emif1_usr_clk, emif1_usr_reset_n;
    logic        emif1_cal_success, emif1_cal_fail;

    // AXI4-to-Avalon adapter for HDM channel 0 (ip2hdm_clk domain)
    axi4_to_avmm u_hdm0_adapter (
        .clk(ip2hdm_clk), .rst_n(cxl_rst_n_sync),
        .axi_awvalid(hdm0_awvalid),
        .axi_awready(hdm0_awready),
        .axi_awid(hdm0_awid), .axi_awaddr(hdm0_awaddr),
        .axi_awlen(hdm0_awlen), .axi_awsize(hdm0_awsize), .axi_awburst(hdm0_awburst),
        .axi_wvalid(hdm0_wvalid),
        .axi_wready(hdm0_wready),
        .axi_wdata(hdm0_wdata), .axi_wstrb(hdm0_wstrb), .axi_wlast(hdm0_wlast),
        .axi_bvalid(hdm0_bvalid), .axi_bready(hdm0_bready),
        .axi_bid(hdm0_bid), .axi_bresp(hdm0_bresp),
        .axi_arvalid(hdm0_arvalid), .axi_arready(hdm0_arready),
        .axi_arid(hdm0_arid), .axi_araddr(hdm0_araddr),
        .axi_arlen(hdm0_arlen), .axi_arsize(hdm0_arsize), .axi_arburst(hdm0_arburst),
        .axi_rvalid(hdm0_rvalid), .axi_rready(hdm0_rready),
        .axi_rid(hdm0_rid), .axi_rdata(hdm0_rdata),
        .axi_rresp(hdm0_rresp), .axi_rlast(hdm0_rlast),
        .amm_ready(adp0_amm_ready), .amm_read(adp0_amm_read), .amm_write(adp0_amm_write),
        .amm_address(adp0_amm_address), .amm_writedata(adp0_amm_writedata),
        .amm_byteenable(adp0_amm_byteenable), .amm_burstcount(adp0_amm_burstcount),
        .amm_readdata(adp0_amm_readdata), .amm_readdatavalid(adp0_amm_readdatavalid)
    );

    // AXI4-to-Avalon adapter for HDM channel 1 (ip2hdm_clk domain)
    axi4_to_avmm u_hdm1_adapter (
        .clk(ip2hdm_clk), .rst_n(cxl_rst_n_sync),
        .axi_awvalid(hdm1_awvalid), .axi_awready(hdm1_awready),
        .axi_awid(hdm1_awid), .axi_awaddr(hdm1_awaddr),
        .axi_awlen(hdm1_awlen), .axi_awsize(hdm1_awsize), .axi_awburst(hdm1_awburst),
        .axi_wvalid(hdm1_wvalid), .axi_wready(hdm1_wready),
        .axi_wdata(hdm1_wdata), .axi_wstrb(hdm1_wstrb), .axi_wlast(hdm1_wlast),
        .axi_bvalid(hdm1_bvalid), .axi_bready(hdm1_bready),
        .axi_bid(hdm1_bid), .axi_bresp(hdm1_bresp),
        .axi_arvalid(hdm1_arvalid), .axi_arready(hdm1_arready),
        .axi_arid(hdm1_arid), .axi_araddr(hdm1_araddr),
        .axi_arlen(hdm1_arlen), .axi_arsize(hdm1_arsize), .axi_arburst(hdm1_arburst),
        .axi_rvalid(hdm1_rvalid), .axi_rready(hdm1_rready),
        .axi_rid(hdm1_rid), .axi_rdata(hdm1_rdata),
        .axi_rresp(hdm1_rresp), .axi_rlast(hdm1_rlast),
        .amm_ready(adp1_amm_ready), .amm_read(adp1_amm_read), .amm_write(adp1_amm_write),
        .amm_address(adp1_amm_address), .amm_writedata(adp1_amm_writedata),
        .amm_byteenable(adp1_amm_byteenable), .amm_burstcount(adp1_amm_burstcount),
        .amm_readdata(adp1_amm_readdata), .amm_readdatavalid(adp1_amm_readdatavalid)
    );

    // CDC bridge: adapter 0 (ip2hdm_clk) → EMIF 0 (emif0_usr_clk)
    avmm_cdc_bridge u_cdc0 (
        .m_clk(ip2hdm_clk), .m_rst_n(cxl_rst_n_sync),
        .m_read(adp0_amm_read), .m_write(adp0_amm_write),
        .m_address(adp0_amm_address), .m_writedata(adp0_amm_writedata),
        .m_byteenable(adp0_amm_byteenable), .m_burstcount(adp0_amm_burstcount),
        .m_ready(adp0_amm_ready), .m_readdata(adp0_amm_readdata),
        .m_readdatavalid(adp0_amm_readdatavalid),
        .s_clk(emif0_usr_clk), .s_rst_n(emif0_usr_reset_n),
        .s_read(emif0_amm_read), .s_write(emif0_amm_write),
        .s_address(emif0_amm_address), .s_writedata(emif0_amm_writedata),
        .s_byteenable(emif0_amm_byteenable), .s_burstcount(emif0_amm_burstcount),
        .s_ready(emif0_amm_ready), .s_readdata(emif0_amm_readdata),
        .s_readdatavalid(emif0_amm_readdatavalid)
    );

    // CDC bridge: adapter 1 (ip2hdm_clk) → EMIF 1 (emif1_usr_clk)
    avmm_cdc_bridge u_cdc1 (
        .m_clk(ip2hdm_clk), .m_rst_n(cxl_rst_n_sync),
        .m_read(adp1_amm_read), .m_write(adp1_amm_write),
        .m_address(adp1_amm_address), .m_writedata(adp1_amm_writedata),
        .m_byteenable(adp1_amm_byteenable), .m_burstcount(adp1_amm_burstcount),
        .m_ready(adp1_amm_ready), .m_readdata(adp1_amm_readdata),
        .m_readdatavalid(adp1_amm_readdatavalid),
        .s_clk(emif1_usr_clk), .s_rst_n(emif1_usr_reset_n),
        .s_read(emif1_amm_read), .s_write(emif1_amm_write),
        .s_address(emif1_amm_address), .s_writedata(emif1_amm_writedata),
        .s_byteenable(emif1_amm_byteenable), .s_burstcount(emif1_amm_burstcount),
        .s_ready(emif1_amm_ready), .s_readdata(emif1_amm_readdata),
        .s_readdatavalid(emif1_amm_readdatavalid)
    );

    // DDR4 EMIF Channel 0
    emif u_emif_0 (
        .local_reset_req      (1'b0),
        .local_reset_done     (),
        .pll_ref_clk          (mem_refclk[0]),
        .pll_ref_clk_out      (),
        .pll_locked           (),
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
        .calbus_clk           (calbus_clk)
    );

    // DDR4 EMIF Channel 1
    emif u_emif_1 (
        .local_reset_req      (1'b0),
        .local_reset_done     (),
        .pll_ref_clk          (mem_refclk[1]),
        .pll_ref_clk_out      (),
        .pll_locked           (),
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
        .calbus_clk           (calbus_clk)
    );

    // EMIF Calibration IP — drives both channels
    logic        calbus0_read, calbus0_write, calbus_clk;
    logic [19:0] calbus0_address;
    logic [31:0] calbus0_wdata, calbus0_rdata;
    logic [4095:0] calbus0_seq_param_tbl;
    logic        calbus1_read, calbus1_write;
    logic [19:0] calbus1_address;
    logic [31:0] calbus1_wdata, calbus1_rdata;
    logic [4095:0] calbus1_seq_param_tbl;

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
        .calbus_clk             (calbus_clk)
    );

    // Drive mc2ip signals from EMIF calibration status
    // mc2ip_0_sr_status[0] = cal_success, [1] = cal_fail
    // mc2ip_memsize = actual DDR4 capacity in bytes

    // ========================================================================
    // RocketChip TEE SoC (AXI4-only, no TileLink SerDes)
    // ========================================================================

    // ========================================================================
    // P2P DMA Engine AXI4 signals (aximm1)
    // ========================================================================
    logic        dma_awvalid, dma_awready;
    logic [11:0] dma_awid;
    logic [63:0] dma_awaddr;
    logic [9:0]  dma_awlen;
    logic [2:0]  dma_awsize;
    logic [1:0]  dma_awburst;
    logic [2:0]  dma_awprot;
    logic [3:0]  dma_awqos;
    logic [6:0]  dma_awuser;
    logic [3:0]  dma_awcache;
    logic [1:0]  dma_awlock;
    logic [3:0]  dma_awregion;
    logic [5:0]  dma_awatop;

    logic [511:0] dma_wdata;
    logic [63:0]  dma_wstrb;
    logic         dma_wlast;
    logic         dma_wuser;
    logic         dma_wvalid, dma_wready;

    logic [11:0] dma_bid;
    logic [1:0]  dma_bresp;
    logic        dma_bvalid, dma_bready;

    logic        dma_arvalid, dma_arready;
    logic [11:0] dma_arid;
    logic [63:0] dma_araddr;
    logic [9:0]  dma_arlen;
    logic [2:0]  dma_arsize;
    logic [1:0]  dma_arburst;
    logic [2:0]  dma_arprot;
    logic [3:0]  dma_arqos;
    logic [5:0]  dma_aruser;
    logic [3:0]  dma_arcache;
    logic [1:0]  dma_arlock;
    logic [3:0]  dma_arregion;

    logic [11:0]  dma_rid;
    logic [511:0] dma_rdata;
    logic [1:0]   dma_rresp;
    logic         dma_rlast;
    logic         dma_rvalid, dma_rready;

    // K1/K2 keys from rv64_cxl_top
    logic [255:0] k1_aes_key, k2_aes_key;
    logic [95:0]  k1_aes_iv_base, k2_aes_iv_base;
    logic         keys_valid;

    // DMA MMIO interface
    logic        dma_mmio_wr_en;
    logic [5:0]  dma_mmio_addr;
    logic [63:0] dma_mmio_wr_data;
    logic        dma_mmio_rd_en;
    logic [63:0] dma_mmio_rd_data;
    logic        dma_mmio_rd_valid;

    // Intermediate signals from rv64_cxl_top (52-bit addr, 512-bit data)
    logic        m_axi_awvalid, m_axi_awready;
    logic [11:0] m_axi_awid;
    logic [51:0] m_axi_awaddr;
    logic [7:0]  m_axi_awlen;
    logic [2:0]  m_axi_awsize;
    logic [1:0]  m_axi_awburst, m_axi_awlock;
    logic [3:0]  m_axi_awcache, m_axi_awqos, m_axi_awregion;
    logic [2:0]  m_axi_awprot;
    logic [31:0] m_axi_awuser;

    logic        m_axi_wvalid, m_axi_wready, m_axi_wlast;
    logic [511:0] m_axi_wdata;
    logic [63:0]  m_axi_wstrb;

    logic        m_axi_bvalid, m_axi_bready;
    logic [11:0] m_axi_bid;
    logic [1:0]  m_axi_bresp;

    logic        m_axi_arvalid, m_axi_arready;
    logic [11:0] m_axi_arid;
    logic [51:0] m_axi_araddr;
    logic [7:0]  m_axi_arlen;
    logic [2:0]  m_axi_arsize;
    logic [1:0]  m_axi_arburst, m_axi_arlock;
    logic [3:0]  m_axi_arcache, m_axi_arprot_unused, m_axi_arqos, m_axi_arregion;
    logic [2:0]  m_axi_arprot;
    logic [31:0] m_axi_aruser;

    logic        m_axi_rvalid, m_axi_rready, m_axi_rlast;
    logic [11:0] m_axi_rid;
    logic [511:0] m_axi_rdata;
    logic [1:0]  m_axi_rresp;

    logic [31:0] transaction_count;
    logic [31:0] error_count;

    // ========================================================================
    // CDC: Independent clock domains
    // sys_clk  = refclk4 (156.25 MHz) — Rocket + crypto
    // ip2hdm_clk (250 MHz) — CXL IP + P2P DMA
    // ========================================================================
    logic sys_clk;
    logic sys_rst_n_sync;
    logic cxl_rst_n_sync;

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

    rv64_cxl_top u_rocket_tee (
        // sys_clk domain (refclk4, 156.25 MHz)
        .sys_clk                (sys_clk),
        .sys_rst_n              (sys_rst_n_sync),
        .cxl_clk                (sys_clk),
        .cxl_rst_n              (sys_rst_n_sync),

        // AXI4 Master - connects to CXL IP internally
        .m_axi_awvalid          (m_axi_awvalid),
        .m_axi_awready          (m_axi_awready),
        .m_axi_awid             (m_axi_awid),
        .m_axi_awaddr           (m_axi_awaddr),
        .m_axi_awlen            (m_axi_awlen),
        .m_axi_awsize           (m_axi_awsize),
        .m_axi_awburst          (m_axi_awburst),
        .m_axi_awlock           (m_axi_awlock),
        .m_axi_awcache          (m_axi_awcache),
        .m_axi_awprot           (m_axi_awprot),
        .m_axi_awqos            (m_axi_awqos),
        .m_axi_awregion         (m_axi_awregion),
        .m_axi_awuser           (m_axi_awuser),

        .m_axi_wvalid           (m_axi_wvalid),
        .m_axi_wready           (m_axi_wready),
        .m_axi_wdata            (m_axi_wdata),
        .m_axi_wstrb            (m_axi_wstrb),
        .m_axi_wlast            (m_axi_wlast),

        .m_axi_bvalid           (m_axi_bvalid),
        .m_axi_bready           (m_axi_bready),
        .m_axi_bid              (m_axi_bid),
        .m_axi_bresp            (m_axi_bresp),

        .m_axi_arvalid          (m_axi_arvalid),
        .m_axi_arready          (m_axi_arready),
        .m_axi_arid             (m_axi_arid),
        .m_axi_araddr           (m_axi_araddr),
        .m_axi_arlen            (m_axi_arlen),
        .m_axi_arsize           (m_axi_arsize),
        .m_axi_arburst          (m_axi_arburst),
        .m_axi_arlock           (m_axi_arlock),
        .m_axi_arcache          (m_axi_arcache),
        .m_axi_arprot           (m_axi_arprot),
        .m_axi_arqos            (m_axi_arqos),
        .m_axi_arregion         (m_axi_arregion),
        .m_axi_aruser           (m_axi_aruser),

        .m_axi_rvalid           (m_axi_rvalid),
        .m_axi_rready           (m_axi_rready),
        .m_axi_rid              (m_axi_rid),
        .m_axi_rdata            (m_axi_rdata),
        .m_axi_rresp            (m_axi_rresp),
        .m_axi_rlast            (m_axi_rlast),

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
        .k1_aes_iv_base         (k1_aes_iv_base),
        .k2_aes_key             (k2_aes_key),
        .k2_aes_iv_base         (k2_aes_iv_base),
        .keys_valid_out         (keys_valid),

        // SDM TRNG (sys_clk domain, directly to sdm_mailbox)
        .sdm_avmm_address       (sdm_avmm_address),
        .sdm_avmm_write         (sdm_avmm_write),
        .sdm_avmm_read          (sdm_avmm_read),
        .sdm_avmm_writedata     (sdm_avmm_writedata),
        .sdm_avmm_readdata      (sdm_avmm_readdata),
        .sdm_avmm_readdatavalid (sdm_avmm_readdatavalid),
        .sdm_avmm_waitrequest   (sdm_avmm_waitrequest),

        // key_install_mailbox interface (sys_clk-synced from AVMM domain)
        .kim_msg_ready          (kim_msg_ready_sys),
        .kim_msg_data           (kim_msg_data_sys),
        .kim_msg_consume        (kim_msg_consume_sys),

        // Memory fence — not used; host DDR4 access control deferred to CXL drivers
        .mem_fence_enable       (),
        .mem_cfg_window         ()
    );

    // ========================================================================
    // AXI4 Async Bridge: sys_clk (rv64_cxl_top) → ip2hdm_clk (CXL IP)
    // 5x Intel DCFIFO for clock domain crossing
    // ========================================================================
    logic        bridge_awvalid, bridge_awready;
    logic [11:0] bridge_awid;
    logic [51:0] bridge_awaddr;
    logic [7:0]  bridge_awlen;
    logic [2:0]  bridge_awsize;
    logic [1:0]  bridge_awburst, bridge_awlock;
    logic [3:0]  bridge_awcache, bridge_awqos, bridge_awregion;
    logic [2:0]  bridge_awprot;
    logic [31:0] bridge_awuser;

    logic        bridge_wvalid, bridge_wready;
    logic [511:0] bridge_wdata;
    logic [63:0] bridge_wstrb;
    logic        bridge_wlast;

    logic        bridge_bvalid, bridge_bready;
    logic [11:0] bridge_bid;
    logic [1:0]  bridge_bresp;

    logic        bridge_arvalid, bridge_arready;
    logic [11:0] bridge_arid;
    logic [51:0] bridge_araddr;
    logic [7:0]  bridge_arlen;
    logic [2:0]  bridge_arsize;
    logic [1:0]  bridge_arburst, bridge_arlock;
    logic [3:0]  bridge_arcache, bridge_arqos, bridge_arregion;
    logic [2:0]  bridge_arprot;
    logic [31:0] bridge_aruser;

    logic        bridge_rvalid, bridge_rready;
    logic [11:0] bridge_rid;
    logic [511:0] bridge_rdata;
    logic [1:0]  bridge_rresp;
    logic        bridge_rlast;

    axi4_async_bridge #(
        .ADDR_WIDTH     (52),
        .DATA_WIDTH     (512),
        .ID_WIDTH       (12),
        .USER_WIDTH     (32),
        .FIFO_DEPTH_LOG2(4)     // 16 entries
    ) u_axi_cdc (
        // Slave side: sys_clk domain (from rv64_cxl_top)
        .s_clk          (sys_clk),
        .s_rst_n        (sys_rst_n_sync),
        .s_axi_awvalid  (m_axi_awvalid),  .s_axi_awready  (m_axi_awready),
        .s_axi_awid     (m_axi_awid),     .s_axi_awaddr   (m_axi_awaddr),
        .s_axi_awlen    (m_axi_awlen),    .s_axi_awsize   (m_axi_awsize),
        .s_axi_awburst  (m_axi_awburst),  .s_axi_awlock   (m_axi_awlock),
        .s_axi_awcache  (m_axi_awcache),  .s_axi_awprot   (m_axi_awprot),
        .s_axi_awqos    (m_axi_awqos),    .s_axi_awregion (m_axi_awregion),
        .s_axi_awuser   (m_axi_awuser),
        .s_axi_wvalid   (m_axi_wvalid),   .s_axi_wready   (m_axi_wready),
        .s_axi_wdata    (m_axi_wdata),    .s_axi_wstrb    (m_axi_wstrb),
        .s_axi_wlast    (m_axi_wlast),
        .s_axi_bvalid   (m_axi_bvalid),   .s_axi_bready   (m_axi_bready),
        .s_axi_bid      (m_axi_bid),      .s_axi_bresp    (m_axi_bresp),
        .s_axi_arvalid  (m_axi_arvalid),  .s_axi_arready  (m_axi_arready),
        .s_axi_arid     (m_axi_arid),     .s_axi_araddr   (m_axi_araddr),
        .s_axi_arlen    (m_axi_arlen),    .s_axi_arsize   (m_axi_arsize),
        .s_axi_arburst  (m_axi_arburst),  .s_axi_arlock   (m_axi_arlock),
        .s_axi_arcache  (m_axi_arcache),  .s_axi_arprot   (m_axi_arprot),
        .s_axi_arqos    (m_axi_arqos),    .s_axi_arregion (m_axi_arregion),
        .s_axi_aruser   (m_axi_aruser),
        .s_axi_rvalid   (m_axi_rvalid),   .s_axi_rready   (m_axi_rready),
        .s_axi_rid      (m_axi_rid),      .s_axi_rdata    (m_axi_rdata),
        .s_axi_rresp    (m_axi_rresp),    .s_axi_rlast    (m_axi_rlast),

        // Master side: ip2hdm_clk domain (to protocol adapter)
        .m_clk          (ip2hdm_clk),
        .m_rst_n        (cxl_rst_n_sync),
        .m_axi_awvalid  (bridge_awvalid),  .m_axi_awready  (bridge_awready),
        .m_axi_awid     (bridge_awid),     .m_axi_awaddr   (bridge_awaddr),
        .m_axi_awlen    (bridge_awlen),    .m_axi_awsize   (bridge_awsize),
        .m_axi_awburst  (bridge_awburst),  .m_axi_awlock   (bridge_awlock),
        .m_axi_awcache  (bridge_awcache),  .m_axi_awprot   (bridge_awprot),
        .m_axi_awqos    (bridge_awqos),    .m_axi_awregion (bridge_awregion),
        .m_axi_awuser   (bridge_awuser),
        .m_axi_wvalid   (bridge_wvalid),   .m_axi_wready   (bridge_wready),
        .m_axi_wdata    (bridge_wdata),    .m_axi_wstrb    (bridge_wstrb),
        .m_axi_wlast    (bridge_wlast),
        .m_axi_bvalid   (bridge_bvalid),   .m_axi_bready   (bridge_bready),
        .m_axi_bid      (bridge_bid),      .m_axi_bresp    (bridge_bresp),
        .m_axi_arvalid  (bridge_arvalid),  .m_axi_arready  (bridge_arready),
        .m_axi_arid     (bridge_arid),     .m_axi_araddr   (bridge_araddr),
        .m_axi_arlen    (bridge_arlen),    .m_axi_arsize   (bridge_arsize),
        .m_axi_arburst  (bridge_arburst),  .m_axi_arlock   (bridge_arlock),
        .m_axi_arcache  (bridge_arcache),  .m_axi_arprot   (bridge_arprot),
        .m_axi_arqos    (bridge_arqos),    .m_axi_arregion (bridge_arregion),
        .m_axi_aruser   (bridge_aruser),
        .m_axi_rvalid   (bridge_rvalid),   .m_axi_rready   (bridge_rready),
        .m_axi_rid      (bridge_rid),      .m_axi_rdata    (bridge_rdata),
        .m_axi_rresp    (bridge_rresp),    .m_axi_rlast    (bridge_rlast)
    );

    // ========================================================================
    // AXI4 Protocol Adapter: bridge (52-bit, ip2hdm_clk) -> CXL IP (64-bit)
    // ========================================================================

    // Write address channel
    assign axi_awid     = bridge_awid;
    assign axi_awaddr   = {12'h0, bridge_awaddr};  // Zero-extend 52→64
    assign axi_awlen    = {2'b00, bridge_awlen};    // Extend 8→10
    assign axi_awsize   = bridge_awsize;
    assign axi_awburst  = bridge_awburst;
    assign axi_awprot   = bridge_awprot;
    assign axi_awqos    = bridge_awqos;
    assign axi_awuser   = {1'b0, bridge_awuser[5:0]};
    assign axi_awvalid  = bridge_awvalid;
    assign axi_awcache  = bridge_awcache;
    assign axi_awlock   = bridge_awlock;
    assign axi_awregion = bridge_awregion;
    assign axi_awatop   = 6'h0;
    assign bridge_awready = axi_awready;

    // Write data channel
    assign axi_wdata  = bridge_wdata;
    assign axi_wstrb  = bridge_wstrb;
    assign axi_wlast  = bridge_wlast;
    assign axi_wuser  = 1'b0;
    assign axi_wvalid = bridge_wvalid;
    assign bridge_wready = axi_wready;

    // Write response channel
    assign bridge_bid   = axi_bid;
    assign bridge_bresp = axi_bresp;
    assign bridge_bvalid = axi_bvalid;
    assign axi_bready  = bridge_bready;

    // Read address channel
    assign axi_arid     = bridge_arid;
    assign axi_araddr   = {12'h0, bridge_araddr};
    assign axi_arlen    = {2'b00, bridge_arlen};
    assign axi_arsize   = bridge_arsize;
    assign axi_arburst  = bridge_arburst;
    assign axi_arprot   = bridge_arprot;
    assign axi_arqos    = bridge_arqos;
    assign axi_aruser   = bridge_aruser[5:0];
    assign axi_arvalid  = bridge_arvalid;
    assign axi_arcache  = bridge_arcache;
    assign axi_arlock   = bridge_arlock;
    assign axi_arregion = bridge_arregion;
    assign bridge_arready = axi_arready;

    // Read data channel
    assign bridge_rid   = axi_rid;
    assign bridge_rdata = axi_rdata;
    assign bridge_rresp = axi_rresp;
    assign bridge_rlast = axi_rlast;
    assign bridge_rvalid = axi_rvalid;
    assign axi_rready  = bridge_rready;

    // ========================================================================
    // Control Signals
    // ========================================================================

    // CSR AVMM read response — return readdatavalid 1 cycle after read
    // (prevents CXL IP stall if it reads CSRs during init)
    logic csr_avmm_clk, csr_avmm_rstn;
    logic csr_avmm_read, csr_avmm_rdvalid;
    always_ff @(posedge csr_avmm_clk or negedge csr_avmm_rstn)
        if (!csr_avmm_rstn) csr_avmm_rdvalid <= 1'b0;
        else                csr_avmm_rdvalid <= csr_avmm_read;

    // Quiesce handling — ack one cycle after request (matches ed_top_wrapper)
    logic ip2cafu_quiesce_req_ff;
    always_ff @(posedge ip2hdm_clk or negedge ip2hdm_reset_n)
        if (!ip2hdm_reset_n) ip2cafu_quiesce_req_ff <= 1'b0;
        else                 ip2cafu_quiesce_req_ff <= ip2cafu_quiesce_req;
    assign cafu2ip_quiesce_ack = ip2cafu_quiesce_req_ff;

    // CXL Reset handshake — follow ip2usr_cxlreset_req with 1-cycle delay
    // (original ed_top_wrapper_typ2.sv lines 1546-1549)
    logic cxlreset_req;
    logic cxlreset_ack_r;
    always_ff @(posedge ip2hdm_clk or negedge ip2hdm_reset_n)
        if (!ip2hdm_reset_n) cxlreset_ack_r <= 1'b0;
        else                 cxlreset_ack_r <= cxlreset_req;

    // CSR configuration — DVSEC Flexbus registers fed back to CXL IP.
    // Must match Intel reference (cafu_csr0_wrapper.sv POR values):
    //   [95:64] fbcap_hdr2:
    //     [31] pm_init_comp_capable=1, [30] viral_capable=1,
    //     [26:24] cxl_reset_timeout=010, [23] cxl_reset_capable=1,
    //     [22] cache_wb_and_inv_capable=1, [21:20] hdm_count=01 (1 HDM, IP interleaves channels),
    //     [19] mem_hwInit_mode=1, [18] mem_capable=1,
    //     [17] io_capable=1, [16] cache_capable=1, [15:0] dvsec_id=0x0000
    //   [63:32] fbctrl2_status2: all zero
    //   [31:0]  fbctrl_status: mem_enable=1, io_enable=1, cache_enable=0
    assign cafu2ip_csr0_cfg_if = 96'hc2df0000_00000000_00000006;

    // Status outputs
    assign heartbeat = transaction_count;
    assign rocket_active = m_axi_awvalid | m_axi_arvalid | m_axi_wvalid;

    // ========================================================================
    // P2P DMA Re-Encryption Engine
    // Reads K1 ciphertext from DDR4, re-encrypts to K2, writes to GPU BAR
    // Uses aximm1: read (target_hdm=1 → DDR4), write (target_hdm=0 → GPU)
    // ========================================================================

    // ========================================================================
    // Host CAFU AVMM — drives key_install_mailbox via CXL.io BAR
    // ========================================================================
    logic [63:0] cafu_avmm_writedata;
    logic [63:0] cafu_avmm_address;
    logic        cafu_avmm_write;
    logic        cafu_avmm_read;

    // ========================================================================
    // SDM Mailbox Client IP (TRNG entropy source)
    // Generated by gen_sdm_mailbox.tcl — talks to Agilex 7 SDM hard block
    // ========================================================================
    logic [3:0]  sdm_avmm_address;
    logic        sdm_avmm_write;
    logic        sdm_avmm_read;
    logic [31:0] sdm_avmm_writedata;
    logic [31:0] sdm_avmm_readdata;
    logic        sdm_avmm_readdatavalid;
    logic        sdm_avmm_waitrequest;

    sdm_mailbox u_sdm_mbox (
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
    // Mailbox is clocked on ip2cafu_avmm_clk (matches the IP). msg_* outputs
    // are CDC'd to sys_clk for the Rocket to consume.
    //
    // BAR address decode (within ip2cafu_avmm_address):
    //   addr[11:0] ∈ [0x000, 0xFFF]  → key_install_mailbox (payload + status)
    //   anything else                → return 0, no waitrequest
    // (Future: addr[12]+ → stream_router OUT_BAR window in Phase 4c)

    logic        kim_avmm_waitrequest;
    logic [63:0] kim_avmm_readdata;
    logic        kim_avmm_readdatavalid;

    logic              kim_msg_ready_avmm;
    logic [18:0][63:0] kim_msg_data_avmm;     // packed: 19 × 64-bit
    logic              kim_msg_consume_avmm;

    key_install_mailbox u_key_install_mbox (
        .clk            (ip2cafu_avmm_clk),
        .rst_n          (ip2cafu_avmm_rstn),
        .avmm_address   (cafu_avmm_address[21:0]),
        .avmm_write     (cafu_avmm_write),
        .avmm_read      (cafu_avmm_read),
        .avmm_writedata (cafu_avmm_writedata),
        .avmm_byteenable(8'hFF),
        .avmm_waitrequest    (kim_avmm_waitrequest),
        .avmm_readdata       (kim_avmm_readdata),
        .avmm_readdatavalid  (kim_avmm_readdatavalid),
        .msg_ready      (kim_msg_ready_avmm),
        .msg_data       (kim_msg_data_avmm),
        .msg_consume    (kim_msg_consume_avmm)
    );

    // CDC msg_ready: ip2cafu_avmm_clk → sys_clk (2-FF synchronizer).
    // msg_data is held stable on the AVMM side from at least 2 cycles before
    // msg_ready asserts until msg_consume clears it, so a simple 2-FF on
    // msg_ready is sufficient (Rocket reads msg_data combinationally only
    // after observing msg_ready_sys=1, with another cycle of margin).
    logic [1:0] kim_msg_ready_sync;
    logic       kim_msg_ready_sys;
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) kim_msg_ready_sync <= 2'b00;
        else                 kim_msg_ready_sync <= {kim_msg_ready_sync[0], kim_msg_ready_avmm};
    end
    assign kim_msg_ready_sys = kim_msg_ready_sync[1];

    // CDC msg_data: cross from AVMM domain to sys_clk via 2-FF pipeline.
    // Safe because msg_data is stable while msg_ready=1; we delay 2 cycles
    // behind msg_ready so the data has settled by the time Rocket reads.
    logic [18:0][63:0] kim_msg_data_pipe;
    logic [18:0][63:0] kim_msg_data_sys;
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) begin
            kim_msg_data_pipe <= '0;
            kim_msg_data_sys  <= '0;
        end else begin
            kim_msg_data_pipe <= kim_msg_data_avmm;
            kim_msg_data_sys  <= kim_msg_data_pipe;
        end
    end

    // CDC msg_consume: sys_clk → ip2cafu_avmm_clk via toggle handshake.
    logic        kim_consume_toggle_sys;
    logic        kim_msg_consume_sys;     // pulse from rv64_cxl_top
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync)        kim_consume_toggle_sys <= 1'b0;
        else if (kim_msg_consume_sys) kim_consume_toggle_sys <= ~kim_consume_toggle_sys;
    end
    logic [2:0] kim_consume_sync_avmm;
    always_ff @(posedge ip2cafu_avmm_clk or negedge ip2cafu_avmm_rstn) begin
        if (!ip2cafu_avmm_rstn) kim_consume_sync_avmm <= 3'b0;
        else                    kim_consume_sync_avmm <= {kim_consume_sync_avmm[1:0], kim_consume_toggle_sys};
    end
    assign kim_msg_consume_avmm = kim_consume_sync_avmm[2] ^ kim_consume_sync_avmm[1];

    // CXL IP read response: drive directly from mailbox (Phase 4c will
    // mux in stream_router OUT_BAR by address).
    logic [63:0] cafu_rd_data;
    logic        cafu_rd_valid;
    assign cafu_rd_data  = kim_avmm_readdata;
    assign cafu_rd_valid = kim_avmm_readdatavalid;

    // ========================================================================
    // Key Synchronizer: sys_clk → ip2hdm_clk for P2P DMA
    // ========================================================================
    logic [255:0] k1_aes_key_cxl, k2_aes_key_cxl;
    logic [95:0]  k1_aes_iv_base_cxl, k2_aes_iv_base_cxl;
    logic         keys_valid_cxl;

    key_sync u_key_sync (
        .src_clk        (sys_clk),
        .src_rst_n      (sys_rst_n_sync),
        .k1_key_src     (k1_aes_key),
        .k1_iv_src      (k1_aes_iv_base),
        .k2_key_src     (k2_aes_key),
        .k2_iv_src      (k2_aes_iv_base),
        .keys_valid_src (keys_valid),
        .dst_clk        (ip2hdm_clk),
        .dst_rst_n      (cxl_rst_n_sync),
        .k1_key_dst     (k1_aes_key_cxl),
        .k1_iv_dst      (k1_aes_iv_base_cxl),
        .k2_key_dst     (k2_aes_key_cxl),
        .k2_iv_dst      (k2_aes_iv_base_cxl),
        .keys_valid_dst (keys_valid_cxl)
    );

endmodule
