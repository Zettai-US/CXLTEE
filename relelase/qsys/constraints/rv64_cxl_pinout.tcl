# rv64_cxl_pinout.tcl - Pin assignments for rv64_cxl_fpga_top on IA-780i
# Adapted from reference ia780i_pinout.tcl (DDR4 removed, PERST renamed)

# =============================================================================
# Device Configuration
# =============================================================================
set_global_assignment -name DEVICE AGIB023R18A1E2VR0
set_global_assignment -name BOARD default
set_global_assignment -name ERROR_CHECK_FREQUENCY_DIVISOR 1
set_global_assignment -name ENABLE_ED_CRC_CHECK ON
set_global_assignment -name MINIMUM_SEU_INTERVAL 0
set_global_assignment -name DEVICE_INITIALIZATION_CLOCK OSC_CLK_1_125MHZ
set_global_assignment -name AUTO_RESTART_CONFIGURATION OFF
set_global_assignment -name STRATIXV_CONFIGURATION_SCHEME "AVST X8"

# =============================================================================
# SmartVID Power Management (PMBus)
# =============================================================================
set_global_assignment -name USE_PWRMGT_SCL SDM_IO0
set_global_assignment -name USE_PWRMGT_SDA SDM_IO12
set_global_assignment -name USE_PWRMGT_ALERT SDM_IO9
set_global_assignment -name USE_CONF_DONE SDM_IO16
set_global_assignment -name USE_INIT_DONE SDM_IO5
set_global_assignment -name USE_HPS_COLD_RESET SDM_IO7
set_global_assignment -name VID_OPERATION_MODE "PMBUS SLAVE"
set_global_assignment -name PWRMGT_DEVICE_ADDRESS_IN_PMBUS_SLAVE_MODE 01
set_global_assignment -name GENERATE_PR_RBF_FILE ON
set_global_assignment -name PWRMGT_VOLTAGE_OUTPUT_FORMAT "LINEAR FORMAT"
set_global_assignment -name PWRMGT_LINEAR_FORMAT_N "-12"
set_global_assignment -name GENERATE_COMPRESSED_SOF ON

# =============================================================================
# Reset Interface (pin_perst_n in our RTL, resetn in reference)
# =============================================================================
set_location_assignment PIN_L31 -to pin_perst_n
set_instance_assignment -name IO_STANDARD "1.0 V" -to pin_perst_n

# =============================================================================
# Fabric PLL Reference Clock (refclk4 = 100 MHz user clock)
# =============================================================================
set_location_assignment PIN_A25 -to refclk4
set_instance_assignment -name IO_STANDARD "TRUE DIFFERENTIAL SIGNALING" -to refclk4

# =============================================================================
# CXL/PCIe Reference Clocks
# =============================================================================
set_location_assignment PIN_AR37 -to refclk0
set_instance_assignment -name IO_STANDARD HCSL -to refclk0
set_location_assignment PIN_AG37 -to refclk1
set_instance_assignment -name IO_STANDARD HCSL -to refclk1

# =============================================================================
# CXL TX Pin Assignments (x16 lanes)
# =============================================================================
set_location_assignment PIN_AR41 -to cxl_tx_p[0]
set_location_assignment PIN_AP44 -to cxl_tx_p[1]
set_location_assignment PIN_AL41 -to cxl_tx_p[2]
set_location_assignment PIN_AK44 -to cxl_tx_p[3]
set_location_assignment PIN_AG41 -to cxl_tx_p[4]
set_location_assignment PIN_AF44 -to cxl_tx_p[5]
set_location_assignment PIN_AC41 -to cxl_tx_p[6]
set_location_assignment PIN_AB44 -to cxl_tx_p[7]
set_location_assignment PIN_W41  -to cxl_tx_p[8]
set_location_assignment PIN_V44  -to cxl_tx_p[9]
set_location_assignment PIN_R41  -to cxl_tx_p[10]
set_location_assignment PIN_P44  -to cxl_tx_p[11]
set_location_assignment PIN_L41  -to cxl_tx_p[12]
set_location_assignment PIN_V38  -to cxl_tx_p[13]
set_location_assignment PIN_P38  -to cxl_tx_p[14]
set_location_assignment PIN_K38  -to cxl_tx_p[15]
set_location_assignment PIN_AT40 -to cxl_tx_n[0]
set_location_assignment PIN_AN43 -to cxl_tx_n[1]
set_location_assignment PIN_AM40 -to cxl_tx_n[2]
set_location_assignment PIN_AJ43 -to cxl_tx_n[3]
set_location_assignment PIN_AH40 -to cxl_tx_n[4]
set_location_assignment PIN_AE43 -to cxl_tx_n[5]
set_location_assignment PIN_AD40 -to cxl_tx_n[6]
set_location_assignment PIN_AA43 -to cxl_tx_n[7]
set_location_assignment PIN_Y40  -to cxl_tx_n[8]
set_location_assignment PIN_U43  -to cxl_tx_n[9]
set_location_assignment PIN_T40  -to cxl_tx_n[10]
set_location_assignment PIN_N43  -to cxl_tx_n[11]
set_location_assignment PIN_M40  -to cxl_tx_n[12]
set_location_assignment PIN_U37  -to cxl_tx_n[13]
set_location_assignment PIN_N37  -to cxl_tx_n[14]
set_location_assignment PIN_J37  -to cxl_tx_n[15]

set_instance_assignment -name IO_STANDARD "HIGH SPEED DIFFERENTIAL I/O" -to cxl_tx_n[*]
set_instance_assignment -name IO_STANDARD "HIGH SPEED DIFFERENTIAL I/O" -to cxl_tx_p[*]

# =============================================================================
# CXL RX Pin Assignments (x16 lanes)
# =============================================================================
set_location_assignment PIN_AL47 -to cxl_rx_p[0]
set_location_assignment PIN_AG47 -to cxl_rx_p[1]
set_location_assignment PIN_AC47 -to cxl_rx_p[2]
set_location_assignment PIN_W47  -to cxl_rx_p[3]
set_location_assignment PIN_R47  -to cxl_rx_p[4]
set_location_assignment PIN_L47  -to cxl_rx_p[5]
set_location_assignment PIN_G47  -to cxl_rx_p[6]
set_location_assignment PIN_K44  -to cxl_rx_p[7]
set_location_assignment PIN_D46  -to cxl_rx_p[8]
set_location_assignment PIN_F44  -to cxl_rx_p[9]
set_location_assignment PIN_G41  -to cxl_rx_p[10]
set_location_assignment PIN_C41  -to cxl_rx_p[11]
set_location_assignment PIN_B38  -to cxl_rx_p[12]
set_location_assignment PIN_F38  -to cxl_rx_p[13]
set_location_assignment PIN_C35  -to cxl_rx_p[14]
set_location_assignment PIN_G35  -to cxl_rx_p[15]
set_location_assignment PIN_AM46 -to cxl_rx_n[0]
set_location_assignment PIN_AH46 -to cxl_rx_n[1]
set_location_assignment PIN_AD46 -to cxl_rx_n[2]
set_location_assignment PIN_Y46  -to cxl_rx_n[3]
set_location_assignment PIN_T46  -to cxl_rx_n[4]
set_location_assignment PIN_M46  -to cxl_rx_n[5]
set_location_assignment PIN_H46  -to cxl_rx_n[6]
set_location_assignment PIN_J43  -to cxl_rx_n[7]
set_location_assignment PIN_C45  -to cxl_rx_n[8]
set_location_assignment PIN_E43  -to cxl_rx_n[9]
set_location_assignment PIN_H40  -to cxl_rx_n[10]
set_location_assignment PIN_D40  -to cxl_rx_n[11]
set_location_assignment PIN_A37  -to cxl_rx_n[12]
set_location_assignment PIN_E37  -to cxl_rx_n[13]
set_location_assignment PIN_D34  -to cxl_rx_n[14]
set_location_assignment PIN_H34  -to cxl_rx_n[15]

set_instance_assignment -name IO_STANDARD "HIGH SPEED DIFFERENTIAL I/O" -to cxl_rx_n[*]
set_instance_assignment -name IO_STANDARD "HIGH SPEED DIFFERENTIAL I/O" -to cxl_rx_p[*]

# =============================================================================
# DDR4 Interface - Bank 2F/2C (IA-780i P0 SODIMM, CH0 only)
# Pin assignments from ia780i_type2_vortex reference (mem_*[0][N] → ddr4_*[N])
# =============================================================================

# DDR4 Clock
set_location_assignment PIN_CL25 -to ddr4_ck_p
set_location_assignment PIN_CK26 -to ddr4_ck_n
set_instance_assignment -name IO_STANDARD "DIFFERENTIAL 1.2-V SSTL" -to ddr4_ck_p
set_instance_assignment -name IO_STANDARD "DIFFERENTIAL 1.2-V SSTL" -to ddr4_ck_n

# DDR4 Address
set_location_assignment PIN_CR29 -to ddr4_a[0]
set_location_assignment PIN_CT30 -to ddr4_a[1]
set_location_assignment PIN_CN29 -to ddr4_a[2]
set_location_assignment PIN_CM30 -to ddr4_a[3]
set_location_assignment PIN_CR27 -to ddr4_a[4]
set_location_assignment PIN_CT28 -to ddr4_a[5]
set_location_assignment PIN_CN27 -to ddr4_a[6]
set_location_assignment PIN_CM28 -to ddr4_a[7]
set_location_assignment PIN_CR25 -to ddr4_a[8]
set_location_assignment PIN_CT26 -to ddr4_a[9]
set_location_assignment PIN_CN25 -to ddr4_a[10]
set_location_assignment PIN_CM26 -to ddr4_a[11]
set_location_assignment PIN_CF24 -to ddr4_a[12]
set_location_assignment PIN_CE21 -to ddr4_a[13]
set_location_assignment PIN_CF22 -to ddr4_a[14]
set_location_assignment PIN_CC21 -to ddr4_a[15]
set_location_assignment PIN_CB22 -to ddr4_a[16]
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_a[*]

# DDR4 Bank Address
set_location_assignment PIN_CB20 -to ddr4_ba[0]
set_location_assignment PIN_CE19 -to ddr4_ba[1]
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_ba[*]

# DDR4 Bank Group
set_location_assignment PIN_CF20 -to ddr4_bg[0]
set_location_assignment PIN_CG27 -to ddr4_bg[1]
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_bg[*]

# DDR4 Control
set_location_assignment PIN_CG29 -to ddr4_cke
set_location_assignment PIN_CG25 -to ddr4_cs_n
set_location_assignment PIN_CL27 -to ddr4_odt
set_location_assignment PIN_CH28 -to ddr4_reset_n
set_location_assignment PIN_CH26 -to ddr4_act_n
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_cke
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_cs_n
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_odt
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_act_n

# DDR4 Parity & Alert
set_location_assignment PIN_CK30 -to ddr4_par
set_location_assignment PIN_CC19 -to ddr4_alert_n
set_instance_assignment -name IO_STANDARD "SSTL-12" -to ddr4_par

# DDR4 PLL Reference Clock
set_location_assignment PIN_CC23 -to ddr4_pll_ref_clk
set_instance_assignment -name IO_STANDARD "TRUE DIFFERENTIAL SIGNALING" -to ddr4_pll_ref_clk

# DDR4 On-Chip Termination Reference
set_location_assignment PIN_CE23 -to ddr4_oct_rzqin

# DDR4 DBI (Data Bus Inversion) — 8 byte lanes
set_location_assignment PIN_CU15 -to ddr4_dbi_n[0]
set_location_assignment PIN_CU27 -to ddr4_dbi_n[1]
set_location_assignment PIN_CN21 -to ddr4_dbi_n[2]
set_location_assignment PIN_CU21 -to ddr4_dbi_n[3]
set_location_assignment PIN_CN1  -to ddr4_dbi_n[4]
set_location_assignment PIN_CU9  -to ddr4_dbi_n[5]
set_location_assignment PIN_CN9  -to ddr4_dbi_n[6]
set_location_assignment PIN_CN15 -to ddr4_dbi_n[7]
set_instance_assignment -name IO_STANDARD "1.2-V POD" -to ddr4_dbi_n[*]

# DDR4 DQ[63:0] — all 64 data pins explicitly assigned from IA-780i reference
set_location_assignment PIN_CU17 -to ddr4_dq[0]
set_location_assignment PIN_DA17 -to ddr4_dq[1]
set_location_assignment PIN_CU13 -to ddr4_dq[2]
set_location_assignment PIN_DA13 -to ddr4_dq[3]
set_location_assignment PIN_CY18 -to ddr4_dq[4]
set_location_assignment PIN_CV18 -to ddr4_dq[5]
set_location_assignment PIN_CV14 -to ddr4_dq[6]
set_location_assignment PIN_CY14 -to ddr4_dq[7]
set_location_assignment PIN_DA29 -to ddr4_dq[8]
set_location_assignment PIN_CU29 -to ddr4_dq[9]
set_location_assignment PIN_CU25 -to ddr4_dq[10]
set_location_assignment PIN_DA25 -to ddr4_dq[11]
set_location_assignment PIN_CY30 -to ddr4_dq[12]
set_location_assignment PIN_CV30 -to ddr4_dq[13]
set_location_assignment PIN_CY26 -to ddr4_dq[14]
set_location_assignment PIN_CV26 -to ddr4_dq[15]
set_location_assignment PIN_CR23 -to ddr4_dq[16]
set_location_assignment PIN_CN23 -to ddr4_dq[17]
set_location_assignment PIN_CN19 -to ddr4_dq[18]
set_location_assignment PIN_CR19 -to ddr4_dq[19]
set_location_assignment PIN_CT24 -to ddr4_dq[20]
set_location_assignment PIN_CM24 -to ddr4_dq[21]
set_location_assignment PIN_CM20 -to ddr4_dq[22]
set_location_assignment PIN_CT20 -to ddr4_dq[23]
set_location_assignment PIN_DA23 -to ddr4_dq[24]
set_location_assignment PIN_CU23 -to ddr4_dq[25]
set_location_assignment PIN_CU19 -to ddr4_dq[26]
set_location_assignment PIN_CV20 -to ddr4_dq[27]
set_location_assignment PIN_CY24 -to ddr4_dq[28]
set_location_assignment PIN_CV24 -to ddr4_dq[29]
set_location_assignment PIN_CY20 -to ddr4_dq[30]
set_location_assignment PIN_DA19 -to ddr4_dq[31]
set_location_assignment PIN_CT2  -to ddr4_dq[32]
set_location_assignment PIN_CR5  -to ddr4_dq[33]
set_location_assignment PIN_CT6  -to ddr4_dq[34]
set_location_assignment PIN_CM4  -to ddr4_dq[35]
set_location_assignment PIN_CR1  -to ddr4_dq[36]
set_location_assignment PIN_CN5  -to ddr4_dq[37]
set_location_assignment PIN_CM6  -to ddr4_dq[38]
set_location_assignment PIN_CN3  -to ddr4_dq[39]
set_location_assignment PIN_CV8  -to ddr4_dq[40]
set_location_assignment PIN_CV12 -to ddr4_dq[41]
set_location_assignment PIN_DA7  -to ddr4_dq[42]
set_location_assignment PIN_CU11 -to ddr4_dq[43]
set_location_assignment PIN_CY8  -to ddr4_dq[44]
set_location_assignment PIN_CY12 -to ddr4_dq[45]
set_location_assignment PIN_CU7  -to ddr4_dq[46]
set_location_assignment PIN_DA11 -to ddr4_dq[47]
set_location_assignment PIN_CN7  -to ddr4_dq[48]
set_location_assignment PIN_CM8  -to ddr4_dq[49]
set_location_assignment PIN_CT12 -to ddr4_dq[50]
set_location_assignment PIN_CM12 -to ddr4_dq[51]
set_location_assignment PIN_CR7  -to ddr4_dq[52]
set_location_assignment PIN_CT8  -to ddr4_dq[53]
set_location_assignment PIN_CR11 -to ddr4_dq[54]
set_location_assignment PIN_CN11 -to ddr4_dq[55]
set_location_assignment PIN_CT14 -to ddr4_dq[56]
set_location_assignment PIN_CM14 -to ddr4_dq[57]
set_location_assignment PIN_CT18 -to ddr4_dq[58]
set_location_assignment PIN_CM18 -to ddr4_dq[59]
set_location_assignment PIN_CN13 -to ddr4_dq[60]
set_location_assignment PIN_CR13 -to ddr4_dq[61]
set_location_assignment PIN_CR17 -to ddr4_dq[62]
set_location_assignment PIN_CN17 -to ddr4_dq[63]
set_instance_assignment -name IO_STANDARD "1.2-V POD" -to ddr4_dq[*]

# DDR4 DQS[7:0] — 8 differential strobe pairs
set_location_assignment PIN_DA15 -to ddr4_dqs[0]
set_location_assignment PIN_DA27 -to ddr4_dqs[1]
set_location_assignment PIN_CR21 -to ddr4_dqs[2]
set_location_assignment PIN_DA21 -to ddr4_dqs[3]
set_location_assignment PIN_CR3  -to ddr4_dqs[4]
set_location_assignment PIN_DA9  -to ddr4_dqs[5]
set_location_assignment PIN_CR9  -to ddr4_dqs[6]
set_location_assignment PIN_CR15 -to ddr4_dqs[7]
set_instance_assignment -name IO_STANDARD "DIFFERENTIAL 1.2-V POD" -to ddr4_dqs[*]

# DDR4 DQS_n[7:0]
set_location_assignment PIN_CY16 -to ddr4_dqs_n[0]
set_location_assignment PIN_CY28 -to ddr4_dqs_n[1]
set_location_assignment PIN_CT22 -to ddr4_dqs_n[2]
set_location_assignment PIN_CY22 -to ddr4_dqs_n[3]
set_location_assignment PIN_CT4  -to ddr4_dqs_n[4]
set_location_assignment PIN_CY10 -to ddr4_dqs_n[5]
set_location_assignment PIN_CT10 -to ddr4_dqs_n[6]
set_location_assignment PIN_CT16 -to ddr4_dqs_n[7]
set_instance_assignment -name IO_STANDARD "DIFFERENTIAL 1.2-V POD" -to ddr4_dqs_n[*]

# =============================================================================
# Virtual Pins - ports without board connections
# =============================================================================
set_instance_assignment -name VIRTUAL_PIN ON -to sys_resetn
set_instance_assignment -name VIRTUAL_PIN ON -to u2ip_*
set_instance_assignment -name VIRTUAL_PIN ON -to jtag_*
set_instance_assignment -name VIRTUAL_PIN ON -to uart_*
set_instance_assignment -name VIRTUAL_PIN ON -to tee_*
set_instance_assignment -name VIRTUAL_PIN ON -to heartbeat[*]
set_instance_assignment -name VIRTUAL_PIN ON -to rocket_active
set_instance_assignment -name VIRTUAL_PIN ON -to debug_dmactive
set_instance_assignment -name VIRTUAL_PIN ON -to crypto_*
set_instance_assignment -name VIRTUAL_PIN ON -to pll_lock_o
set_instance_assignment -name VIRTUAL_PIN ON -to cxl_warm_rst_n
set_instance_assignment -name VIRTUAL_PIN ON -to cxl_cold_rst_n
