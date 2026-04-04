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
    input  logic        pin_perst_n,       // PCIe PERST# - MUST be separate for HSSI
    input  logic        sys_resetn,        // System/core reset - separate from PERST#

    // ========================================================================
    // CXL Physical Interface (PCIe/CXL lanes - 16 differential pairs)
    // ========================================================================
    input  logic [15:0] cxl_rx_n,          // CXL RX negative
    input  logic [15:0] cxl_rx_p,          // CXL RX positive
    output logic [15:0] cxl_tx_n,          // CXL TX negative
    output logic [15:0] cxl_tx_p,          // CXL TX positive

    // ========================================================================
    // DDR4 Interface (IA-780i SODIMM, Bank 2F/2C)
    // ========================================================================
    output logic        ddr4_ck_p,
    output logic        ddr4_ck_n,
    output logic [16:0] ddr4_a,
    output logic [1:0]  ddr4_ba,
    output logic [1:0]  ddr4_bg,
    output logic        ddr4_cke,
    output logic        ddr4_cs_n,
    output logic        ddr4_odt,
    output logic        ddr4_act_n,
    output logic        ddr4_reset_n,
    output logic        ddr4_par,
    input  logic        ddr4_alert_n,
    inout  wire  [63:0] ddr4_dq,
    inout  wire  [7:0]  ddr4_dqs,
    inout  wire  [7:0]  ddr4_dqs_n,
    inout  wire  [7:0]  ddr4_dbi_n,
    input  logic        ddr4_oct_rzqin,     // On-chip termination reference
    input  logic        ddr4_pll_ref_clk,   // DDR4 PLL reference clock

    // ========================================================================
    // JTAG Debug Interface (directly exposed for debug)
    // ========================================================================
    input  logic        jtag_tck,
    input  logic        jtag_tms,
    input  logic        jtag_tdi,
    output logic        jtag_tdo,

    // ========================================================================
    // UART Console
    // ========================================================================
    output logic        uart_tx,
    input  logic        uart_rx,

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
    input  logic        i_phy_15_pipe_RxBitSlip_Ack
);

    // ========================================================================
    // Internal Signals (512-bit wide - NO external pins!)
    // ========================================================================

    // Clocks from CXL IP
    logic ip2hdm_clk;
    logic ip2hdm_reset_n;
    logic nInit_done;

    // ========================================================================
    // Intel Reset Release IP — proper FPGA configuration done sequencing.
    // nInit_done is active-low: 0 = fabric ready, 1 = still initializing.
    // The hard macro correctly sequences with the Agilex config controller,
    // which the R-Tile requires for link training.
    // ========================================================================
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
        .resetn                            (pin_perst_n),
        .nInit_done                        (nInit_done),
        .pll_lock_o                        (pll_lock_o),

        // HDM clock and resets
        .ip2hdm_clk                        (ip2hdm_clk),
        .ip2hdm_reset_n                    (ip2hdm_reset_n),
        .cxl_warm_rst_n                    (cxl_warm_rst_n),
        .cxl_cold_rst_n                    (cxl_cold_rst_n),

        // Memory size config (DDR4 capacity in bytes, from EMIF cal)
        .mc2ip_memsize                     (64'd17_179_869_184),  // 16 GB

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
        .mc2ip_1_sr_status                 (5'b0),  // Channel 1 unused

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

        // CSR AVMM interface - tied off
        .ip2csr_avmm_clk                   (),
        .ip2csr_avmm_rstn                  (),
        .csr2ip_avmm_waitrequest           (1'b0),
        .csr2ip_avmm_readdata              (64'h0),
        .csr2ip_avmm_readdatavalid         (1'b0),
        .ip2csr_avmm_writedata             (),
        .ip2csr_avmm_poison                (),
        .ip2csr_avmm_address               (),
        .ip2csr_avmm_write                 (),
        .ip2csr_avmm_read                  (),
        .ip2csr_avmm_byteenable            (),

        // CAFU AVMM interface → DMA MMIO bridge (host-side control)
        .ip2cafu_avmm_clk                  (ip2cafu_avmm_clk),
        .ip2cafu_avmm_rstn                 (ip2cafu_avmm_rstn),
        .cafu2ip_avmm_waitrequest          (1'b0),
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

        // CXL Reset handshake — ack immediately, never initiate
        .usr2ip_cxlreset_initiate          (1'b0),
        .usr2ip_cxlreset_ack               (1'b1),
        .ip2usr_cxlreset_req               (),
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

        // AXI-ST coherency channel 1 — accept all (no CXL.cache)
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

        // HDM AXI4 Channel 1 (DMA reads from DDR4)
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
    // DDR4 EMIF + AXI-to-Avalon adapters
    // Channel 0 serves host CXL.mem writes, Channel 1 serves DMA reads
    // Simple round-robin arbiter multiplexes both onto single EMIF port
    // ========================================================================

    // Avalon-MM signals from each adapter
    logic        amm0_read, amm0_write, amm1_read, amm1_write;
    logic [25:0] amm0_address, amm1_address;
    logic [511:0] amm0_writedata, amm1_writedata;
    logic [63:0] amm0_byteenable, amm1_byteenable;
    logic [6:0]  amm0_burstcount, amm1_burstcount;
    logic        amm0_ready, amm1_ready;
    logic [511:0] amm0_readdata, amm1_readdata;
    logic        amm0_readdatavalid, amm1_readdatavalid;

    // Shared EMIF Avalon-MM
    logic        emif_amm_ready, emif_amm_read, emif_amm_write;
    logic [25:0] emif_amm_address;
    logic [511:0] emif_amm_writedata, emif_amm_readdata;
    logic [63:0] emif_amm_byteenable;
    logic [6:0]  emif_amm_burstcount;
    logic        emif_amm_readdatavalid;
    logic        emif_usr_clk, emif_usr_reset_n;
    logic        emif_cal_success, emif_cal_fail;

    // AXI4-to-Avalon adapter for HDM channel 0
    // AXI4-to-Avalon adapter for HDM channel 0 (host CXL.mem → DDR4)
    logic hdm0_awready_raw;
    logic hdm0_arready_raw;
    axi4_to_avmm u_hdm0_adapter (
        .clk(ip2hdm_clk), .rst_n(cxl_rst_n_sync),
        .axi_awvalid(hdm0_awvalid),
        .axi_awready(hdm0_awready_raw),
        .axi_awid(hdm0_awid), .axi_awaddr(hdm0_awaddr),
        .axi_awlen(hdm0_awlen), .axi_awsize(hdm0_awsize), .axi_awburst(hdm0_awburst),
        // When streaming: suppress write to DDR4, DMA consumes the data
        // When not streaming: normal DDR4 write
        // When streaming: suppress DDR4 write, DMA consumes data
        .axi_wvalid(hdm0_wvalid && !str_intercept),
        .axi_wready(hdm0_wready_ddr4),
        .axi_wdata(hdm0_wdata), .axi_wstrb(hdm0_wstrb), .axi_wlast(hdm0_wlast),
        .axi_bvalid(hdm0_bvalid_ddr4), .axi_bready(hdm0_bready),
        .axi_bid(hdm0_bid_ddr4), .axi_bresp(hdm0_bresp_ddr4),
        .axi_arvalid(hdm0_arvalid), .axi_arready(hdm0_arready_raw),
        .axi_arid(hdm0_arid), .axi_araddr(hdm0_araddr),
        .axi_arlen(hdm0_arlen), .axi_arsize(hdm0_arsize), .axi_arburst(hdm0_arburst),
        .axi_rvalid(hdm0_rvalid), .axi_rready(hdm0_rready),
        .axi_rid(hdm0_rid), .axi_rdata(hdm0_rdata),
        .axi_rresp(hdm0_rresp), .axi_rlast(hdm0_rlast),
        .amm_ready(amm0_ready), .amm_read(amm0_read), .amm_write(amm0_write),
        .amm_address(amm0_address), .amm_writedata(amm0_writedata),
        .amm_byteenable(amm0_byteenable), .amm_burstcount(amm0_burstcount),
        .amm_readdata(amm0_readdata), .amm_readdatavalid(amm0_readdatavalid)
    );

    // AXI4-to-Avalon adapter for HDM channel 1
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
        .amm_ready(amm1_ready), .amm_read(amm1_read), .amm_write(amm1_write),
        .amm_address(amm1_address), .amm_writedata(amm1_writedata),
        .amm_byteenable(amm1_byteenable), .amm_burstcount(amm1_burstcount),
        .amm_readdata(amm1_readdata), .amm_readdatavalid(amm1_readdatavalid)
    );

    // Simple round-robin arbiter: channel 0 has priority (host writes)
    // Both adapters are single-beat, so no burst interleaving concern
    logic arb_sel;  // 0 = ch0, 1 = ch1
    wire ch0_active = amm0_read || amm0_write;
    wire ch1_active = amm1_read || amm1_write;

    always_ff @(posedge ip2hdm_clk or negedge cxl_rst_n_sync) begin
        if (!cxl_rst_n_sync)
            arb_sel <= 1'b0;
        else if (!ch0_active && !ch1_active)
            arb_sel <= ~arb_sel;  // Toggle when idle
    end

    wire grant_ch0 = ch0_active && (!ch1_active || !arb_sel);
    wire grant_ch1 = ch1_active && !grant_ch0;

    // Mux to EMIF
    assign emif_amm_read       = grant_ch0 ? amm0_read       : amm1_read;
    assign emif_amm_write      = grant_ch0 ? amm0_write      : amm1_write;
    assign emif_amm_address    = grant_ch0 ? amm0_address    : amm1_address;
    assign emif_amm_writedata  = grant_ch0 ? amm0_writedata  : amm1_writedata;
    assign emif_amm_byteenable = grant_ch0 ? amm0_byteenable : amm1_byteenable;
    assign emif_amm_burstcount = grant_ch0 ? amm0_burstcount : amm1_burstcount;

    // Demux ready/readdata back
    assign amm0_ready          = grant_ch0 ? emif_amm_ready          : 1'b0;
    assign amm1_ready          = grant_ch1 ? emif_amm_ready          : 1'b0;
    assign amm0_readdata       = emif_amm_readdata;
    assign amm1_readdata       = emif_amm_readdata;
    assign amm0_readdatavalid  = grant_ch0 ? emif_amm_readdatavalid  : 1'b0;
    assign amm1_readdatavalid  = grant_ch1 ? emif_amm_readdatavalid  : 1'b0;

    // DDR4 EMIF instance
    emif_ddr4 u_emif (
        .local_reset_req      (1'b0),
        .local_reset_done     (),
        .pll_ref_clk          (ddr4_pll_ref_clk),
        .oct_rzqin            (ddr4_oct_rzqin),
        .mem_ck               (ddr4_ck_p),
        .mem_ck_n             (ddr4_ck_n),
        .mem_a                (ddr4_a),
        .mem_act_n            (ddr4_act_n),
        .mem_ba               (ddr4_ba),
        .mem_bg               (ddr4_bg),
        .mem_cke              (ddr4_cke),
        .mem_cs_n             (ddr4_cs_n),
        .mem_odt              (ddr4_odt),
        .mem_reset_n          (ddr4_reset_n),
        .mem_par              (ddr4_par),
        .mem_alert_n          (ddr4_alert_n),
        .mem_dqs              (ddr4_dqs),
        .mem_dqs_n            (ddr4_dqs_n),
        .mem_dq               (ddr4_dq),
        .mem_dbi_n            (ddr4_dbi_n),
        .local_cal_success    (emif_cal_success),
        .local_cal_fail       (emif_cal_fail),
        .emif_usr_reset_n     (emif_usr_reset_n),
        .emif_usr_clk         (emif_usr_clk),
        .amm_ready_0          (emif_amm_ready),
        .amm_read_0           (emif_amm_read),
        .amm_write_0          (emif_amm_write),
        .amm_address_0        (emif_amm_address),
        .amm_readdata_0       (emif_amm_readdata),
        .amm_writedata_0      (emif_amm_writedata),
        .amm_burstcount_0     (emif_amm_burstcount),
        .amm_byteenable_0     (emif_amm_byteenable),
        .amm_readdatavalid_0  (emif_amm_readdatavalid),
        .calbus_read          (calbus_read),
        .calbus_write         (calbus_write),
        .calbus_address       (calbus_address),
        .calbus_wdata         (calbus_wdata),
        .calbus_rdata         (calbus_rdata),
        .calbus_seq_param_tbl (calbus_seq_param_tbl),
        .calbus_clk           (calbus_clk)
    );

    // EMIF Calibration IP
    logic        calbus_read, calbus_write, calbus_clk;
    logic [19:0] calbus_address;
    logic [31:0] calbus_wdata, calbus_rdata;
    logic [4095:0] calbus_seq_param_tbl;

    emif_cal u_emif_cal (
        .calbus_read_0          (calbus_read),
        .calbus_write_0         (calbus_write),
        .calbus_address_0       (calbus_address),
        .calbus_wdata_0         (calbus_wdata),
        .calbus_rdata_0         (calbus_rdata),
        .calbus_seq_param_tbl_0 (calbus_seq_param_tbl),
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

    reset_sync u_rst_sync_sys (
        .clk        (sys_clk),
        .rst_n_async(sys_resetn),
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

        // DMA MMIO from firmware (sys_clk → CDC → ip2hdm_clk)
        .fw_dma_wr_en           (fw_dma_wr_en),
        .fw_dma_addr            (fw_dma_addr),
        .fw_dma_wr_data         (fw_dma_wr_data),

        // SDM TRNG (sys_clk domain, directly to sdm_mailbox)
        .sdm_avmm_address       (sdm_avmm_address),
        .sdm_avmm_write         (sdm_avmm_write),
        .sdm_avmm_read          (sdm_avmm_read),
        .sdm_avmm_writedata     (sdm_avmm_writedata),
        .sdm_avmm_readdata      (sdm_avmm_readdata),
        .sdm_avmm_readdatavalid (sdm_avmm_readdatavalid),
        .sdm_avmm_waitrequest   (sdm_avmm_waitrequest),

        // AVMM mailbox (sys_clk domain, CDC to ip2cafu_avmm_clk)
        .mbox_tx_data           (mbox_tx_data),
        .mbox_tx_valid          (mbox_tx_valid),
        .mbox_tx_ready          (mbox_tx_ready),
        .mbox_rx_data           (mbox_rx_data),
        .mbox_rx_valid          (mbox_rx_valid),
        .mbox_rx_ack            (mbox_rx_ack),

        // Memory fence — disconnected for bring-up (no fencing)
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

    // Quiesce handling
    assign cafu2ip_quiesce_ack = ip2cafu_quiesce_req;

    // CSR configuration - minimal
    // DVSEC Flexbus registers fed back to CXL IP:
    //   [95:64] fbcap_hdr2:      hdm_count=1, mem_hwInit_mode=1, mem_capable=1, dvsec_id=0x0003
    //   [63:32] fbctrl2_status2: all zero (no CXL reset, no cache invalidate)
    //   [31:0]  fbctrl_status:   mem_enable=1
    assign cafu2ip_csr0_cfg_if = 96'h003c0003_00000000_00000004;

    // Status outputs
    assign heartbeat = transaction_count;
    assign rocket_active = m_axi_awvalid | m_axi_arvalid | m_axi_wvalid;

    // ========================================================================
    // P2P DMA Re-Encryption Engine
    // Reads K1 ciphertext from DDR4, re-encrypts to K2, writes to GPU BAR
    // Uses aximm1: read (target_hdm=1 → DDR4), write (target_hdm=0 → GPU)
    // ========================================================================

    // ========================================================================
    // Host CAFU AVMM — address decode + mailbox CDC
    // ========================================================================
    logic [63:0] cafu_avmm_writedata;
    logic [63:0] cafu_avmm_address;
    logic        cafu_avmm_write;
    logic        cafu_avmm_read;

    // Host AVMM address decode: bit 7 selects DMA (0) vs mailbox (1)
    wire cafu_is_mbox = cafu_avmm_address[7];
    wire cafu_is_dma  = !cafu_avmm_address[7];

    // Host CAN read DMA status but CANNOT write DMA control
    assign dma_mmio_rd_en   = cafu_avmm_read && cafu_is_dma;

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
    // DMA MMIO from Rocket — toggle CDC (sys_clk → ip2hdm_clk)
    // Fire-and-forget: firmware writes 2-3 registers sequentially with
    // many cycles between writes, so no back-pressure needed.
    // ========================================================================
    logic        fw_dma_wr_en;
    logic [5:0]  fw_dma_addr;
    logic [63:0] fw_dma_wr_data;

    // Latch + toggle on sys_clk
    logic        dma_wr_toggle_sys;
    logic [5:0]  dma_wr_addr_lat;
    logic [63:0] dma_wr_data_lat;

    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) begin
            dma_wr_toggle_sys <= 1'b0;
            dma_wr_addr_lat   <= 6'd0;
            dma_wr_data_lat   <= 64'd0;
        end else if (fw_dma_wr_en) begin
            dma_wr_addr_lat   <= fw_dma_addr;
            dma_wr_data_lat   <= fw_dma_wr_data;
            dma_wr_toggle_sys <= ~dma_wr_toggle_sys;
        end
    end

    // Detect toggle on ip2hdm_clk → generate write pulse
    logic [2:0] dma_wr_sync;
    always_ff @(posedge ip2hdm_clk or negedge cxl_rst_n_sync) begin
        if (!cxl_rst_n_sync)
            dma_wr_sync <= 3'b0;
        else
            dma_wr_sync <= {dma_wr_sync[1:0], dma_wr_toggle_sys};
    end
    wire dma_wr_from_fw = dma_wr_sync[2] ^ dma_wr_sync[1];

    // Mux: firmware writes (via CDC) OR host reads (existing path)
    assign dma_mmio_wr_en   = dma_wr_from_fw;
    assign dma_mmio_wr_data = dma_wr_data_lat;

    // Address mux: firmware write address or host read address
    // dma_mmio_addr is already assigned above for host reads;
    // override with firmware address when a firmware write arrives
    // (host reads and firmware writes don't happen simultaneously)
    always_comb begin
        if (dma_wr_from_fw)
            dma_mmio_addr = dma_wr_addr_lat;
        else
            dma_mmio_addr = cafu_avmm_address[5:0];
    end

    // ========================================================================
    // AVMM Mailbox CDC (sys_clk ↔ ip2cafu_avmm_clk)
    // Single-entry producer-consumer with toggle handshake per direction.
    // ========================================================================
    logic [31:0] mbox_tx_data;
    logic        mbox_tx_valid;
    logic        mbox_tx_ready;
    logic [31:0] mbox_rx_data;
    logic        mbox_rx_valid;
    logic        mbox_rx_ack;

    // --- Rocket → Host (TX) ---
    // sys_clk: firmware writes mbox_tx_data, pulses mbox_tx_valid
    logic        tx_toggle_sys;
    logic [31:0] tx_data_lat;
    logic        tx_pending_sys;

    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) begin
            tx_toggle_sys <= 1'b0;
            tx_data_lat   <= 32'd0;
            tx_pending_sys <= 1'b0;
        end else begin
            if (mbox_tx_valid) begin
                tx_data_lat    <= mbox_tx_data;
                tx_toggle_sys  <= ~tx_toggle_sys;
                tx_pending_sys <= 1'b1;
            end
            if (tx_consumed_sys)
                tx_pending_sys <= 1'b0;
        end
    end
    assign mbox_tx_ready = ~tx_pending_sys;

    // ip2cafu_avmm_clk: detect toggle, capture data for host reads
    logic [2:0]  tx_sync_avmm;
    logic [31:0] tx_data_avmm;
    logic        tx_avail_avmm;
    logic        tx_consumed_toggle_avmm;

    always_ff @(posedge ip2cafu_avmm_clk or negedge ip2cafu_avmm_rstn) begin
        if (!ip2cafu_avmm_rstn) begin
            tx_sync_avmm <= 3'b0;
            tx_data_avmm <= 32'd0;
            tx_avail_avmm <= 1'b0;
            tx_consumed_toggle_avmm <= 1'b0;
        end else begin
            tx_sync_avmm <= {tx_sync_avmm[1:0], tx_toggle_sys};
            if (tx_sync_avmm[2] ^ tx_sync_avmm[1]) begin
                tx_data_avmm  <= tx_data_lat;
                tx_avail_avmm <= 1'b1;
            end
            // Host reads TX via ip2cafu_avmm
            if (cafu_avmm_read && cafu_is_mbox && cafu_avmm_address[3:0] == 4'd0) begin
                tx_avail_avmm <= 1'b0;
                tx_consumed_toggle_avmm <= ~tx_consumed_toggle_avmm;
            end
        end
    end

    // Sync tx_consumed back to sys_clk
    logic [2:0] tx_consumed_sync;
    wire tx_consumed_sys = tx_consumed_sync[2] ^ tx_consumed_sync[1];
    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync)
            tx_consumed_sync <= 3'b0;
        else
            tx_consumed_sync <= {tx_consumed_sync[1:0], tx_consumed_toggle_avmm};
    end

    // --- Host → Rocket (RX) ---
    // ip2cafu_avmm_clk: host writes RX data
    logic        rx_toggle_avmm;
    logic [31:0] rx_data_avmm;

    always_ff @(posedge ip2cafu_avmm_clk or negedge ip2cafu_avmm_rstn) begin
        if (!ip2cafu_avmm_rstn) begin
            rx_toggle_avmm <= 1'b0;
            rx_data_avmm   <= 32'd0;
        end else begin
            if (cafu_avmm_write && cafu_is_mbox && cafu_avmm_address[3:0] == 4'd0) begin
                rx_data_avmm   <= cafu_avmm_writedata[31:0];
                rx_toggle_avmm <= ~rx_toggle_avmm;
            end
        end
    end

    // sys_clk: detect toggle, present data to Rocket
    logic [2:0] rx_sync_sys;
    logic       rx_pending_sys;

    always_ff @(posedge sys_clk or negedge sys_rst_n_sync) begin
        if (!sys_rst_n_sync) begin
            rx_sync_sys    <= 3'b0;
            rx_pending_sys <= 1'b0;
            mbox_rx_data   <= 32'd0;
        end else begin
            rx_sync_sys <= {rx_sync_sys[1:0], rx_toggle_avmm};
            if (rx_sync_sys[2] ^ rx_sync_sys[1]) begin
                mbox_rx_data   <= rx_data_avmm;
                rx_pending_sys <= 1'b1;
            end
            if (mbox_rx_ack)
                rx_pending_sys <= 1'b0;
        end
    end
    assign mbox_rx_valid = rx_pending_sys;

    // Host-side AVMM read data mux (DMA status or mailbox)
    logic [63:0] cafu_avmm_rddata_mux;
    logic        cafu_avmm_rdvalid_mux;

    always_ff @(posedge ip2cafu_avmm_clk or negedge ip2cafu_avmm_rstn) begin
        if (!ip2cafu_avmm_rstn) begin
            cafu_avmm_rdvalid_mux <= 1'b0;
            cafu_avmm_rddata_mux  <= 64'd0;
        end else begin
            cafu_avmm_rdvalid_mux <= 1'b0;
            if (cafu_avmm_read) begin
                if (cafu_is_mbox) begin
                    cafu_avmm_rdvalid_mux <= 1'b1;
                    case (cafu_avmm_address[3:0])
                        4'd0:    cafu_avmm_rddata_mux <= {32'h0, tx_data_avmm};   // Host reads TX
                        4'd2:    cafu_avmm_rddata_mux <= {62'h0, rx_pending_sys, tx_avail_avmm}; // Status
                        default: cafu_avmm_rddata_mux <= 64'd0;
                    endcase
                end
            end
        end
    end

    // Final read data to CXL IP: mux DMA response vs mailbox response
    // cafu_rd_data/valid feed cafu2ip_avmm_readdata/readdatavalid on CXL IP
    logic [63:0] cafu_rd_data;
    logic        cafu_rd_valid;
    assign cafu_rd_data  = cafu_is_mbox ? cafu_avmm_rddata_mux  : dma_mmio_rd_data;
    assign cafu_rd_valid = cafu_is_mbox ? cafu_avmm_rdvalid_mux : dma_mmio_rd_valid;

    p2p_dma_engine u_p2p_dma (
        .clk            (ip2hdm_clk),
        .rst_n          (ip2hdm_reset_n),

        // MMIO registers
        .mmio_wr_en     (dma_mmio_wr_en),
        .mmio_addr      (dma_mmio_addr),
        .mmio_wr_data   (dma_mmio_wr_data),
        .mmio_rd_en     (dma_mmio_rd_en),
        .mmio_rd_data   (dma_mmio_rd_data),
        .mmio_rd_valid  (dma_mmio_rd_valid),

        // AXI4 Read (DDR4, target_hdm=1)
        .axi_arvalid    (dma_arvalid),
        .axi_arready    (dma_arready),
        .axi_arid       (dma_arid),
        .axi_araddr     (dma_araddr),
        .axi_arlen      (dma_arlen),
        .axi_arsize     (dma_arsize),
        .axi_arburst    (dma_arburst),
        .axi_aruser     (dma_aruser),
        .axi_arcache    (dma_arcache),
        .axi_arlock     (dma_arlock),
        .axi_arregion   (dma_arregion),
        .axi_arprot     (dma_arprot),
        .axi_arqos      (dma_arqos),
        .axi_rvalid     (dma_rvalid),
        .axi_rready     (dma_rready),
        .axi_rid        (dma_rid),
        .axi_rdata      (dma_rdata),
        .axi_rresp      (dma_rresp),
        .axi_rlast      (dma_rlast),

        // AXI4 Write (GPU BAR, target_hdm=0)
        .axi_awvalid    (dma_awvalid),
        .axi_awready    (dma_awready),
        .axi_awid       (dma_awid),
        .axi_awaddr     (dma_awaddr),
        .axi_awlen      (dma_awlen),
        .axi_awsize     (dma_awsize),
        .axi_awburst    (dma_awburst),
        .axi_awuser     (dma_awuser),
        .axi_awcache    (dma_awcache),
        .axi_awlock     (dma_awlock),
        .axi_awregion   (dma_awregion),
        .axi_awatop     (dma_awatop),
        .axi_awprot     (dma_awprot),
        .axi_awqos      (dma_awqos),
        .axi_wvalid     (dma_wvalid),
        .axi_wready     (dma_wready),
        .axi_wdata      (dma_wdata),
        .axi_wstrb      (dma_wstrb),
        .axi_wlast      (dma_wlast),
        .axi_wuser      (dma_wuser),
        .axi_bvalid     (dma_bvalid),
        .axi_bready     (dma_bready),
        .axi_bid        (dma_bid),
        .axi_bresp      (dma_bresp),

        // Streaming fast path (hardware mux, software-enabled via MMIO ctrl[2])
        // Streaming input from host CXL.mem write path
        .str_data       (hdm0_wdata),          // Write data from host CXL.mem
        .str_valid      (hdm0_wvalid && str_intercept),
        .str_ready      (dma_str_ready),

        // Crypto keys (synchronized from sys_clk to ip2hdm_clk)
        .k1_key         (k1_aes_key_cxl),
        .k2_key         (k2_aes_key_cxl),
        .k1_iv_base     (k1_aes_iv_base_cxl),
        .k2_iv_base     (k2_aes_iv_base_cxl),
        .keys_valid     (keys_valid_cxl)
    );

    // ========================================================================
    // Fast Path Mux: intercept ip2hdm_aximm0 writes when DMA can stream
    // When str_ready=1, host write data goes directly to DMA pipe (no DDR4)
    // When str_ready=0, host write data goes to DDR4 via normal HDM path
    // ========================================================================
    logic dma_str_ready;
    logic str_intercept;

    // HDM0 write response mux: DDR4 adapter or stream-ack
    logic hdm0_wready_ddr4, hdm0_bvalid_ddr4;
    logic [7:0] hdm0_bid_ddr4;
    logic [1:0] hdm0_bresp_ddr4;

    // When streaming: CXL IP write is consumed by DMA, ack immediately
    // When not streaming: normal DDR4 adapter response
    assign hdm0_awready = hdm0_awready_raw;
    assign hdm0_arready = hdm0_arready_raw;
    assign hdm0_wready = str_intercept ? 1'b1 : hdm0_wready_ddr4;
    assign hdm0_bvalid = str_intercept ? hdm0_wvalid : hdm0_bvalid_ddr4;
    assign hdm0_bid    = str_intercept ? hdm0_awid     : hdm0_bid_ddr4;
    assign hdm0_bresp  = str_intercept ? 2'b00         : hdm0_bresp_ddr4;

    // Hardware mux, software-controlled:
    // DMA engine's str_ready already gates on reg_ctrl[2] (stream_enable)
    // set by firmware via MMIO. When str_ready=1, mux intercepts host writes
    // and feeds them directly to re-encrypt pipe. Otherwise → DDR4.
    assign str_intercept = dma_str_ready;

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
