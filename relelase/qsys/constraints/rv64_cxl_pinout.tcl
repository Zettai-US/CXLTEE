# rv64_cxl_pinout.tcl - Pin assignments for rv64_cxl_fpga_top on IA-780i
# Adapted from reference ia780i_pinout.tcl (DDR4 removed, PERST renamed)

# =============================================================================
# Device Configuration
# =============================================================================
set_global_assignment -name DEVICE AGIB023R18A1E1V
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
# DDR4 Interface - Bank 2F/2C (IA-780i P0 SODIMM)
# Address and control pins from board reference. DQ/DQS pins are assigned
# by the EMIF IP based on I/O bank selection in Platform Designer.
# =============================================================================

# DDR4 Clock
set_location_assignment PIN_CL25 -to ddr4_ck_p
set_location_assignment PIN_CK26 -to ddr4_ck_n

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

# DDR4 Bank Address
set_location_assignment PIN_CB20 -to ddr4_ba[0]
set_location_assignment PIN_CE19 -to ddr4_ba[1]

# DDR4 Bank Group
set_location_assignment PIN_CF20 -to ddr4_bg[0]
set_location_assignment PIN_CG27 -to ddr4_bg[1]

# DDR4 Control
set_location_assignment PIN_CG29 -to ddr4_cke
set_location_assignment PIN_CG25 -to ddr4_cs_n
set_location_assignment PIN_CL27 -to ddr4_odt
set_location_assignment PIN_CH28 -to ddr4_reset_n
set_location_assignment PIN_CH26 -to ddr4_act_n

# NOTE: DDR4 DQ[63:0], DQS[7:0], DM[7:0] pin assignments are generated
# by the EMIF IP in Platform Designer based on I/O bank 2F/2C selection.
# Complete DQ pinout requires BittWare HRG or EMIF IP auto-assignment.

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
