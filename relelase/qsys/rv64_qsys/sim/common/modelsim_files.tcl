source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_in/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_in/sim/common/modelsim_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/common/modelsim_files.tcl]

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
  
  proc get_common_design_files {QSYS_SIMDIR} {
    set design_files [dict create]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_1::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_1::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_iopll_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_jtag_uart_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_1::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_axi_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_in::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_in::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_rv64_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    return $design_files
  }
  
  proc get_design_files {QSYS_SIMDIR} {
    set design_files [list]
    set design_files [concat $design_files [rv64_qsys_mm_bridge_1::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set design_files [concat $design_files [rv64_qsys_mm_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_clock_bridge_1::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set design_files [concat $design_files [rv64_qsys_iopll_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_jtag_uart_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_reset_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_reset_bridge_1::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set design_files [concat $design_files [rv64_qsys_axi_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_clock_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set design_files [concat $design_files [rv64_qsys_reset_in::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set design_files [concat $design_files [rv64_qsys_clock_in::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set design_files [concat $design_files [rv64_qsys_rv64_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    lappend design_files "-makelib altera_merlin_axi_translator_1960 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_translator_1960/sim/rv64_qsys_altera_merlin_axi_translator_1960_ay2hzoq.sv"]\"   -end"                            
    lappend design_files "-makelib altera_merlin_axi_master_ni_1990 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_master_ni_1990/sim/altera_merlin_address_alignment.sv"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_axi_master_ni_1990 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_master_ni_1990/sim/rv64_qsys_altera_merlin_axi_master_ni_1990_gr772qq.sv"]\"   -end"                               
    lappend design_files "-makelib altera_avalon_sc_fifo_1932 \"[normalize_path "$QSYS_SIMDIR/../altera_avalon_sc_fifo_1932/sim/rv64_qsys_altera_avalon_sc_fifo_1932_22gxxgi.v"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_sc_fifo_19100_jxwy52y.v"]\"   -end"          
    lappend design_files "-makelib altera_avalon_st_pipeline_stage_1930 \"[normalize_path "$QSYS_SIMDIR/../altera_avalon_st_pipeline_stage_1930/sim/rv64_qsys_altera_avalon_st_pipeline_stage_1930_oiupeiq.sv"]\"   -end"                   
    lappend design_files "-makelib altera_avalon_st_pipeline_stage_1930 \"[normalize_path "$QSYS_SIMDIR/../altera_avalon_st_pipeline_stage_1930/sim/altera_avalon_st_pipeline_base.v"]\"   -end"                                            
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_19100_j3jfq3y.v"]\"   -end"
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_19100_cwyei6i.v"]\"   -end"
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_19100_4m25ola.v"]\"   -end"
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/altera_merlin_burst_uncompressor.sv"]\"   -end"                                                 
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/altera_merlin_address_alignment.sv"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/compare_eq.sv"]\"   -end"                                                                       
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_response_mem_hebe2zi.sv"]\"   -end"                                                          
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_comp_sel_hebe2zi.sv"]\"   -end"                                                              
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_pri_mux_hebe2zi.sv"]\"   -end"                                                               
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rd_sipo_plus_hebe2zi.sv"]\"   -end"                                                             
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_response_mem_hebe2zi.sv"]\"   -end"                                                          
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_comp_sel_hebe2zi.sv"]\"   -end"                                                              
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_pri_mux_hebe2zi.sv"]\"   -end"                                                               
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/wr_sipo_plus_hebe2zi.sv"]\"   -end"                                                             
    lappend design_files "-makelib altera_merlin_axi_slave_ni_19100 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_19100/sim/rv64_qsys_altera_merlin_axi_slave_ni_19100_hebe2zi.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_x3ssely.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_haytnci.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_uacvalq.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_yt46s7y.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_demultiplexer_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_fcsf3ua.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_ssi2wli.sv"]\"   -end"                                     
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"]\"   -end"                                                             
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_sodvkby.sv"]\"   -end"                                     
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"]\"   -end"                                                             
    lappend design_files "-makelib hs_clk_xer_1940 \"[normalize_path "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/rv64_qsys_hs_clk_xer_1940_nfypmhq.v"]\"   -end"                                                                                   
    lappend design_files "-makelib hs_clk_xer_1940 \"[normalize_path "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/alt_hiconnect_clock_crosser.v"]\"   -end"                                                                                         
    lappend design_files "-makelib hs_clk_xer_1940 \"[normalize_path "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/altera_reset_synchronizer.v"]\"   -end"                                                                                           
    lappend design_files "-makelib hs_clk_xer_1940 \"[normalize_path "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/alt_hiconnect_pipeline_base.v"]\"   -end"                                                                                         
    lappend design_files "-makelib hs_clk_xer_1940 \"[normalize_path "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/altera_std_synchronizer.v"]\"   -end"                                                                                             
    lappend design_files "-makelib altera_mm_interconnect_1920 \"[normalize_path "$QSYS_SIMDIR/../altera_mm_interconnect_1920/sim/rv64_qsys_altera_mm_interconnect_1920_aitkhca.v"]\"   -end"                                               
    lappend design_files "-makelib altera_merlin_master_translator_192 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_master_translator_192/sim/rv64_qsys_altera_merlin_master_translator_192_54w642y.sv"]\"   -end"                      
    lappend design_files "-makelib altera_merlin_slave_translator_191 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_slave_translator_191/sim/rv64_qsys_altera_merlin_slave_translator_191_xg7rzxi.sv"]\"   -end"                         
    lappend design_files "-makelib altera_merlin_master_agent_1930 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_master_agent_1930/sim/rv64_qsys_altera_merlin_master_agent_1930_l64uqry.sv"]\"   -end"                                  
    lappend design_files "-makelib altera_merlin_slave_agent_1930 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_slave_agent_1930/sim/rv64_qsys_altera_merlin_slave_agent_1930_jxauz3i.sv"]\"   -end"                                     
    lappend design_files "-makelib altera_merlin_slave_agent_1930 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_slave_agent_1930/sim/altera_merlin_burst_uncompressor.sv"]\"   -end"                                                     
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_nyi5eca.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_rckup7y.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_router_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_6wsq6zq.sv"]\"   -end"                                                    
    lappend design_files "-makelib altera_merlin_traffic_limiter_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/rv64_qsys_altera_merlin_traffic_limiter_altera_avalon_sc_fifo_1921_bp6geei.v"]\"   -end"    
    lappend design_files "-makelib altera_merlin_traffic_limiter_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/altera_merlin_reorder_memory.sv"]\"   -end"                                                 
    lappend design_files "-makelib altera_merlin_traffic_limiter_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/altera_avalon_st_pipeline_base.v"]\"   -end"                                                
    lappend design_files "-makelib altera_merlin_traffic_limiter_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/rv64_qsys_altera_merlin_traffic_limiter_1921_73kakba.sv"]\"   -end"                         
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/rv64_qsys_altera_merlin_burst_adapter_altera_avalon_st_pipeline_stage_1940_hfb5u2a.v"]\"   -end"
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/rv64_qsys_altera_merlin_burst_adapter_1940_wwudjzi.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_burst_adapter_uncmpr.sv"]\"   -end"                                               
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_burst_adapter_13_1.sv"]\"   -end"                                                 
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_burst_adapter_new.sv"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_incr_burst_converter.sv"]\"   -end"                                                      
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_wrap_burst_converter.sv"]\"   -end"                                                      
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_default_burst_converter.sv"]\"   -end"                                                   
    lappend design_files "-makelib altera_merlin_burst_adapter_1940 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1940/sim/altera_merlin_address_alignment.sv"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_demultiplexer_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_qqjhbzq.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_kvr3iea.sv"]\"   -end"                                     
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"]\"   -end"                                                             
    lappend design_files "-makelib altera_merlin_demultiplexer_1921 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_pec4uua.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_liekoda.sv"]\"   -end"                                     
    lappend design_files "-makelib altera_merlin_multiplexer_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"]\"   -end"                                                             
    lappend design_files "-makelib altera_merlin_width_adapter_1950 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/rv64_qsys_altera_merlin_width_adapter_1950_pde6zqy.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_width_adapter_1950 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_address_alignment.sv"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_width_adapter_1950 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_burst_uncompressor.sv"]\"   -end"                                                 
    lappend design_files "-makelib altera_merlin_width_adapter_1950 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/rv64_qsys_altera_merlin_width_adapter_1950_3qlyaqq.sv"]\"   -end"                               
    lappend design_files "-makelib altera_merlin_width_adapter_1950 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_address_alignment.sv"]\"   -end"                                                  
    lappend design_files "-makelib altera_merlin_width_adapter_1950 \"[normalize_path "$QSYS_SIMDIR/../altera_merlin_width_adapter_1950/sim/altera_merlin_burst_uncompressor.sv"]\"   -end"                                                 
    lappend design_files "-makelib altera_mm_interconnect_1920 \"[normalize_path "$QSYS_SIMDIR/../altera_mm_interconnect_1920/sim/rv64_qsys_altera_mm_interconnect_1920_obnut2y.v"]\"   -end"                                               
    lappend design_files "-makelib altera_reset_controller_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_reset_controller_1922/sim/altera_reset_controller.v"]\"   -end"                                                                   
    lappend design_files "-makelib altera_reset_controller_1922 \"[normalize_path "$QSYS_SIMDIR/../altera_reset_controller_1922/sim/altera_reset_synchronizer.v"]\"   -end"                                                                 
    lappend design_files "-makelib rv64_qsys \"[normalize_path "$QSYS_SIMDIR/rv64_qsys.v"]\"   -end"                                                                                                                                        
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
  
  
  proc normalize_path {FILEPATH} {
      if {[catch { package require fileutil } err]} { 
          return $FILEPATH 
      } 
      set path [fileutil::lexnormalize [file join [pwd] $FILEPATH]]  
      if {[file pathtype $FILEPATH] eq "relative"} { 
          set path [fileutil::relative [pwd] $path] 
      } 
      return $path 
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
