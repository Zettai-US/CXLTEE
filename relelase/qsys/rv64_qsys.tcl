package require -exact qsys 24.1

# create the system "rv64_qsys"
proc do_create_rv64_qsys {} {
	# create the system
	create_system rv64_qsys
	set_project_property BOARD {default}
	set_project_property DEVICE {AGIB027R29A1E2VR3}
	set_project_property DEVICE_FAMILY {Agilex 7}
	set_project_property HIDE_FROM_IP_CATALOG {false}
	set_use_testbench_naming_pattern 0 {}

	# add HDL parameters

	# add the components
	add_component axi_bridge_0 ip/rv64_qsys/rv64_qsys_axi_bridge_0.ip altera_axi_bridge axi_bridge_0 19.4.0
	load_component axi_bridge_0
	set_component_parameter_value ACE_LITE_SUPPORT {0}
	set_component_parameter_value ADDR_WIDTH {35}
	set_component_parameter_value AXI_VERSION {AXI4}
	set_component_parameter_value BACKPRESSURE_DURING_RESET {0}
	set_component_parameter_value COMBINED_ACCEPTANCE_CAPABILITY {16}
	set_component_parameter_value COMBINED_ISSUING_CAPABILITY {16}
	set_component_parameter_value DATA_WIDTH {512}
	set_component_parameter_value ENABLE_CONCURRENT_SUBORDINATE_ACCESS {0}
	set_component_parameter_value ENABLE_OOO {0}
	set_component_parameter_value M0_ID_WIDTH {12}
	set_component_parameter_value NO_REPEATED_IDS_BETWEEN_SUBORDINATES {0}
	set_component_parameter_value READ_ACCEPTANCE_CAPABILITY {16}
	set_component_parameter_value READ_ADDR_USER_WIDTH {1}
	set_component_parameter_value READ_DATA_REORDERING_DEPTH {1}
	set_component_parameter_value READ_DATA_USER_WIDTH {1}
	set_component_parameter_value READ_ISSUING_CAPABILITY {16}
	set_component_parameter_value S0_ID_WIDTH {12}
	set_component_parameter_value SYNC_RESET {1}
	set_component_parameter_value USE_M0_ARBURST {1}
	set_component_parameter_value USE_M0_ARCACHE {0}
	set_component_parameter_value USE_M0_ARID {1}
	set_component_parameter_value USE_M0_ARLEN {1}
	set_component_parameter_value USE_M0_ARLOCK {0}
	set_component_parameter_value USE_M0_ARQOS {0}
	set_component_parameter_value USE_M0_ARREGION {0}
	set_component_parameter_value USE_M0_ARSIZE {1}
	set_component_parameter_value USE_M0_ARUSER {0}
	set_component_parameter_value USE_M0_AWBURST {1}
	set_component_parameter_value USE_M0_AWCACHE {0}
	set_component_parameter_value USE_M0_AWID {1}
	set_component_parameter_value USE_M0_AWLEN {1}
	set_component_parameter_value USE_M0_AWLOCK {0}
	set_component_parameter_value USE_M0_AWQOS {0}
	set_component_parameter_value USE_M0_AWREGION {0}
	set_component_parameter_value USE_M0_AWSIZE {1}
	set_component_parameter_value USE_M0_AWUSER {0}
	set_component_parameter_value USE_M0_BID {1}
	set_component_parameter_value USE_M0_BRESP {1}
	set_component_parameter_value USE_M0_BUSER {0}
	set_component_parameter_value USE_M0_RID {1}
	set_component_parameter_value USE_M0_RLAST {1}
	set_component_parameter_value USE_M0_RRESP {1}
	set_component_parameter_value USE_M0_RUSER {0}
	set_component_parameter_value USE_M0_WSTRB {1}
	set_component_parameter_value USE_M0_WUSER {0}
	set_component_parameter_value USE_PIPELINE {1}
	set_component_parameter_value USE_S0_ARCACHE {0}
	set_component_parameter_value USE_S0_ARLOCK {0}
	set_component_parameter_value USE_S0_ARPROT {0}
	set_component_parameter_value USE_S0_ARQOS {0}
	set_component_parameter_value USE_S0_ARREGION {0}
	set_component_parameter_value USE_S0_ARUSER {0}
	set_component_parameter_value USE_S0_AWCACHE {0}
	set_component_parameter_value USE_S0_AWLOCK {0}
	set_component_parameter_value USE_S0_AWPROT {0}
	set_component_parameter_value USE_S0_AWQOS {0}
	set_component_parameter_value USE_S0_AWREGION {0}
	set_component_parameter_value USE_S0_AWUSER {0}
	set_component_parameter_value USE_S0_BRESP {1}
	set_component_parameter_value USE_S0_BUSER {0}
	set_component_parameter_value USE_S0_RRESP {1}
	set_component_parameter_value USE_S0_RUSER {0}
	set_component_parameter_value USE_S0_WLAST {1}
	set_component_parameter_value USE_S0_WUSER {0}
	set_component_parameter_value WRITE_ACCEPTANCE_CAPABILITY {16}
	set_component_parameter_value WRITE_ADDR_USER_WIDTH {1}
	set_component_parameter_value WRITE_DATA_USER_WIDTH {1}
	set_component_parameter_value WRITE_ISSUING_CAPABILITY {16}
	set_component_parameter_value WRITE_RESP_USER_WIDTH {1}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation axi_bridge_0
	remove_instantiation_interfaces_and_ports
	set_instantiation_assignment_value embeddedsw.dts.compatible {simple-bus}
	set_instantiation_assignment_value embeddedsw.dts.group {bridge}
	set_instantiation_assignment_value embeddedsw.dts.name {bridge}
	set_instantiation_assignment_value embeddedsw.dts.vendor {altr}
	add_instantiation_interface clk clock INPUT
	set_instantiation_interface_parameter_value clk clockRate {0}
	set_instantiation_interface_parameter_value clk externallyDriven {false}
	set_instantiation_interface_parameter_value clk ptfSchematicName {}
	add_instantiation_interface_port clk aclk clk 1 STD_LOGIC Input
	add_instantiation_interface clk_reset reset INPUT
	set_instantiation_interface_parameter_value clk_reset associatedClock {clk}
	set_instantiation_interface_parameter_value clk_reset synchronousEdges {BOTH}
	add_instantiation_interface_port clk_reset aresetn reset_n 1 STD_LOGIC Input
	add_instantiation_interface s0 axi4 INPUT
	set_instantiation_interface_parameter_value s0 associatedClock {clk}
	set_instantiation_interface_parameter_value s0 associatedReset {clk_reset}
	set_instantiation_interface_parameter_value s0 bridgesToMaster {m0}
	set_instantiation_interface_parameter_value s0 combinedAcceptanceCapability {16}
	set_instantiation_interface_parameter_value s0 dfhFeatureGuid {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureId {35}
	set_instantiation_interface_parameter_value s0 dfhFeatureMajorVersion {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureMinorVersion {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureType {3}
	set_instantiation_interface_parameter_value s0 dfhGroupId {0}
	set_instantiation_interface_parameter_value s0 dfhParameterData {}
	set_instantiation_interface_parameter_value s0 dfhParameterDataLength {}
	set_instantiation_interface_parameter_value s0 dfhParameterId {}
	set_instantiation_interface_parameter_value s0 dfhParameterName {}
	set_instantiation_interface_parameter_value s0 dfhParameterVersion {}
	set_instantiation_interface_parameter_value s0 maximumOutstandingReads {1}
	set_instantiation_interface_parameter_value s0 maximumOutstandingTransactions {1}
	set_instantiation_interface_parameter_value s0 maximumOutstandingWrites {1}
	set_instantiation_interface_parameter_value s0 poison {false}
	set_instantiation_interface_parameter_value s0 readAcceptanceCapability {16}
	set_instantiation_interface_parameter_value s0 readDataReorderingDepth {1}
	set_instantiation_interface_parameter_value s0 traceSignals {false}
	set_instantiation_interface_parameter_value s0 trustzoneAware {true}
	set_instantiation_interface_parameter_value s0 uniqueIdSupport {false}
	set_instantiation_interface_parameter_value s0 wakeupSignals {false}
	set_instantiation_interface_parameter_value s0 writeAcceptanceCapability {16}
	set_instantiation_interface_sysinfo_parameter_value s0 address_map {}
	set_instantiation_interface_sysinfo_parameter_value s0 address_width {}
	set_instantiation_interface_sysinfo_parameter_value s0 max_slave_data_width {}
	add_instantiation_interface_port s0 s0_awid awid 12 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_awaddr awaddr 35 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_awlen awlen 8 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_awsize awsize 3 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_awburst awburst 2 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_awvalid awvalid 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_awready awready 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_wdata wdata 512 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_wstrb wstrb 64 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_wlast wlast 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_wvalid wvalid 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_wready wready 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_bid bid 12 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_bresp bresp 2 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_bvalid bvalid 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_bready bready 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_arid arid 12 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_araddr araddr 35 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_arlen arlen 8 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_arsize arsize 3 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_arburst arburst 2 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_arvalid arvalid 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_arready arready 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_rid rid 12 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_rdata rdata 512 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_rresp rresp 2 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_rlast rlast 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_rvalid rvalid 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_rready rready 1 STD_LOGIC Input
	add_instantiation_interface m0 axi4 OUTPUT
	set_instantiation_interface_parameter_value m0 associatedClock {clk}
	set_instantiation_interface_parameter_value m0 associatedReset {clk_reset}
	set_instantiation_interface_parameter_value m0 combinedIssuingCapability {16}
	set_instantiation_interface_parameter_value m0 issuesFIXEDBursts {true}
	set_instantiation_interface_parameter_value m0 issuesINCRBursts {true}
	set_instantiation_interface_parameter_value m0 issuesWRAPBursts {true}
	set_instantiation_interface_parameter_value m0 maximumOutstandingReads {1}
	set_instantiation_interface_parameter_value m0 maximumOutstandingTransactions {1}
	set_instantiation_interface_parameter_value m0 maximumOutstandingWrites {1}
	set_instantiation_interface_parameter_value m0 poison {false}
	set_instantiation_interface_parameter_value m0 readIssuingCapability {16}
	set_instantiation_interface_parameter_value m0 traceSignals {false}
	set_instantiation_interface_parameter_value m0 trustzoneAware {true}
	set_instantiation_interface_parameter_value m0 uniqueIdSupport {false}
	set_instantiation_interface_parameter_value m0 wakeupSignals {false}
	set_instantiation_interface_parameter_value m0 writeIssuingCapability {16}
	add_instantiation_interface_port m0 m0_awid awid 12 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_awaddr awaddr 35 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_awlen awlen 8 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_awsize awsize 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_awburst awburst 2 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_awprot awprot 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_awvalid awvalid 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_awready awready 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_wdata wdata 512 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_wstrb wstrb 64 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_wlast wlast 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_wvalid wvalid 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_wready wready 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_bid bid 12 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_bresp bresp 2 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_bvalid bvalid 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_bready bready 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_arid arid 12 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_araddr araddr 35 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_arlen arlen 8 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_arsize arsize 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_arburst arburst 2 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_arprot arprot 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_arvalid arvalid 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_arready arready 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_rid rid 12 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_rdata rdata 512 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_rresp rresp 2 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_rlast rlast 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_rvalid rvalid 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_rready rready 1 STD_LOGIC Output
	save_instantiation
	add_component clock_bridge_0 ip/rv64_qsys/rv64_qsys_clock_bridge_0.ip altera_clock_bridge clock_bridge_0 19.2.0
	load_component clock_bridge_0
	set_component_parameter_value EXPLICIT_CLOCK_RATE {100000000.0}
	set_component_parameter_value NUM_CLOCK_OUTPUTS {1}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation clock_bridge_0
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface in_clk clock INPUT
	set_instantiation_interface_parameter_value in_clk clockRate {0}
	set_instantiation_interface_parameter_value in_clk externallyDriven {false}
	set_instantiation_interface_parameter_value in_clk ptfSchematicName {}
	add_instantiation_interface_port in_clk in_clk clk 1 STD_LOGIC Input
	add_instantiation_interface out_clk clock OUTPUT
	set_instantiation_interface_parameter_value out_clk associatedDirectClock {in_clk}
	set_instantiation_interface_parameter_value out_clk clockRate {100000000}
	set_instantiation_interface_parameter_value out_clk clockRateKnown {true}
	set_instantiation_interface_parameter_value out_clk externallyDriven {false}
	set_instantiation_interface_parameter_value out_clk ptfSchematicName {}
	set_instantiation_interface_sysinfo_parameter_value out_clk clock_rate {100000000}
	add_instantiation_interface_port out_clk out_clk clk 1 STD_LOGIC Output
	save_instantiation
	add_component clock_bridge_1 ip/rv64_qsys/rv64_qsys_clock_bridge_1.ip altera_clock_bridge clock_bridge_1 19.2.0
	load_component clock_bridge_1
	set_component_parameter_value EXPLICIT_CLOCK_RATE {125000000.0}
	set_component_parameter_value NUM_CLOCK_OUTPUTS {1}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation clock_bridge_1
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface in_clk clock INPUT
	set_instantiation_interface_parameter_value in_clk clockRate {0}
	set_instantiation_interface_parameter_value in_clk externallyDriven {false}
	set_instantiation_interface_parameter_value in_clk ptfSchematicName {}
	add_instantiation_interface_port in_clk in_clk clk 1 STD_LOGIC Input
	add_instantiation_interface out_clk clock OUTPUT
	set_instantiation_interface_parameter_value out_clk associatedDirectClock {in_clk}
	set_instantiation_interface_parameter_value out_clk clockRate {125000000}
	set_instantiation_interface_parameter_value out_clk clockRateKnown {true}
	set_instantiation_interface_parameter_value out_clk externallyDriven {false}
	set_instantiation_interface_parameter_value out_clk ptfSchematicName {}
	set_instantiation_interface_sysinfo_parameter_value out_clk clock_rate {125000000}
	add_instantiation_interface_port out_clk out_clk clk 1 STD_LOGIC Output
	save_instantiation
	add_component clock_in ip/rv64_qsys/rv64_qsys_clock_in.ip altera_clock_bridge clock_in 19.2.0
	load_component clock_in
	set_component_parameter_value EXPLICIT_CLOCK_RATE {250000000.0}
	set_component_parameter_value NUM_CLOCK_OUTPUTS {1}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation clock_in
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface in_clk clock INPUT
	set_instantiation_interface_parameter_value in_clk clockRate {0}
	set_instantiation_interface_parameter_value in_clk externallyDriven {false}
	set_instantiation_interface_parameter_value in_clk ptfSchematicName {}
	add_instantiation_interface_port in_clk in_clk clk 1 STD_LOGIC Input
	add_instantiation_interface out_clk clock OUTPUT
	set_instantiation_interface_parameter_value out_clk associatedDirectClock {in_clk}
	set_instantiation_interface_parameter_value out_clk clockRate {250000000}
	set_instantiation_interface_parameter_value out_clk clockRateKnown {true}
	set_instantiation_interface_parameter_value out_clk externallyDriven {false}
	set_instantiation_interface_parameter_value out_clk ptfSchematicName {}
	set_instantiation_interface_sysinfo_parameter_value out_clk clock_rate {250000000}
	add_instantiation_interface_port out_clk out_clk clk 1 STD_LOGIC Output
	save_instantiation
	add_component iopll_0 ip/rv64_qsys/rv64_qsys_iopll_0.ip altera_iopll iopll_0 19.3.1
	load_component iopll_0
	set_component_parameter_value gui_active_clk {0}
	set_component_parameter_value gui_c_cnt_in_src0 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src1 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src2 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src3 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src4 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src5 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src6 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src7 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_c_cnt_in_src8 {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_cal_code_hex_file {iossm.hex}
	set_component_parameter_value gui_cal_converge {0}
	set_component_parameter_value gui_cal_error {cal_clean}
	set_component_parameter_value gui_cascade_counter0 {0}
	set_component_parameter_value gui_cascade_counter1 {0}
	set_component_parameter_value gui_cascade_counter10 {0}
	set_component_parameter_value gui_cascade_counter11 {0}
	set_component_parameter_value gui_cascade_counter12 {0}
	set_component_parameter_value gui_cascade_counter13 {0}
	set_component_parameter_value gui_cascade_counter14 {0}
	set_component_parameter_value gui_cascade_counter15 {0}
	set_component_parameter_value gui_cascade_counter16 {0}
	set_component_parameter_value gui_cascade_counter17 {0}
	set_component_parameter_value gui_cascade_counter2 {0}
	set_component_parameter_value gui_cascade_counter3 {0}
	set_component_parameter_value gui_cascade_counter4 {0}
	set_component_parameter_value gui_cascade_counter5 {0}
	set_component_parameter_value gui_cascade_counter6 {0}
	set_component_parameter_value gui_cascade_counter7 {0}
	set_component_parameter_value gui_cascade_counter8 {0}
	set_component_parameter_value gui_cascade_counter9 {0}
	set_component_parameter_value gui_cascade_outclk_index {0}
	set_component_parameter_value gui_clk_bad {0}
	set_component_parameter_value gui_clock_name_global {0}
	set_component_parameter_value gui_clock_name_string0 {outclk0}
	set_component_parameter_value gui_clock_name_string1 {outclk1}
	set_component_parameter_value gui_clock_name_string10 {outclk10}
	set_component_parameter_value gui_clock_name_string11 {outclk11}
	set_component_parameter_value gui_clock_name_string12 {outclk12}
	set_component_parameter_value gui_clock_name_string13 {outclk13}
	set_component_parameter_value gui_clock_name_string14 {outclk14}
	set_component_parameter_value gui_clock_name_string15 {outclk15}
	set_component_parameter_value gui_clock_name_string16 {outclk16}
	set_component_parameter_value gui_clock_name_string17 {outclk17}
	set_component_parameter_value gui_clock_name_string2 {outclk2}
	set_component_parameter_value gui_clock_name_string3 {outclk3}
	set_component_parameter_value gui_clock_name_string4 {outclk4}
	set_component_parameter_value gui_clock_name_string5 {outclk5}
	set_component_parameter_value gui_clock_name_string6 {outclk6}
	set_component_parameter_value gui_clock_name_string7 {outclk7}
	set_component_parameter_value gui_clock_name_string8 {outclk8}
	set_component_parameter_value gui_clock_name_string9 {outclk9}
	set_component_parameter_value gui_clock_to_compensate {0}
	set_component_parameter_value gui_debug_mode {0}
	set_component_parameter_value gui_divide_factor_c0 {6}
	set_component_parameter_value gui_divide_factor_c1 {6}
	set_component_parameter_value gui_divide_factor_c10 {6}
	set_component_parameter_value gui_divide_factor_c11 {6}
	set_component_parameter_value gui_divide_factor_c12 {6}
	set_component_parameter_value gui_divide_factor_c13 {6}
	set_component_parameter_value gui_divide_factor_c14 {6}
	set_component_parameter_value gui_divide_factor_c15 {6}
	set_component_parameter_value gui_divide_factor_c16 {6}
	set_component_parameter_value gui_divide_factor_c17 {6}
	set_component_parameter_value gui_divide_factor_c2 {6}
	set_component_parameter_value gui_divide_factor_c3 {6}
	set_component_parameter_value gui_divide_factor_c4 {6}
	set_component_parameter_value gui_divide_factor_c5 {6}
	set_component_parameter_value gui_divide_factor_c6 {6}
	set_component_parameter_value gui_divide_factor_c7 {6}
	set_component_parameter_value gui_divide_factor_c8 {6}
	set_component_parameter_value gui_divide_factor_c9 {6}
	set_component_parameter_value gui_divide_factor_n {1}
	set_component_parameter_value gui_dps_cntr {C0}
	set_component_parameter_value gui_dps_dir {Positive}
	set_component_parameter_value gui_dps_num {1}
	set_component_parameter_value gui_dsm_out_sel {1st_order}
	set_component_parameter_value gui_duty_cycle0 {50.0}
	set_component_parameter_value gui_duty_cycle1 {50.0}
	set_component_parameter_value gui_duty_cycle10 {50.0}
	set_component_parameter_value gui_duty_cycle11 {50.0}
	set_component_parameter_value gui_duty_cycle12 {50.0}
	set_component_parameter_value gui_duty_cycle13 {50.0}
	set_component_parameter_value gui_duty_cycle14 {50.0}
	set_component_parameter_value gui_duty_cycle15 {50.0}
	set_component_parameter_value gui_duty_cycle16 {50.0}
	set_component_parameter_value gui_duty_cycle17 {50.0}
	set_component_parameter_value gui_duty_cycle2 {50.0}
	set_component_parameter_value gui_duty_cycle3 {50.0}
	set_component_parameter_value gui_duty_cycle4 {50.0}
	set_component_parameter_value gui_duty_cycle5 {50.0}
	set_component_parameter_value gui_duty_cycle6 {50.0}
	set_component_parameter_value gui_duty_cycle7 {50.0}
	set_component_parameter_value gui_duty_cycle8 {50.0}
	set_component_parameter_value gui_duty_cycle9 {50.0}
	set_component_parameter_value gui_en_adv_params {0}
	set_component_parameter_value gui_en_dps_ports {0}
	set_component_parameter_value gui_en_extclkout_ports {0}
	set_component_parameter_value gui_en_iossm_reconf {0}
	set_component_parameter_value gui_en_lvds_ports {Disabled}
	set_component_parameter_value gui_en_periphery_ports {0}
	set_component_parameter_value gui_en_phout_ports {0}
	set_component_parameter_value gui_en_reconf {0}
	set_component_parameter_value gui_enable_cascade_in {0}
	set_component_parameter_value gui_enable_cascade_out {0}
	set_component_parameter_value gui_enable_mif_dps {0}
	set_component_parameter_value gui_enable_output_counter_cascading {0}
	set_component_parameter_value gui_enable_permit_cal {0}
	set_component_parameter_value gui_enable_upstream_out_clk {0}
	set_component_parameter_value gui_existing_mif_file_path {~/pll.mif}
	set_component_parameter_value gui_extclkout_0_source {C0}
	set_component_parameter_value gui_extclkout_1_source {C0}
	set_component_parameter_value gui_extclkout_source {C0}
	set_component_parameter_value gui_feedback_clock {Global Clock}
	set_component_parameter_value gui_fix_vco_frequency {0}
	set_component_parameter_value gui_fixed_vco_frequency {600.0}
	set_component_parameter_value gui_fixed_vco_frequency_ps {1667.0}
	set_component_parameter_value gui_frac_multiply_factor {1.0}
	set_component_parameter_value gui_fractional_cout {32}
	set_component_parameter_value gui_include_iossm {0}
	set_component_parameter_value gui_location_type {I/O Bank}
	set_component_parameter_value gui_lock_setting {Low Lock Time}
	set_component_parameter_value gui_mif_config_name {unnamed}
	set_component_parameter_value gui_mif_gen_options {Generate New MIF File}
	set_component_parameter_value gui_multiply_factor {6}
	set_component_parameter_value gui_new_mif_file_path {~/pll.mif}
	set_component_parameter_value gui_number_of_clocks {1}
	set_component_parameter_value gui_operation_mode {direct}
	set_component_parameter_value gui_output_clock_frequency0 {20.0}
	set_component_parameter_value gui_output_clock_frequency1 {100.0}
	set_component_parameter_value gui_output_clock_frequency10 {100.0}
	set_component_parameter_value gui_output_clock_frequency11 {100.0}
	set_component_parameter_value gui_output_clock_frequency12 {100.0}
	set_component_parameter_value gui_output_clock_frequency13 {100.0}
	set_component_parameter_value gui_output_clock_frequency14 {100.0}
	set_component_parameter_value gui_output_clock_frequency15 {100.0}
	set_component_parameter_value gui_output_clock_frequency16 {100.0}
	set_component_parameter_value gui_output_clock_frequency17 {100.0}
	set_component_parameter_value gui_output_clock_frequency2 {100.0}
	set_component_parameter_value gui_output_clock_frequency3 {100.0}
	set_component_parameter_value gui_output_clock_frequency4 {100.0}
	set_component_parameter_value gui_output_clock_frequency5 {100.0}
	set_component_parameter_value gui_output_clock_frequency6 {100.0}
	set_component_parameter_value gui_output_clock_frequency7 {100.0}
	set_component_parameter_value gui_output_clock_frequency8 {100.0}
	set_component_parameter_value gui_output_clock_frequency9 {100.0}
	set_component_parameter_value gui_output_clock_frequency_ps0 {50000.0}
	set_component_parameter_value gui_output_clock_frequency_ps1 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps10 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps11 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps12 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps13 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps14 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps15 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps16 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps17 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps2 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps3 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps4 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps5 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps6 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps7 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps8 {10000.0}
	set_component_parameter_value gui_output_clock_frequency_ps9 {10000.0}
	set_component_parameter_value gui_parameter_table_hex_file {seq_params_sim.hex}
	set_component_parameter_value gui_phase_shift0 {0.0}
	set_component_parameter_value gui_phase_shift1 {0.0}
	set_component_parameter_value gui_phase_shift10 {0.0}
	set_component_parameter_value gui_phase_shift11 {0.0}
	set_component_parameter_value gui_phase_shift12 {0.0}
	set_component_parameter_value gui_phase_shift13 {0.0}
	set_component_parameter_value gui_phase_shift14 {0.0}
	set_component_parameter_value gui_phase_shift15 {0.0}
	set_component_parameter_value gui_phase_shift16 {0.0}
	set_component_parameter_value gui_phase_shift17 {0.0}
	set_component_parameter_value gui_phase_shift2 {0.0}
	set_component_parameter_value gui_phase_shift3 {0.0}
	set_component_parameter_value gui_phase_shift4 {0.0}
	set_component_parameter_value gui_phase_shift5 {0.0}
	set_component_parameter_value gui_phase_shift6 {0.0}
	set_component_parameter_value gui_phase_shift7 {0.0}
	set_component_parameter_value gui_phase_shift8 {0.0}
	set_component_parameter_value gui_phase_shift9 {0.0}
	set_component_parameter_value gui_phase_shift_deg0 {0.0}
	set_component_parameter_value gui_phase_shift_deg1 {0.0}
	set_component_parameter_value gui_phase_shift_deg10 {0.0}
	set_component_parameter_value gui_phase_shift_deg11 {0.0}
	set_component_parameter_value gui_phase_shift_deg12 {0.0}
	set_component_parameter_value gui_phase_shift_deg13 {0.0}
	set_component_parameter_value gui_phase_shift_deg14 {0.0}
	set_component_parameter_value gui_phase_shift_deg15 {0.0}
	set_component_parameter_value gui_phase_shift_deg16 {0.0}
	set_component_parameter_value gui_phase_shift_deg17 {0.0}
	set_component_parameter_value gui_phase_shift_deg2 {0.0}
	set_component_parameter_value gui_phase_shift_deg3 {0.0}
	set_component_parameter_value gui_phase_shift_deg4 {0.0}
	set_component_parameter_value gui_phase_shift_deg5 {0.0}
	set_component_parameter_value gui_phase_shift_deg6 {0.0}
	set_component_parameter_value gui_phase_shift_deg7 {0.0}
	set_component_parameter_value gui_phase_shift_deg8 {0.0}
	set_component_parameter_value gui_phase_shift_deg9 {0.0}
	set_component_parameter_value gui_phout_division {1}
	set_component_parameter_value gui_pll_auto_reset {0}
	set_component_parameter_value gui_pll_bandwidth_preset {Low}
	set_component_parameter_value gui_pll_cal_done {0}
	set_component_parameter_value gui_pll_cascading_mode {adjpllin}
	set_component_parameter_value gui_pll_freqcal_en {1}
	set_component_parameter_value gui_pll_freqcal_req_flag {1}
	set_component_parameter_value gui_pll_m_cnt_in_src {c_m_cnt_in_src_ph_mux_clk}
	set_component_parameter_value gui_pll_mode {Integer-N PLL}
	set_component_parameter_value gui_pll_tclk_mux_en {0}
	set_component_parameter_value gui_pll_tclk_sel {pll_tclk_m_src}
	set_component_parameter_value gui_pll_type {S10_Simple}
	set_component_parameter_value gui_pll_vco_freq_band_0 {pll_freq_clk0_band18}
	set_component_parameter_value gui_pll_vco_freq_band_1 {pll_freq_clk1_band18}
	set_component_parameter_value gui_prot_mode {UNUSED}
	set_component_parameter_value gui_ps_units0 {ps}
	set_component_parameter_value gui_ps_units1 {ps}
	set_component_parameter_value gui_ps_units10 {ps}
	set_component_parameter_value gui_ps_units11 {ps}
	set_component_parameter_value gui_ps_units12 {ps}
	set_component_parameter_value gui_ps_units13 {ps}
	set_component_parameter_value gui_ps_units14 {ps}
	set_component_parameter_value gui_ps_units15 {ps}
	set_component_parameter_value gui_ps_units16 {ps}
	set_component_parameter_value gui_ps_units17 {ps}
	set_component_parameter_value gui_ps_units2 {ps}
	set_component_parameter_value gui_ps_units3 {ps}
	set_component_parameter_value gui_ps_units4 {ps}
	set_component_parameter_value gui_ps_units5 {ps}
	set_component_parameter_value gui_ps_units6 {ps}
	set_component_parameter_value gui_ps_units7 {ps}
	set_component_parameter_value gui_ps_units8 {ps}
	set_component_parameter_value gui_ps_units9 {ps}
	set_component_parameter_value gui_refclk1_frequency {100.0}
	set_component_parameter_value gui_refclk_might_change {0}
	set_component_parameter_value gui_refclk_switch {0}
	set_component_parameter_value gui_reference_clock_frequency {100.0}
	set_component_parameter_value gui_reference_clock_frequency_ps {10000.0}
	set_component_parameter_value gui_simulation_type {0}
	set_component_parameter_value gui_skip_sdc_generation {0}
	set_component_parameter_value gui_switchover_delay {0}
	set_component_parameter_value gui_switchover_mode {Automatic Switchover}
	set_component_parameter_value gui_use_NDFB_modes {0}
	set_component_parameter_value gui_use_coreclk {1}
	set_component_parameter_value gui_use_locked {1}
	set_component_parameter_value gui_use_logical {0}
	set_component_parameter_value gui_user_base_address {0}
	set_component_parameter_value gui_usr_device_speed_grade {1}
	set_component_parameter_value gui_vco_frequency {600.0}
	set_component_parameter_value hp_qsys_scripting_mode {0}
	set_component_parameter_value system_info_device_iobank_rev {}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation iopll_0
	remove_instantiation_interfaces_and_ports
	set_instantiation_assignment_value embeddedsw.dts.compatible {altr,pll}
	set_instantiation_assignment_value embeddedsw.dts.group {clock}
	set_instantiation_assignment_value embeddedsw.dts.vendor {altr}
	add_instantiation_interface refclk clock INPUT
	set_instantiation_interface_parameter_value refclk clockRate {100000000}
	set_instantiation_interface_parameter_value refclk externallyDriven {false}
	set_instantiation_interface_parameter_value refclk ptfSchematicName {}
	set_instantiation_interface_assignment_value refclk ui.blockdiagram.direction {input}
	add_instantiation_interface_port refclk refclk clk 1 STD_LOGIC Input
	add_instantiation_interface locked conduit INPUT
	set_instantiation_interface_parameter_value locked associatedClock {}
	set_instantiation_interface_parameter_value locked associatedReset {}
	set_instantiation_interface_parameter_value locked prSafe {false}
	set_instantiation_interface_assignment_value locked ui.blockdiagram.direction {output}
	add_instantiation_interface_port locked locked export 1 STD_LOGIC Output
	add_instantiation_interface reset reset INPUT
	set_instantiation_interface_parameter_value reset associatedClock {}
	set_instantiation_interface_parameter_value reset synchronousEdges {NONE}
	set_instantiation_interface_assignment_value reset ui.blockdiagram.direction {input}
	add_instantiation_interface_port reset rst reset 1 STD_LOGIC Input
	add_instantiation_interface outclk0 clock OUTPUT
	set_instantiation_interface_parameter_value outclk0 associatedDirectClock {}
	set_instantiation_interface_parameter_value outclk0 clockRate {20000000}
	set_instantiation_interface_parameter_value outclk0 clockRateKnown {true}
	set_instantiation_interface_parameter_value outclk0 externallyDriven {false}
	set_instantiation_interface_parameter_value outclk0 ptfSchematicName {}
	set_instantiation_interface_assignment_value outclk0 ui.blockdiagram.direction {output}
	set_instantiation_interface_sysinfo_parameter_value outclk0 clock_rate {20000000}
	add_instantiation_interface_port outclk0 outclk_0 clk 1 STD_LOGIC Output
	save_instantiation
	add_component mm_bridge_0 ip/rv64_qsys/rv64_qsys_mm_bridge_0.ip altera_avalon_mm_bridge mm_bridge_0 20.1.0
	load_component mm_bridge_0
	set_component_parameter_value ADDRESS_UNITS {SYMBOLS}
	set_component_parameter_value ADDRESS_WIDTH {23}
	set_component_parameter_value DATA_WIDTH {64}
	set_component_parameter_value LINEWRAPBURSTS {0}
	set_component_parameter_value M0_WAITREQUEST_ALLOWANCE {0}
	set_component_parameter_value MAX_BURST_SIZE {1}
	set_component_parameter_value MAX_PENDING_RESPONSES {4}
	set_component_parameter_value MAX_PENDING_WRITES {0}
	set_component_parameter_value PIPELINE_COMMAND {1}
	set_component_parameter_value PIPELINE_RESPONSE {1}
	set_component_parameter_value S0_WAITREQUEST_ALLOWANCE {0}
	set_component_parameter_value SYMBOL_WIDTH {8}
	set_component_parameter_value SYNC_RESET {1}
	set_component_parameter_value USE_AUTO_ADDRESS_WIDTH {0}
	set_component_parameter_value USE_RESPONSE {0}
	set_component_parameter_value USE_WRITERESPONSE {0}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation mm_bridge_0
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface clk clock INPUT
	set_instantiation_interface_parameter_value clk clockRate {0}
	set_instantiation_interface_parameter_value clk externallyDriven {false}
	set_instantiation_interface_parameter_value clk ptfSchematicName {}
	add_instantiation_interface_port clk clk clk 1 STD_LOGIC Input
	add_instantiation_interface reset reset INPUT
	set_instantiation_interface_parameter_value reset associatedClock {clk}
	set_instantiation_interface_parameter_value reset synchronousEdges {BOTH}
	add_instantiation_interface_port reset reset reset 1 STD_LOGIC Input
	add_instantiation_interface s0 avalon INPUT
	set_instantiation_interface_parameter_value s0 addressAlignment {DYNAMIC}
	set_instantiation_interface_parameter_value s0 addressGroup {0}
	set_instantiation_interface_parameter_value s0 addressSpan {8388608}
	set_instantiation_interface_parameter_value s0 addressUnits {SYMBOLS}
	set_instantiation_interface_parameter_value s0 alwaysBurstMaxBurst {false}
	set_instantiation_interface_parameter_value s0 associatedClock {clk}
	set_instantiation_interface_parameter_value s0 associatedReset {reset}
	set_instantiation_interface_parameter_value s0 bitsPerSymbol {8}
	set_instantiation_interface_parameter_value s0 bridgedAddressOffset {0}
	set_instantiation_interface_parameter_value s0 bridgesToMaster {m0}
	set_instantiation_interface_parameter_value s0 burstOnBurstBoundariesOnly {false}
	set_instantiation_interface_parameter_value s0 burstcountUnits {WORDS}
	set_instantiation_interface_parameter_value s0 constantBurstBehavior {false}
	set_instantiation_interface_parameter_value s0 dfhFeatureGuid {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureId {35}
	set_instantiation_interface_parameter_value s0 dfhFeatureMajorVersion {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureMinorVersion {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureType {3}
	set_instantiation_interface_parameter_value s0 dfhGroupId {0}
	set_instantiation_interface_parameter_value s0 dfhParameterData {}
	set_instantiation_interface_parameter_value s0 dfhParameterDataLength {}
	set_instantiation_interface_parameter_value s0 dfhParameterId {}
	set_instantiation_interface_parameter_value s0 dfhParameterName {}
	set_instantiation_interface_parameter_value s0 dfhParameterVersion {}
	set_instantiation_interface_parameter_value s0 explicitAddressSpan {0}
	set_instantiation_interface_parameter_value s0 holdTime {0}
	set_instantiation_interface_parameter_value s0 interleaveBursts {false}
	set_instantiation_interface_parameter_value s0 isBigEndian {false}
	set_instantiation_interface_parameter_value s0 isFlash {false}
	set_instantiation_interface_parameter_value s0 isMemoryDevice {false}
	set_instantiation_interface_parameter_value s0 isNonVolatileStorage {false}
	set_instantiation_interface_parameter_value s0 linewrapBursts {false}
	set_instantiation_interface_parameter_value s0 maximumPendingReadTransactions {4}
	set_instantiation_interface_parameter_value s0 maximumPendingWriteTransactions {0}
	set_instantiation_interface_parameter_value s0 minimumReadLatency {1}
	set_instantiation_interface_parameter_value s0 minimumResponseLatency {1}
	set_instantiation_interface_parameter_value s0 minimumUninterruptedRunLength {1}
	set_instantiation_interface_parameter_value s0 prSafe {false}
	set_instantiation_interface_parameter_value s0 printableDevice {false}
	set_instantiation_interface_parameter_value s0 readLatency {0}
	set_instantiation_interface_parameter_value s0 readWaitStates {0}
	set_instantiation_interface_parameter_value s0 readWaitTime {0}
	set_instantiation_interface_parameter_value s0 registerIncomingSignals {false}
	set_instantiation_interface_parameter_value s0 registerOutgoingSignals {false}
	set_instantiation_interface_parameter_value s0 setupTime {0}
	set_instantiation_interface_parameter_value s0 timingUnits {Cycles}
	set_instantiation_interface_parameter_value s0 transparentBridge {false}
	set_instantiation_interface_parameter_value s0 waitrequestAllowance {0}
	set_instantiation_interface_parameter_value s0 wellBehavedWaitrequest {false}
	set_instantiation_interface_parameter_value s0 writeLatency {0}
	set_instantiation_interface_parameter_value s0 writeWaitStates {0}
	set_instantiation_interface_parameter_value s0 writeWaitTime {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isFlash {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isMemoryDevice {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isNonVolatileStorage {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isPrintableDevice {0}
	set_instantiation_interface_sysinfo_parameter_value s0 address_map {}
	set_instantiation_interface_sysinfo_parameter_value s0 address_width {}
	set_instantiation_interface_sysinfo_parameter_value s0 max_slave_data_width {}
	add_instantiation_interface_port s0 s0_waitrequest waitrequest 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_readdata readdata 64 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_readdatavalid readdatavalid 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_burstcount burstcount 1 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_writedata writedata 64 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_address address 23 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_write write 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_read read 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_byteenable byteenable 8 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_debugaccess debugaccess 1 STD_LOGIC Input
	add_instantiation_interface m0 avalon OUTPUT
	set_instantiation_interface_parameter_value m0 adaptsTo {}
	set_instantiation_interface_parameter_value m0 addressGroup {0}
	set_instantiation_interface_parameter_value m0 addressUnits {SYMBOLS}
	set_instantiation_interface_parameter_value m0 alwaysBurstMaxBurst {false}
	set_instantiation_interface_parameter_value m0 associatedClock {clk}
	set_instantiation_interface_parameter_value m0 associatedReset {reset}
	set_instantiation_interface_parameter_value m0 bitsPerSymbol {8}
	set_instantiation_interface_parameter_value m0 burstOnBurstBoundariesOnly {false}
	set_instantiation_interface_parameter_value m0 burstcountUnits {WORDS}
	set_instantiation_interface_parameter_value m0 constantBurstBehavior {false}
	set_instantiation_interface_parameter_value m0 dBSBigEndian {false}
	set_instantiation_interface_parameter_value m0 doStreamReads {false}
	set_instantiation_interface_parameter_value m0 doStreamWrites {false}
	set_instantiation_interface_parameter_value m0 holdTime {0}
	set_instantiation_interface_parameter_value m0 interleaveBursts {false}
	set_instantiation_interface_parameter_value m0 isAsynchronous {false}
	set_instantiation_interface_parameter_value m0 isBigEndian {false}
	set_instantiation_interface_parameter_value m0 isReadable {false}
	set_instantiation_interface_parameter_value m0 isWriteable {false}
	set_instantiation_interface_parameter_value m0 linewrapBursts {false}
	set_instantiation_interface_parameter_value m0 maxAddressWidth {32}
	set_instantiation_interface_parameter_value m0 maximumPendingReadTransactions {0}
	set_instantiation_interface_parameter_value m0 maximumPendingWriteTransactions {0}
	set_instantiation_interface_parameter_value m0 minimumReadLatency {1}
	set_instantiation_interface_parameter_value m0 minimumResponseLatency {1}
	set_instantiation_interface_parameter_value m0 prSafe {false}
	set_instantiation_interface_parameter_value m0 readLatency {0}
	set_instantiation_interface_parameter_value m0 readWaitTime {1}
	set_instantiation_interface_parameter_value m0 registerIncomingSignals {false}
	set_instantiation_interface_parameter_value m0 registerOutgoingSignals {false}
	set_instantiation_interface_parameter_value m0 setupTime {0}
	set_instantiation_interface_parameter_value m0 timingUnits {Cycles}
	set_instantiation_interface_parameter_value m0 waitrequestAllowance {0}
	set_instantiation_interface_parameter_value m0 writeWaitTime {0}
	add_instantiation_interface_port m0 m0_waitrequest waitrequest 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_readdata readdata 64 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_readdatavalid readdatavalid 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_burstcount burstcount 1 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_writedata writedata 64 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_address address 23 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_write write 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_read read 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_byteenable byteenable 8 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_debugaccess debugaccess 1 STD_LOGIC Output
	save_instantiation
	add_component mm_bridge_1 ip/rv64_qsys/rv64_qsys_mm_bridge_1.ip altera_avalon_mm_bridge mm_bridge_1 20.1.0
	load_component mm_bridge_1
	set_component_parameter_value ADDRESS_UNITS {SYMBOLS}
	set_component_parameter_value ADDRESS_WIDTH {24}
	set_component_parameter_value DATA_WIDTH {64}
	set_component_parameter_value LINEWRAPBURSTS {0}
	set_component_parameter_value M0_WAITREQUEST_ALLOWANCE {0}
	set_component_parameter_value MAX_BURST_SIZE {1}
	set_component_parameter_value MAX_PENDING_RESPONSES {4}
	set_component_parameter_value MAX_PENDING_WRITES {0}
	set_component_parameter_value PIPELINE_COMMAND {1}
	set_component_parameter_value PIPELINE_RESPONSE {1}
	set_component_parameter_value S0_WAITREQUEST_ALLOWANCE {0}
	set_component_parameter_value SYMBOL_WIDTH {8}
	set_component_parameter_value SYNC_RESET {1}
	set_component_parameter_value USE_AUTO_ADDRESS_WIDTH {0}
	set_component_parameter_value USE_RESPONSE {0}
	set_component_parameter_value USE_WRITERESPONSE {0}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation mm_bridge_1
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface clk clock INPUT
	set_instantiation_interface_parameter_value clk clockRate {0}
	set_instantiation_interface_parameter_value clk externallyDriven {false}
	set_instantiation_interface_parameter_value clk ptfSchematicName {}
	add_instantiation_interface_port clk clk clk 1 STD_LOGIC Input
	add_instantiation_interface reset reset INPUT
	set_instantiation_interface_parameter_value reset associatedClock {clk}
	set_instantiation_interface_parameter_value reset synchronousEdges {BOTH}
	add_instantiation_interface_port reset reset reset 1 STD_LOGIC Input
	add_instantiation_interface s0 avalon INPUT
	set_instantiation_interface_parameter_value s0 addressAlignment {DYNAMIC}
	set_instantiation_interface_parameter_value s0 addressGroup {0}
	set_instantiation_interface_parameter_value s0 addressSpan {16777216}
	set_instantiation_interface_parameter_value s0 addressUnits {SYMBOLS}
	set_instantiation_interface_parameter_value s0 alwaysBurstMaxBurst {false}
	set_instantiation_interface_parameter_value s0 associatedClock {clk}
	set_instantiation_interface_parameter_value s0 associatedReset {reset}
	set_instantiation_interface_parameter_value s0 bitsPerSymbol {8}
	set_instantiation_interface_parameter_value s0 bridgedAddressOffset {0}
	set_instantiation_interface_parameter_value s0 bridgesToMaster {m0}
	set_instantiation_interface_parameter_value s0 burstOnBurstBoundariesOnly {false}
	set_instantiation_interface_parameter_value s0 burstcountUnits {WORDS}
	set_instantiation_interface_parameter_value s0 constantBurstBehavior {false}
	set_instantiation_interface_parameter_value s0 dfhFeatureGuid {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureId {35}
	set_instantiation_interface_parameter_value s0 dfhFeatureMajorVersion {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureMinorVersion {0}
	set_instantiation_interface_parameter_value s0 dfhFeatureType {3}
	set_instantiation_interface_parameter_value s0 dfhGroupId {0}
	set_instantiation_interface_parameter_value s0 dfhParameterData {}
	set_instantiation_interface_parameter_value s0 dfhParameterDataLength {}
	set_instantiation_interface_parameter_value s0 dfhParameterId {}
	set_instantiation_interface_parameter_value s0 dfhParameterName {}
	set_instantiation_interface_parameter_value s0 dfhParameterVersion {}
	set_instantiation_interface_parameter_value s0 explicitAddressSpan {0}
	set_instantiation_interface_parameter_value s0 holdTime {0}
	set_instantiation_interface_parameter_value s0 interleaveBursts {false}
	set_instantiation_interface_parameter_value s0 isBigEndian {false}
	set_instantiation_interface_parameter_value s0 isFlash {false}
	set_instantiation_interface_parameter_value s0 isMemoryDevice {false}
	set_instantiation_interface_parameter_value s0 isNonVolatileStorage {false}
	set_instantiation_interface_parameter_value s0 linewrapBursts {false}
	set_instantiation_interface_parameter_value s0 maximumPendingReadTransactions {4}
	set_instantiation_interface_parameter_value s0 maximumPendingWriteTransactions {0}
	set_instantiation_interface_parameter_value s0 minimumReadLatency {1}
	set_instantiation_interface_parameter_value s0 minimumResponseLatency {1}
	set_instantiation_interface_parameter_value s0 minimumUninterruptedRunLength {1}
	set_instantiation_interface_parameter_value s0 prSafe {false}
	set_instantiation_interface_parameter_value s0 printableDevice {false}
	set_instantiation_interface_parameter_value s0 readLatency {0}
	set_instantiation_interface_parameter_value s0 readWaitStates {0}
	set_instantiation_interface_parameter_value s0 readWaitTime {0}
	set_instantiation_interface_parameter_value s0 registerIncomingSignals {false}
	set_instantiation_interface_parameter_value s0 registerOutgoingSignals {false}
	set_instantiation_interface_parameter_value s0 setupTime {0}
	set_instantiation_interface_parameter_value s0 timingUnits {Cycles}
	set_instantiation_interface_parameter_value s0 transparentBridge {false}
	set_instantiation_interface_parameter_value s0 waitrequestAllowance {0}
	set_instantiation_interface_parameter_value s0 wellBehavedWaitrequest {false}
	set_instantiation_interface_parameter_value s0 writeLatency {0}
	set_instantiation_interface_parameter_value s0 writeWaitStates {0}
	set_instantiation_interface_parameter_value s0 writeWaitTime {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isFlash {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isMemoryDevice {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isNonVolatileStorage {0}
	set_instantiation_interface_assignment_value s0 embeddedsw.configuration.isPrintableDevice {0}
	set_instantiation_interface_sysinfo_parameter_value s0 address_map {}
	set_instantiation_interface_sysinfo_parameter_value s0 address_width {}
	set_instantiation_interface_sysinfo_parameter_value s0 max_slave_data_width {}
	add_instantiation_interface_port s0 s0_waitrequest waitrequest 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_readdata readdata 64 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port s0 s0_readdatavalid readdatavalid 1 STD_LOGIC Output
	add_instantiation_interface_port s0 s0_burstcount burstcount 1 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_writedata writedata 64 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_address address 24 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_write write 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_read read 1 STD_LOGIC Input
	add_instantiation_interface_port s0 s0_byteenable byteenable 8 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port s0 s0_debugaccess debugaccess 1 STD_LOGIC Input
	add_instantiation_interface m0 avalon OUTPUT
	set_instantiation_interface_parameter_value m0 adaptsTo {}
	set_instantiation_interface_parameter_value m0 addressGroup {0}
	set_instantiation_interface_parameter_value m0 addressUnits {SYMBOLS}
	set_instantiation_interface_parameter_value m0 alwaysBurstMaxBurst {false}
	set_instantiation_interface_parameter_value m0 associatedClock {clk}
	set_instantiation_interface_parameter_value m0 associatedReset {reset}
	set_instantiation_interface_parameter_value m0 bitsPerSymbol {8}
	set_instantiation_interface_parameter_value m0 burstOnBurstBoundariesOnly {false}
	set_instantiation_interface_parameter_value m0 burstcountUnits {WORDS}
	set_instantiation_interface_parameter_value m0 constantBurstBehavior {false}
	set_instantiation_interface_parameter_value m0 dBSBigEndian {false}
	set_instantiation_interface_parameter_value m0 doStreamReads {false}
	set_instantiation_interface_parameter_value m0 doStreamWrites {false}
	set_instantiation_interface_parameter_value m0 holdTime {0}
	set_instantiation_interface_parameter_value m0 interleaveBursts {false}
	set_instantiation_interface_parameter_value m0 isAsynchronous {false}
	set_instantiation_interface_parameter_value m0 isBigEndian {false}
	set_instantiation_interface_parameter_value m0 isReadable {false}
	set_instantiation_interface_parameter_value m0 isWriteable {false}
	set_instantiation_interface_parameter_value m0 linewrapBursts {false}
	set_instantiation_interface_parameter_value m0 maxAddressWidth {32}
	set_instantiation_interface_parameter_value m0 maximumPendingReadTransactions {0}
	set_instantiation_interface_parameter_value m0 maximumPendingWriteTransactions {0}
	set_instantiation_interface_parameter_value m0 minimumReadLatency {1}
	set_instantiation_interface_parameter_value m0 minimumResponseLatency {1}
	set_instantiation_interface_parameter_value m0 prSafe {false}
	set_instantiation_interface_parameter_value m0 readLatency {0}
	set_instantiation_interface_parameter_value m0 readWaitTime {1}
	set_instantiation_interface_parameter_value m0 registerIncomingSignals {false}
	set_instantiation_interface_parameter_value m0 registerOutgoingSignals {false}
	set_instantiation_interface_parameter_value m0 setupTime {0}
	set_instantiation_interface_parameter_value m0 timingUnits {Cycles}
	set_instantiation_interface_parameter_value m0 waitrequestAllowance {0}
	set_instantiation_interface_parameter_value m0 writeWaitTime {0}
	add_instantiation_interface_port m0 m0_waitrequest waitrequest 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_readdata readdata 64 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port m0 m0_readdatavalid readdatavalid 1 STD_LOGIC Input
	add_instantiation_interface_port m0 m0_burstcount burstcount 1 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_writedata writedata 64 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_address address 24 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_write write 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_read read 1 STD_LOGIC Output
	add_instantiation_interface_port m0 m0_byteenable byteenable 8 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port m0 m0_debugaccess debugaccess 1 STD_LOGIC Output
	save_instantiation
	add_component reset_bridge_0 ip/rv64_qsys/rv64_qsys_reset_bridge_0.ip altera_reset_bridge reset_bridge_0 19.2.0
	load_component reset_bridge_0
	set_component_parameter_value ACTIVE_LOW_RESET {1}
	set_component_parameter_value NUM_RESET_OUTPUTS {1}
	set_component_parameter_value SYNCHRONOUS_EDGES {deassert}
	set_component_parameter_value SYNC_RESET {0}
	set_component_parameter_value USE_RESET_REQUEST {0}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation reset_bridge_0
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface clk clock INPUT
	set_instantiation_interface_parameter_value clk clockRate {0}
	set_instantiation_interface_parameter_value clk externallyDriven {false}
	set_instantiation_interface_parameter_value clk ptfSchematicName {}
	add_instantiation_interface_port clk clk clk 1 STD_LOGIC Input
	add_instantiation_interface in_reset reset INPUT
	set_instantiation_interface_parameter_value in_reset associatedClock {clk}
	set_instantiation_interface_parameter_value in_reset synchronousEdges {DEASSERT}
	add_instantiation_interface_port in_reset in_reset_n reset_n 1 STD_LOGIC Input
	add_instantiation_interface out_reset reset OUTPUT
	set_instantiation_interface_parameter_value out_reset associatedClock {clk}
	set_instantiation_interface_parameter_value out_reset associatedDirectReset {in_reset}
	set_instantiation_interface_parameter_value out_reset associatedResetSinks {in_reset}
	set_instantiation_interface_parameter_value out_reset synchronousEdges {DEASSERT}
	add_instantiation_interface_port out_reset out_reset_n reset_n 1 STD_LOGIC Output
	save_instantiation
	add_component reset_bridge_1 ip/rv64_qsys/rv64_qsys_reset_bridge_1.ip altera_reset_bridge reset_bridge_1 19.2.0
	load_component reset_bridge_1
	set_component_parameter_value ACTIVE_LOW_RESET {1}
	set_component_parameter_value NUM_RESET_OUTPUTS {1}
	set_component_parameter_value SYNCHRONOUS_EDGES {deassert}
	set_component_parameter_value SYNC_RESET {0}
	set_component_parameter_value USE_RESET_REQUEST {0}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation reset_bridge_1
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface clk clock INPUT
	set_instantiation_interface_parameter_value clk clockRate {0}
	set_instantiation_interface_parameter_value clk externallyDriven {false}
	set_instantiation_interface_parameter_value clk ptfSchematicName {}
	add_instantiation_interface_port clk clk clk 1 STD_LOGIC Input
	add_instantiation_interface in_reset reset INPUT
	set_instantiation_interface_parameter_value in_reset associatedClock {clk}
	set_instantiation_interface_parameter_value in_reset synchronousEdges {DEASSERT}
	add_instantiation_interface_port in_reset in_reset_n reset_n 1 STD_LOGIC Input
	add_instantiation_interface out_reset reset OUTPUT
	set_instantiation_interface_parameter_value out_reset associatedClock {clk}
	set_instantiation_interface_parameter_value out_reset associatedDirectReset {in_reset}
	set_instantiation_interface_parameter_value out_reset associatedResetSinks {in_reset}
	set_instantiation_interface_parameter_value out_reset synchronousEdges {DEASSERT}
	add_instantiation_interface_port out_reset out_reset_n reset_n 1 STD_LOGIC Output
	save_instantiation
	add_component reset_in ip/rv64_qsys/rv64_qsys_reset_in.ip altera_reset_bridge reset_in 19.2.0
	load_component reset_in
	set_component_parameter_value ACTIVE_LOW_RESET {1}
	set_component_parameter_value NUM_RESET_OUTPUTS {1}
	set_component_parameter_value SYNCHRONOUS_EDGES {deassert}
	set_component_parameter_value SYNC_RESET {0}
	set_component_parameter_value USE_RESET_REQUEST {0}
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation reset_in
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface clk clock INPUT
	set_instantiation_interface_parameter_value clk clockRate {0}
	set_instantiation_interface_parameter_value clk externallyDriven {false}
	set_instantiation_interface_parameter_value clk ptfSchematicName {}
	add_instantiation_interface_port clk clk clk 1 STD_LOGIC Input
	add_instantiation_interface in_reset reset INPUT
	set_instantiation_interface_parameter_value in_reset associatedClock {clk}
	set_instantiation_interface_parameter_value in_reset synchronousEdges {DEASSERT}
	add_instantiation_interface_port in_reset in_reset_n reset_n 1 STD_LOGIC Input
	add_instantiation_interface out_reset reset OUTPUT
	set_instantiation_interface_parameter_value out_reset associatedClock {clk}
	set_instantiation_interface_parameter_value out_reset associatedDirectReset {in_reset}
	set_instantiation_interface_parameter_value out_reset associatedResetSinks {in_reset}
	set_instantiation_interface_parameter_value out_reset synchronousEdges {DEASSERT}
	add_instantiation_interface_port out_reset out_reset_n reset_n 1 STD_LOGIC Output
	save_instantiation
	add_component rv64_0 ip/rv64_qsys/rv64_qsys_rv64_0.ip rv64 rv64_0 1.0
	load_component rv64_0
	set_component_project_property HIDE_FROM_IP_CATALOG {false}
	save_component
	load_instantiation rv64_0
	remove_instantiation_interfaces_and_ports
	add_instantiation_interface axi4_mem axi4 OUTPUT
	set_instantiation_interface_parameter_value axi4_mem associatedClock {cpu_clk}
	set_instantiation_interface_parameter_value axi4_mem associatedReset {cpu_rst}
	set_instantiation_interface_parameter_value axi4_mem combinedIssuingCapability {1}
	set_instantiation_interface_parameter_value axi4_mem issuesFIXEDBursts {false}
	set_instantiation_interface_parameter_value axi4_mem issuesINCRBursts {true}
	set_instantiation_interface_parameter_value axi4_mem issuesWRAPBursts {false}
	set_instantiation_interface_parameter_value axi4_mem maximumOutstandingReads {1}
	set_instantiation_interface_parameter_value axi4_mem maximumOutstandingTransactions {1}
	set_instantiation_interface_parameter_value axi4_mem maximumOutstandingWrites {1}
	set_instantiation_interface_parameter_value axi4_mem poison {false}
	set_instantiation_interface_parameter_value axi4_mem readIssuingCapability {1}
	set_instantiation_interface_parameter_value axi4_mem traceSignals {false}
	set_instantiation_interface_parameter_value axi4_mem trustzoneAware {true}
	set_instantiation_interface_parameter_value axi4_mem uniqueIdSupport {false}
	set_instantiation_interface_parameter_value axi4_mem wakeupSignals {false}
	set_instantiation_interface_parameter_value axi4_mem writeIssuingCapability {1}
	add_instantiation_interface_port axi4_mem mem_axi4_0_w_valid wvalid 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_w_bits_strb wstrb 64 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_w_bits_last wlast 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_w_bits_data wdata 512 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_r_ready rready 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_b_ready bready 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_valid awvalid 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_size awsize 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_qos awqos 4 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_prot awprot 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_lock awlock 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_len awlen 8 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_id awid 12 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_cache awcache 4 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_burst awburst 2 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_bits_addr awaddr 35 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_valid arvalid 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_size arsize 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_qos arqos 4 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_prot arprot 3 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_lock arlock 1 STD_LOGIC Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_len arlen 8 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_id arid 12 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_cache arcache 4 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_burst arburst 2 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_bits_addr araddr 35 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port axi4_mem mem_axi4_0_w_ready wready 1 STD_LOGIC Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_r_valid rvalid 1 STD_LOGIC Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_r_bits_resp rresp 2 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_r_bits_last rlast 1 STD_LOGIC Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_r_bits_id rid 12 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_r_bits_data rdata 512 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_b_valid bvalid 1 STD_LOGIC Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_b_bits_resp bresp 2 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_b_bits_id bid 12 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_aw_ready awready 1 STD_LOGIC Input
	add_instantiation_interface_port axi4_mem mem_axi4_0_ar_ready arready 1 STD_LOGIC Input
	add_instantiation_interface cpu_clk clock INPUT
	set_instantiation_interface_parameter_value cpu_clk clockRate {0}
	set_instantiation_interface_parameter_value cpu_clk externallyDriven {false}
	set_instantiation_interface_parameter_value cpu_clk ptfSchematicName {}
	add_instantiation_interface_port cpu_clk sys_clk clk 1 STD_LOGIC Input
	add_instantiation_interface cpu_rst reset INPUT
	set_instantiation_interface_parameter_value cpu_rst associatedClock {cpu_clk}
	set_instantiation_interface_parameter_value cpu_rst synchronousEdges {DEASSERT}
	add_instantiation_interface_port cpu_rst sys_rst reset 1 STD_LOGIC Input
	add_instantiation_interface csr_rst reset INPUT
	set_instantiation_interface_parameter_value csr_rst associatedClock {csr_clk}
	set_instantiation_interface_parameter_value csr_rst synchronousEdges {DEASSERT}
	add_instantiation_interface_port csr_rst csr_rst reset 1 STD_LOGIC Input
	add_instantiation_interface csr_clk clock INPUT
	set_instantiation_interface_parameter_value csr_clk clockRate {0}
	set_instantiation_interface_parameter_value csr_clk externallyDriven {false}
	set_instantiation_interface_parameter_value csr_clk ptfSchematicName {}
	add_instantiation_interface_port csr_clk csr_clk clk 1 STD_LOGIC Input
	add_instantiation_interface csr avalon INPUT
	set_instantiation_interface_parameter_value csr addressAlignment {DYNAMIC}
	set_instantiation_interface_parameter_value csr addressGroup {0}
	set_instantiation_interface_parameter_value csr addressSpan {8388608}
	set_instantiation_interface_parameter_value csr addressUnits {SYMBOLS}
	set_instantiation_interface_parameter_value csr alwaysBurstMaxBurst {false}
	set_instantiation_interface_parameter_value csr associatedClock {csr_clk}
	set_instantiation_interface_parameter_value csr associatedReset {csr_rst}
	set_instantiation_interface_parameter_value csr bitsPerSymbol {8}
	set_instantiation_interface_parameter_value csr bridgedAddressOffset {0}
	set_instantiation_interface_parameter_value csr bridgesToMaster {}
	set_instantiation_interface_parameter_value csr burstOnBurstBoundariesOnly {false}
	set_instantiation_interface_parameter_value csr burstcountUnits {SYMBOLS}
	set_instantiation_interface_parameter_value csr constantBurstBehavior {false}
	set_instantiation_interface_parameter_value csr dfhFeatureGuid {0}
	set_instantiation_interface_parameter_value csr dfhFeatureId {35}
	set_instantiation_interface_parameter_value csr dfhFeatureMajorVersion {0}
	set_instantiation_interface_parameter_value csr dfhFeatureMinorVersion {0}
	set_instantiation_interface_parameter_value csr dfhFeatureType {3}
	set_instantiation_interface_parameter_value csr dfhGroupId {0}
	set_instantiation_interface_parameter_value csr dfhParameterData {}
	set_instantiation_interface_parameter_value csr dfhParameterDataLength {}
	set_instantiation_interface_parameter_value csr dfhParameterId {}
	set_instantiation_interface_parameter_value csr dfhParameterName {}
	set_instantiation_interface_parameter_value csr dfhParameterVersion {}
	set_instantiation_interface_parameter_value csr explicitAddressSpan {0}
	set_instantiation_interface_parameter_value csr holdTime {0}
	set_instantiation_interface_parameter_value csr interleaveBursts {false}
	set_instantiation_interface_parameter_value csr isBigEndian {false}
	set_instantiation_interface_parameter_value csr isFlash {false}
	set_instantiation_interface_parameter_value csr isMemoryDevice {false}
	set_instantiation_interface_parameter_value csr isNonVolatileStorage {false}
	set_instantiation_interface_parameter_value csr linewrapBursts {false}
	set_instantiation_interface_parameter_value csr maximumPendingReadTransactions {4}
	set_instantiation_interface_parameter_value csr maximumPendingWriteTransactions {0}
	set_instantiation_interface_parameter_value csr minimumReadLatency {1}
	set_instantiation_interface_parameter_value csr minimumResponseLatency {1}
	set_instantiation_interface_parameter_value csr minimumUninterruptedRunLength {1}
	set_instantiation_interface_parameter_value csr prSafe {false}
	set_instantiation_interface_parameter_value csr printableDevice {false}
	set_instantiation_interface_parameter_value csr readLatency {0}
	set_instantiation_interface_parameter_value csr readWaitStates {1}
	set_instantiation_interface_parameter_value csr readWaitTime {1}
	set_instantiation_interface_parameter_value csr registerIncomingSignals {false}
	set_instantiation_interface_parameter_value csr registerOutgoingSignals {false}
	set_instantiation_interface_parameter_value csr setupTime {0}
	set_instantiation_interface_parameter_value csr timingUnits {Cycles}
	set_instantiation_interface_parameter_value csr transparentBridge {false}
	set_instantiation_interface_parameter_value csr waitrequestAllowance {0}
	set_instantiation_interface_parameter_value csr wellBehavedWaitrequest {false}
	set_instantiation_interface_parameter_value csr writeLatency {0}
	set_instantiation_interface_parameter_value csr writeWaitStates {0}
	set_instantiation_interface_parameter_value csr writeWaitTime {0}
	set_instantiation_interface_assignment_value csr embeddedsw.configuration.isFlash {0}
	set_instantiation_interface_assignment_value csr embeddedsw.configuration.isMemoryDevice {0}
	set_instantiation_interface_assignment_value csr embeddedsw.configuration.isNonVolatileStorage {0}
	set_instantiation_interface_assignment_value csr embeddedsw.configuration.isPrintableDevice {0}
	set_instantiation_interface_sysinfo_parameter_value csr address_map {<address-map><slave name='csr' start='0x0' end='0x800000' datawidth='32' /></address-map>}
	set_instantiation_interface_sysinfo_parameter_value csr address_width {23}
	set_instantiation_interface_sysinfo_parameter_value csr max_slave_data_width {32}
	add_instantiation_interface_port csr avmm_waitrequest waitrequest 1 STD_LOGIC Output
	add_instantiation_interface_port csr avmm_readdatavalid readdatavalid 1 STD_LOGIC Output
	add_instantiation_interface_port csr avmm_readdata readdata 32 STD_LOGIC_VECTOR Output
	add_instantiation_interface_port csr avmm_writedata writedata 32 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port csr avmm_write write 1 STD_LOGIC Input
	add_instantiation_interface_port csr avmm_read read 1 STD_LOGIC Input
	add_instantiation_interface_port csr avmm_byteenable byteenable 4 STD_LOGIC_VECTOR Input
	add_instantiation_interface_port csr avmm_address address 23 STD_LOGIC_VECTOR Input
	add_instantiation_interface conduit_end conduit INPUT
	set_instantiation_interface_parameter_value conduit_end associatedClock {cpu_clk}
	set_instantiation_interface_parameter_value conduit_end associatedReset {}
	set_instantiation_interface_parameter_value conduit_end prSafe {false}
	add_instantiation_interface_port conduit_end uart_0_txd txd 1 STD_LOGIC Output
	add_instantiation_interface_port conduit_end uart_0_rxd rxd 1 STD_LOGIC Input
	add_instantiation_interface_port conduit_end avmm_poison poison 1 STD_LOGIC Input
	save_instantiation

	# add wirelevel expressions

	# preserve ports for debug

	# add the connections
	add_connection clock_bridge_0.out_clk/iopll_0.refclk
	set_connection_parameter_value clock_bridge_0.out_clk/iopll_0.refclk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_bridge_0.out_clk/iopll_0.refclk clockRateSysInfo {100000000.0}
	set_connection_parameter_value clock_bridge_0.out_clk/iopll_0.refclk clockResetSysInfo {}
	set_connection_parameter_value clock_bridge_0.out_clk/iopll_0.refclk resetDomainSysInfo {-1}
	add_connection clock_bridge_0.out_clk/reset_bridge_0.clk
	set_connection_parameter_value clock_bridge_0.out_clk/reset_bridge_0.clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_bridge_0.out_clk/reset_bridge_0.clk clockRateSysInfo {100000000.0}
	set_connection_parameter_value clock_bridge_0.out_clk/reset_bridge_0.clk clockResetSysInfo {}
	set_connection_parameter_value clock_bridge_0.out_clk/reset_bridge_0.clk resetDomainSysInfo {-1}
	add_connection clock_bridge_1.out_clk/mm_bridge_0.clk
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_0.clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_0.clk clockRateSysInfo {125000000.0}
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_0.clk clockResetSysInfo {}
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_0.clk resetDomainSysInfo {-1}
	add_connection clock_bridge_1.out_clk/mm_bridge_1.clk
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_1.clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_1.clk clockRateSysInfo {125000000.0}
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_1.clk clockResetSysInfo {}
	set_connection_parameter_value clock_bridge_1.out_clk/mm_bridge_1.clk resetDomainSysInfo {-1}
	add_connection clock_bridge_1.out_clk/reset_bridge_1.clk
	set_connection_parameter_value clock_bridge_1.out_clk/reset_bridge_1.clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_bridge_1.out_clk/reset_bridge_1.clk clockRateSysInfo {125000000.0}
	set_connection_parameter_value clock_bridge_1.out_clk/reset_bridge_1.clk clockResetSysInfo {}
	set_connection_parameter_value clock_bridge_1.out_clk/reset_bridge_1.clk resetDomainSysInfo {-1}
	add_connection clock_bridge_1.out_clk/rv64_0.csr_clk
	set_connection_parameter_value clock_bridge_1.out_clk/rv64_0.csr_clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_bridge_1.out_clk/rv64_0.csr_clk clockRateSysInfo {125000000.0}
	set_connection_parameter_value clock_bridge_1.out_clk/rv64_0.csr_clk clockResetSysInfo {}
	set_connection_parameter_value clock_bridge_1.out_clk/rv64_0.csr_clk resetDomainSysInfo {-1}
	add_connection clock_in.out_clk/axi_bridge_0.clk
	set_connection_parameter_value clock_in.out_clk/axi_bridge_0.clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_in.out_clk/axi_bridge_0.clk clockRateSysInfo {250000000.0}
	set_connection_parameter_value clock_in.out_clk/axi_bridge_0.clk clockResetSysInfo {}
	set_connection_parameter_value clock_in.out_clk/axi_bridge_0.clk resetDomainSysInfo {-1}
	add_connection clock_in.out_clk/reset_in.clk
	set_connection_parameter_value clock_in.out_clk/reset_in.clk clockDomainSysInfo {-1}
	set_connection_parameter_value clock_in.out_clk/reset_in.clk clockRateSysInfo {250000000.0}
	set_connection_parameter_value clock_in.out_clk/reset_in.clk clockResetSysInfo {}
	set_connection_parameter_value clock_in.out_clk/reset_in.clk resetDomainSysInfo {-1}
	add_connection iopll_0.outclk0/rv64_0.cpu_clk
	set_connection_parameter_value iopll_0.outclk0/rv64_0.cpu_clk clockDomainSysInfo {-1}
	set_connection_parameter_value iopll_0.outclk0/rv64_0.cpu_clk clockRateSysInfo {20000000.0}
	set_connection_parameter_value iopll_0.outclk0/rv64_0.cpu_clk clockResetSysInfo {}
	set_connection_parameter_value iopll_0.outclk0/rv64_0.cpu_clk resetDomainSysInfo {-1}
	add_connection mm_bridge_1.m0/mm_bridge_0.s0
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 addressMapSysInfo {}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 addressWidthSysInfo {24}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 arbitrationPriority {1}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 baseAddress {0x0000}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 defaultConnection {0}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 domainAlias {}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.burstAdapterImplementation {GENERIC_CONVERTER}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.clockCrossingAdapter {HANDSHAKE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.enableAllPipelines {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.enableEccProtection {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.enableInstrumentation {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.enableOutOfOrderSupport {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.insertDefaultSlave {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.interconnectResetSource {DEFAULT}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.interconnectType {STANDARD}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.maxAdditionalLatency {1}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.optimizeRdFifoSize {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.piplineType {PIPELINE_STAGE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.responseFifoType {REGISTER_BASED}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.syncResets {TRUE}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 qsys_mm.widthAdapterImplementation {GENERIC_CONVERTER}
	set_connection_parameter_value mm_bridge_1.m0/mm_bridge_0.s0 slaveDataWidthSysInfo {-1}
	add_connection mm_bridge_1.m0/rv64_0.csr
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr addressMapSysInfo {}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr addressWidthSysInfo {24}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr arbitrationPriority {1}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr baseAddress {0x00800000}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr defaultConnection {0}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr domainAlias {}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.burstAdapterImplementation {GENERIC_CONVERTER}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.clockCrossingAdapter {HANDSHAKE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.enableAllPipelines {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.enableEccProtection {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.enableInstrumentation {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.enableOutOfOrderSupport {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.insertDefaultSlave {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.interconnectResetSource {DEFAULT}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.interconnectType {STANDARD}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.maxAdditionalLatency {1}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.optimizeRdFifoSize {FALSE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.piplineType {PIPELINE_STAGE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.responseFifoType {REGISTER_BASED}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.syncResets {TRUE}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr qsys_mm.widthAdapterImplementation {GENERIC_CONVERTER}
	set_connection_parameter_value mm_bridge_1.m0/rv64_0.csr slaveDataWidthSysInfo {-1}
	add_connection reset_bridge_0.out_reset/iopll_0.reset
	set_connection_parameter_value reset_bridge_0.out_reset/iopll_0.reset clockDomainSysInfo {-1}
	set_connection_parameter_value reset_bridge_0.out_reset/iopll_0.reset clockResetSysInfo {}
	set_connection_parameter_value reset_bridge_0.out_reset/iopll_0.reset resetDomainSysInfo {-1}
	add_connection reset_bridge_0.out_reset/rv64_0.cpu_rst
	set_connection_parameter_value reset_bridge_0.out_reset/rv64_0.cpu_rst clockDomainSysInfo {-1}
	set_connection_parameter_value reset_bridge_0.out_reset/rv64_0.cpu_rst clockResetSysInfo {}
	set_connection_parameter_value reset_bridge_0.out_reset/rv64_0.cpu_rst resetDomainSysInfo {-1}
	add_connection reset_bridge_1.out_reset/mm_bridge_0.reset
	set_connection_parameter_value reset_bridge_1.out_reset/mm_bridge_0.reset clockDomainSysInfo {-1}
	set_connection_parameter_value reset_bridge_1.out_reset/mm_bridge_0.reset clockResetSysInfo {}
	set_connection_parameter_value reset_bridge_1.out_reset/mm_bridge_0.reset resetDomainSysInfo {-1}
	add_connection reset_bridge_1.out_reset/mm_bridge_1.reset
	set_connection_parameter_value reset_bridge_1.out_reset/mm_bridge_1.reset clockDomainSysInfo {-1}
	set_connection_parameter_value reset_bridge_1.out_reset/mm_bridge_1.reset clockResetSysInfo {}
	set_connection_parameter_value reset_bridge_1.out_reset/mm_bridge_1.reset resetDomainSysInfo {-1}
	add_connection reset_bridge_1.out_reset/rv64_0.csr_rst
	set_connection_parameter_value reset_bridge_1.out_reset/rv64_0.csr_rst clockDomainSysInfo {-1}
	set_connection_parameter_value reset_bridge_1.out_reset/rv64_0.csr_rst clockResetSysInfo {}
	set_connection_parameter_value reset_bridge_1.out_reset/rv64_0.csr_rst resetDomainSysInfo {-1}
	add_connection reset_in.out_reset/axi_bridge_0.clk_reset
	set_connection_parameter_value reset_in.out_reset/axi_bridge_0.clk_reset clockDomainSysInfo {-1}
	set_connection_parameter_value reset_in.out_reset/axi_bridge_0.clk_reset clockResetSysInfo {}
	set_connection_parameter_value reset_in.out_reset/axi_bridge_0.clk_reset resetDomainSysInfo {-1}
	add_connection rv64_0.axi4_mem/axi_bridge_0.s0
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 addressMapSysInfo {}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 addressWidthSysInfo {35}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 arbitrationPriority {1}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 baseAddress {0x0000}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 defaultConnection {0}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 domainAlias {}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.burstAdapterImplementation {GENERIC_CONVERTER}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.clockCrossingAdapter {HANDSHAKE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.enableAllPipelines {FALSE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.enableEccProtection {FALSE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.enableInstrumentation {FALSE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.enableOutOfOrderSupport {FALSE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.insertDefaultSlave {FALSE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.interconnectResetSource {DEFAULT}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.interconnectType {STANDARD}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.maxAdditionalLatency {1}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.optimizeRdFifoSize {FALSE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.piplineType {PIPELINE_STAGE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.responseFifoType {REGISTER_BASED}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.syncResets {TRUE}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 qsys_mm.widthAdapterImplementation {GENERIC_CONVERTER}
	set_connection_parameter_value rv64_0.axi4_mem/axi_bridge_0.s0 slaveDataWidthSysInfo {-1}

	# add the exports
	set_interface_property ddr4_mm EXPORT_OF axi_bridge_0.m0
	set_interface_property slow_clk EXPORT_OF clock_bridge_0.in_clk
	set_interface_property csr_clk EXPORT_OF clock_bridge_1.in_clk
	set_interface_property hip_clk EXPORT_OF clock_in.in_clk
	set_interface_property csr_mm_m0 EXPORT_OF mm_bridge_0.m0
	set_interface_property csr_mm_s0 EXPORT_OF mm_bridge_1.s0
	set_interface_property slow_rstn EXPORT_OF reset_bridge_0.in_reset
	set_interface_property csr_rstn EXPORT_OF reset_bridge_1.in_reset
	set_interface_property hip_rstn EXPORT_OF reset_in.in_reset

	# set values for exposed HDL parameters
	set_domain_assignment mm_bridge_1.m0 qsys_mm.burstAdapterImplementation GENERIC_CONVERTER
	set_domain_assignment mm_bridge_1.m0 qsys_mm.clockCrossingAdapter HANDSHAKE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.enableAllPipelines FALSE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.enableEccProtection FALSE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.enableInstrumentation FALSE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.enableOutOfOrderSupport FALSE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.insertDefaultSlave FALSE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.interconnectResetSource DEFAULT
	set_domain_assignment mm_bridge_1.m0 qsys_mm.interconnectType STANDARD
	set_domain_assignment mm_bridge_1.m0 qsys_mm.maxAdditionalLatency 1
	set_domain_assignment mm_bridge_1.m0 qsys_mm.optimizeRdFifoSize FALSE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.piplineType PIPELINE_STAGE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.responseFifoType REGISTER_BASED
	set_domain_assignment mm_bridge_1.m0 qsys_mm.syncResets TRUE
	set_domain_assignment mm_bridge_1.m0 qsys_mm.widthAdapterImplementation GENERIC_CONVERTER
	set_domain_assignment rv64_0.axi4_mem qsys_mm.burstAdapterImplementation GENERIC_CONVERTER
	set_domain_assignment rv64_0.axi4_mem qsys_mm.clockCrossingAdapter HANDSHAKE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.enableAllPipelines FALSE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.enableEccProtection FALSE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.enableInstrumentation FALSE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.enableOutOfOrderSupport FALSE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.insertDefaultSlave FALSE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.interconnectResetSource DEFAULT
	set_domain_assignment rv64_0.axi4_mem qsys_mm.interconnectType STANDARD
	set_domain_assignment rv64_0.axi4_mem qsys_mm.maxAdditionalLatency 1
	set_domain_assignment rv64_0.axi4_mem qsys_mm.optimizeRdFifoSize FALSE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.piplineType PIPELINE_STAGE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.responseFifoType REGISTER_BASED
	set_domain_assignment rv64_0.axi4_mem qsys_mm.syncResets TRUE
	set_domain_assignment rv64_0.axi4_mem qsys_mm.widthAdapterImplementation GENERIC_CONVERTER

	# set the the module properties
	set_module_property BONUS_DATA {<?xml version="1.0" encoding="UTF-8"?>
<bonusData>
 <element __value="axi_bridge_0">
  <datum __value="_sortIndex" value="2" type="int" />
 </element>
 <element __value="clock_bridge_0">
  <datum __value="_sortIndex" value="9" type="int" />
 </element>
 <element __value="clock_bridge_1">
  <datum __value="_sortIndex" value="4" type="int" />
 </element>
 <element __value="clock_in">
  <datum __value="_sortIndex" value="0" type="int" />
 </element>
 <element __value="iopll_0">
  <datum __value="_sortIndex" value="8" type="int" />
 </element>
 <element __value="mm_bridge_0">
  <datum __value="_sortIndex" value="6" type="int" />
 </element>
 <element __value="mm_bridge_1">
  <datum __value="_sortIndex" value="7" type="int" />
 </element>
 <element __value="reset_bridge_0">
  <datum __value="_sortIndex" value="10" type="int" />
 </element>
 <element __value="reset_bridge_1">
  <datum __value="_sortIndex" value="5" type="int" />
 </element>
 <element __value="reset_in">
  <datum __value="_sortIndex" value="1" type="int" />
 </element>
 <element __value="rv64_0">
  <datum __value="_sortIndex" value="3" type="int" />
 </element>
 <element __value="rv64_0.csr">
  <datum __value="baseAddress" value="8388608" type="String" />
 </element>
</bonusData>
}
	set_module_property FILE {rv64_qsys.qsys}
	set_module_property GENERATION_ID {0x00000000}
	set_module_property NAME {rv64_qsys}

	# save the system
	sync_sysinfo_parameters
	save_system rv64_qsys
}

proc do_set_exported_interface_sysinfo_parameters {} {
}

# create all the systems, from bottom up
do_create_rv64_qsys

# set system info parameters on exported interface, from bottom up
do_set_exported_interface_sysinfo_parameters
