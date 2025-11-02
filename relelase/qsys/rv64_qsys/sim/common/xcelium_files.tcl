source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_in/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_in/sim/common/xcelium_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/common/xcelium_files.tcl]

namespace eval rv64_qsys {
  proc get_design_libraries {} {
    set libraries [dict create]
    set libraries [dict merge $libraries [rv64_qsys_mm_bridge_1::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_mm_bridge_0::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_clock_bridge_1::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_iopll_0::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_jtag_uart_0::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_reset_bridge_0::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_reset_bridge_1::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_axi_bridge_0::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_clock_bridge_0::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_reset_in::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_clock_in::get_design_libraries]]
    set libraries [dict merge $libraries [rv64_qsys_rv64_0::get_design_libraries]]
    dict set libraries altera_merlin_axi_translator_1960    1
    dict set libraries altera_merlin_axi_master_ni_1990     1
    dict set libraries altera_avalon_sc_fifo_1932           1
    dict set libraries altera_merlin_axi_slave_ni_19100     1
    dict set libraries altera_avalon_st_pipeline_stage_1930 1
    dict set libraries altera_merlin_router_1921            1
    dict set libraries altera_merlin_demultiplexer_1921     1
    dict set libraries altera_merlin_multiplexer_1922       1
    dict set libraries hs_clk_xer_1940                      1
    dict set libraries altera_mm_interconnect_1920          1
    dict set libraries altera_merlin_master_translator_192  1
    dict set libraries altera_merlin_slave_translator_191   1
    dict set libraries altera_merlin_master_agent_1930      1
    dict set libraries altera_merlin_slave_agent_1930       1
    dict set libraries altera_merlin_traffic_limiter_1921   1
    dict set libraries altera_merlin_burst_adapter_1940     1
    dict set libraries altera_merlin_width_adapter_1950     1
    dict set libraries altera_reset_controller_1922         1
    dict set libraries rv64_qsys                            1
    return $libraries
  }
  
  proc get_memory_files {QSYS_SIMDIR} {
    set memory_files [list]
    set memory_files [concat $memory_files [rv64_qsys_mm_bridge_1::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_mm_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_clock_bridge_1::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_iopll_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_jtag_uart_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_reset_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_reset_bridge_1::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_axi_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_clock_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_reset_in::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_clock_in::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_rv64_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    return $memory_files
  }
  
  proc get_common_design_files {USER_DEFINED_COMPILE_OPTIONS USER_DEFINED_VERILOG_COMPILE_OPTIONS USER_DEFINED_VHDL_COMPILE_OPTIONS QSYS_SIMDIR} {
    set design_files [dict create]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_1::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_1::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_iopll_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_jtag_uart_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_1::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_axi_bridge_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_in::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_in::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_rv64_0::get_common_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    return $design_files
  }
  
  proc get_design_files {USER_DEFINED_COMPILE_OPTIONS USER_DEFINED_VERILOG_COMPILE_OPTIONS USER_DEFINED_VHDL_COMPILE_OPTIONS QSYS_SIMDIR} {
    set design_files [list]
    set design_files [concat $design_files [rv64_qsys_mm_bridge_1::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set design_files [concat $design_files [rv64_qsys_mm_bridge_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_clock_bridge_1::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set design_files [concat $design_files [rv64_qsys_iopll_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_jtag_uart_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_reset_bridge_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_reset_bridge_1::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set design_files [concat $design_files [rv64_qsys_axi_bridge_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_clock_bridge_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_reset_in::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set design_files [concat $design_files [rv64_qsys_clock_in::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set design_files [concat $design_files [rv64_qsys_rv64_0::get_design_files $USER_DEFINED_COMPILE_OPTIONS $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_VHDL_COMPILE_OPTIONS "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_translator_1960/sim/rv64_qsys_altera_merlin_axi_translator_1960_ay2hzoq.sv\"  -work altera_merlin_axi_translator_1960 -cdslib  ./cds_libs/altera_merlin_axi_translator_1960.cds.lib"            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_master_ni_1990/sim/altera_merlin_address_alignment.sv\"  -work altera_merlin_axi_master_ni_1990 -cdslib  ./cds_libs/altera_merlin_axi_master_ni_1990.cds.lib"                                   
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_master_ni_1990/sim/rv64_qsys_altera_merlin_axi_master_ni_1990_gr772qq.sv\"  -work altera_merlin_axi_master_ni_1990 -cdslib  ./cds_libs/altera_merlin_axi_master_ni_1990.cds.lib"                
    lappend design_files "xmvlog $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_avalon_sc_fifo_1932/sim/rv64_qsys_altera_avalon_sc_fifo_1932_22gxxgi.v\"  -work altera_avalon_sc_fifo_1932 -cdslib  ./cds_libs/altera_avalon_sc_fifo_1932.cds.lib"                                             
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_sc_fifo_19100_jxwy52y.v\"  -work altera_merlin_axi_slave_ni_19100"                                                  
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_avalon_st_pipeline_stage_1930/sim/rv64_qsys_altera_avalon_st_pipeline_stage_1930_oiupeiq.sv\"  -work altera_avalon_st_pipeline_stage_1930 -cdslib  ./cds_libs/altera_avalon_st_pipeline_stage_1930.cds.lib"
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_avalon_st_pipeline_stage_1930/sim/altera_avalon_st_pipeline_base.v\"  -work altera_avalon_st_pipeline_stage_1930 -cdslib  ./cds_libs/altera_avalon_st_pipeline_stage_1930.cds.lib"                         
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_19100_j3jfq3y.v\"  -work altera_merlin_axi_slave_ni_19100"                                        
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_19100_cwyei6i.v\"  -work altera_merlin_axi_slave_ni_19100"                                        
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_19100_4m25ola.v\"  -work altera_merlin_axi_slave_ni_19100"                                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/altera_merlin_burst_uncompressor.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                  
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/altera_merlin_address_alignment.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                   
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/compare_eq.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_response_mem_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                           
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_comp_sel_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                               
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_pri_mux_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_sipo_plus_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                              
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_response_mem_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                           
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_comp_sel_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                               
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_pri_mux_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_sipo_plus_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                                              
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_19100_hebe2zi.sv\"  -work altera_merlin_axi_slave_ni_19100 -cdslib  ./cds_libs/altera_merlin_axi_slave_ni_19100.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_x3ssely.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_haytnci.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_uacvalq.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_yt46s7y.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_fcsf3ua.sv\"  -work altera_merlin_demultiplexer_1921 -cdslib  ./cds_libs/altera_merlin_demultiplexer_1921.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_ssi2wli.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_sodvkby.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                                                
    lappend design_files "xmvlog $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../hs_clk_xer_1940/sim/rv64_qsys_hs_clk_xer_1940_nfypmhq.v\"  -work hs_clk_xer_1940 -cdslib  ./cds_libs/hs_clk_xer_1940.cds.lib"                                                                                         
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../hs_clk_xer_1940/sim/alt_hiconnect_clock_crosser.v\"  -work hs_clk_xer_1940 -cdslib  ./cds_libs/hs_clk_xer_1940.cds.lib"                                                                                           
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../hs_clk_xer_1940/sim/altera_reset_synchronizer.v\"  -work hs_clk_xer_1940 -cdslib  ./cds_libs/hs_clk_xer_1940.cds.lib"                                                                                             
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../hs_clk_xer_1940/sim/alt_hiconnect_pipeline_base.v\"  -work hs_clk_xer_1940 -cdslib  ./cds_libs/hs_clk_xer_1940.cds.lib"                                                                                           
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../hs_clk_xer_1940/sim/altera_std_synchronizer.v\"  -work hs_clk_xer_1940 -cdslib  ./cds_libs/hs_clk_xer_1940.cds.lib"                                                                                               
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_mm_interconnect_1920/sim/rv64_qsys_altera_mm_interconnect_1920_aitkhca.v\"  -work altera_mm_interconnect_1920"                                                                                       
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_master_translator_192/sim/rv64_qsys_altera_merlin_master_translator_192_54w642y.sv\"  -work altera_merlin_master_translator_192 -cdslib  ./cds_libs/altera_merlin_master_translator_192.cds.lib"    
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_slave_translator_191/sim/rv64_qsys_altera_merlin_slave_translator_191_xg7rzxi.sv\"  -work altera_merlin_slave_translator_191 -cdslib  ./cds_libs/altera_merlin_slave_translator_191.cds.lib"        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_master_agent_1930/sim/rv64_qsys_altera_merlin_master_agent_1930_l64uqry.sv\"  -work altera_merlin_master_agent_1930 -cdslib  ./cds_libs/altera_merlin_master_agent_1930.cds.lib"                    
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_slave_agent_1930/sim/rv64_qsys_altera_merlin_slave_agent_1930_jxauz3i.sv\"  -work altera_merlin_slave_agent_1930 -cdslib  ./cds_libs/altera_merlin_slave_agent_1930.cds.lib"                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_slave_agent_1930/sim/altera_merlin_burst_uncompressor.sv\"  -work altera_merlin_slave_agent_1930 -cdslib  ./cds_libs/altera_merlin_slave_agent_1930.cds.lib"                                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_nyi5eca.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_rckup7y.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_6wsq6zq.sv\"  -work altera_merlin_router_1921 -cdslib  ./cds_libs/altera_merlin_router_1921.cds.lib"                                            
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/rv64_qsys_altera_merlin_traffic_limiter_altera_avalon_sc_fifo_1921_bp6geei.v\"  -work altera_merlin_traffic_limiter_1921"                                            
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/altera_merlin_reorder_memory.sv\"  -work altera_merlin_traffic_limiter_1921 -cdslib  ./cds_libs/altera_merlin_traffic_limiter_1921.cds.lib"                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/altera_avalon_st_pipeline_base.v\"  -work altera_merlin_traffic_limiter_1921 -cdslib  ./cds_libs/altera_merlin_traffic_limiter_1921.cds.lib"                               
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/rv64_qsys_altera_merlin_traffic_limiter_1921_73kakba.sv\"  -work altera_merlin_traffic_limiter_1921 -cdslib  ./cds_libs/altera_merlin_traffic_limiter_1921.cds.lib"        
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/rv64_qsys_altera_merlin_burst_adapter_altera_avalon_st_pipeline_stage_1940_hfb5u2a.v\"  -work altera_merlin_burst_adapter_1940"                                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/rv64_qsys_altera_merlin_burst_adapter_1940_wwudjzi.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_burst_adapter_uncmpr.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_burst_adapter_13_1.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                  
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_burst_adapter_new.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                   
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_incr_burst_converter.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                       
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_wrap_burst_converter.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                       
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_default_burst_converter.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                    
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_address_alignment.sv\"  -work altera_merlin_burst_adapter_1940 -cdslib  ./cds_libs/altera_merlin_burst_adapter_1940.cds.lib"                                   
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_qqjhbzq.sv\"  -work altera_merlin_demultiplexer_1921 -cdslib  ./cds_libs/altera_merlin_demultiplexer_1921.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_kvr3iea.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_pec4uua.sv\"  -work altera_merlin_demultiplexer_1921 -cdslib  ./cds_libs/altera_merlin_demultiplexer_1921.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_liekoda.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                        
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv\"  -work altera_merlin_multiplexer_1922 -cdslib  ./cds_libs/altera_merlin_multiplexer_1922.cds.lib"                                                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/rv64_qsys_altera_merlin_width_adapter_1950_pde6zqy.sv\"  -work altera_merlin_width_adapter_1950 -cdslib  ./cds_libs/altera_merlin_width_adapter_1950.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_address_alignment.sv\"  -work altera_merlin_width_adapter_1950 -cdslib  ./cds_libs/altera_merlin_width_adapter_1950.cds.lib"                                   
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_burst_uncompressor.sv\"  -work altera_merlin_width_adapter_1950 -cdslib  ./cds_libs/altera_merlin_width_adapter_1950.cds.lib"                                  
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/rv64_qsys_altera_merlin_width_adapter_1950_3qlyaqq.sv\"  -work altera_merlin_width_adapter_1950 -cdslib  ./cds_libs/altera_merlin_width_adapter_1950.cds.lib"                
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_address_alignment.sv\"  -work altera_merlin_width_adapter_1950 -cdslib  ./cds_libs/altera_merlin_width_adapter_1950.cds.lib"                                   
    lappend design_files "xmvlog -sv $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_burst_uncompressor.sv\"  -work altera_merlin_width_adapter_1950 -cdslib  ./cds_libs/altera_merlin_width_adapter_1950.cds.lib"                                  
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_mm_interconnect_1920/sim/rv64_qsys_altera_mm_interconnect_1920_obnut2y.v\"  -work altera_mm_interconnect_1920"                                                                                       
    lappend design_files "xmvlog $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_reset_controller_1922/sim/altera_reset_controller.v\"  -work altera_reset_controller_1922 -cdslib  ./cds_libs/altera_reset_controller_1922.cds.lib"                                                            
    lappend design_files "xmvlog $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/../altera_reset_controller_1922/sim/altera_reset_synchronizer.v\"  -work altera_reset_controller_1922 -cdslib  ./cds_libs/altera_reset_controller_1922.cds.lib"                                                          
    lappend design_files "xmvlog -compcnfg $USER_DEFINED_VERILOG_COMPILE_OPTIONS $USER_DEFINED_COMPILE_OPTIONS  \"$QSYS_SIMDIR/rv64_qsys.v\"  -work rv64_qsys"                                                                                                                                                                                
    return $design_files
  }
  
  proc get_non_duplicate_elab_option {ELAB_OPTIONS NEW_ELAB_OPTION} {
    set IS_DUPLICATE [string first $NEW_ELAB_OPTION $ELAB_OPTIONS]
    if {$IS_DUPLICATE == -1} {
      return $NEW_ELAB_OPTION
    } else {
      return ""
    }
  }
  
  
  proc get_elab_options {SIMULATOR_TOOL_BITNESS} {
    set ELAB_OPTIONS ""
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_mm_bridge_1::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_mm_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_clock_bridge_1::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_iopll_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_jtag_uart_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_reset_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_reset_bridge_1::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_axi_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_clock_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_reset_in::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_clock_in::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_rv64_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    if ![ string match "bit_64" $SIMULATOR_TOOL_BITNESS ] {
    } else {
    }
    return $ELAB_OPTIONS
  }
  
  
  proc get_sim_options {SIMULATOR_TOOL_BITNESS} {
    set SIM_OPTIONS ""
    append SIM_OPTIONS [rv64_qsys_mm_bridge_1::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_mm_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_clock_bridge_1::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_iopll_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_jtag_uart_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_reset_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_reset_bridge_1::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_axi_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_clock_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_reset_in::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_clock_in::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_rv64_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    if ![ string match "bit_64" $SIMULATOR_TOOL_BITNESS ] {
    } else {
    }
    return $SIM_OPTIONS
  }
  
  
  proc get_env_variables {SIMULATOR_TOOL_BITNESS} {
    set ENV_VARIABLES [dict create]
    set LD_LIBRARY_PATH [dict create]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_mm_bridge_1::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_mm_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_clock_bridge_1::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_iopll_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_jtag_uart_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_reset_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_reset_bridge_1::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_axi_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_clock_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_reset_in::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_clock_in::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_rv64_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    dict set ENV_VARIABLES "LD_LIBRARY_PATH" $LD_LIBRARY_PATH
    if ![ string match "bit_64" $SIMULATOR_TOOL_BITNESS ] {
    } else {
    }
    return $ENV_VARIABLES
  }
  
  
  proc get_dpi_libraries {QSYS_SIMDIR} {
    set libraries [dict create]
    set libraries [dict merge $libraries [rv64_qsys_mm_bridge_1::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_mm_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_clock_bridge_1::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_iopll_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_jtag_uart_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_reset_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_reset_bridge_1::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_axi_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_clock_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_reset_in::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_clock_in::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_rv64_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    
    return $libraries
  }
  
}
