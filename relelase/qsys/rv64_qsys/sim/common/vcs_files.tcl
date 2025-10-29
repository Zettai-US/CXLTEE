source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_in/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_clock_in/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/common/vcs_files.tcl]
source [file join [file dirname [info script]] ./../../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/common/vcs_files.tcl]

namespace eval rv64_qsys {
  proc get_memory_files {QSYS_SIMDIR} {
    set memory_files [list]
    set memory_files [concat $memory_files [rv64_qsys_axi_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_clock_bridge_1::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_reset_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_reset_in::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_clock_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_iopll_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_rv64_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_reset_bridge_1::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_clock_in::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_mm_bridge_1::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_mm_bridge_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set memory_files [concat $memory_files [rv64_qsys_jtag_uart_0::get_memory_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    return $memory_files
  }
  
  proc get_common_design_files {QSYS_SIMDIR} {
    set design_files [dict create]
    set design_files [dict merge $design_files [rv64_qsys_axi_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_1::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_in::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_iopll_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_rv64_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_1::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_in::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_1::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_jtag_uart_0::get_common_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    return $design_files
  }
  
  proc get_design_files {QSYS_SIMDIR} {
    set design_files [dict create]
    set design_files [dict merge $design_files [rv64_qsys_axi_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_1::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_in::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_iopll_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_rv64_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_reset_bridge_1::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_clock_in::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_1::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_mm_bridge_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set design_files [dict merge $design_files [rv64_qsys_jtag_uart_0::get_design_files "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    dict set design_files "rv64_qsys_altera_merlin_axi_translator_1950_sjnedva.sv"                               "$QSYS_SIMDIR/../altera_merlin_axi_translator_1950/sim/rv64_qsys_altera_merlin_axi_translator_1950_sjnedva.sv"                             
    dict set design_files "altera_merlin_address_alignment.sv"                                                   "$QSYS_SIMDIR/../altera_merlin_axi_master_ni_1980/sim/altera_merlin_address_alignment.sv"                                                  
    dict set design_files "rv64_qsys_altera_merlin_axi_master_ni_1980_4qd7sla.sv"                                "$QSYS_SIMDIR/../altera_merlin_axi_master_ni_1980/sim/rv64_qsys_altera_merlin_axi_master_ni_1980_4qd7sla.sv"                               
    dict set design_files "rv64_qsys_altera_avalon_sc_fifo_1932_w27kryi.v"                                       "$QSYS_SIMDIR/../altera_avalon_sc_fifo_1932/sim/rv64_qsys_altera_avalon_sc_fifo_1932_w27kryi.v"                                            
    dict set design_files "rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_sc_fifo_1990_ijheexq.v"            "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_sc_fifo_1990_ijheexq.v"            
    dict set design_files "rv64_qsys_altera_avalon_st_pipeline_stage_1930_bv2ucky.sv"                            "$QSYS_SIMDIR/../altera_avalon_st_pipeline_stage_1930/sim/rv64_qsys_altera_avalon_st_pipeline_stage_1930_bv2ucky.sv"                       
    dict set design_files "altera_avalon_st_pipeline_base.v"                                                     "$QSYS_SIMDIR/../altera_avalon_st_pipeline_stage_1930/sim/altera_avalon_st_pipeline_base.v"                                                
    dict set design_files "rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_1990_5jnfl4a.v"  "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_1990_5jnfl4a.v"  
    dict set design_files "rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_1990_yyy33gi.v"  "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_1990_yyy33gi.v"  
    dict set design_files "rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_1990_x4gfvni.v"  "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rv64_qsys_altera_merlin_axi_slave_ni_altera_avalon_st_pipeline_stage_1990_x4gfvni.v"  
    dict set design_files "altera_merlin_burst_uncompressor.sv"                                                  "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/altera_merlin_burst_uncompressor.sv"                                                  
    dict set design_files "altera_merlin_address_alignment.sv"                                                   "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/altera_merlin_address_alignment.sv"                                                   
    dict set design_files "compare_eq.sv"                                                                        "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/compare_eq.sv"                                                                        
    dict set design_files "rd_response_mem_ehurlqi.sv"                                                           "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rd_response_mem_ehurlqi.sv"                                                           
    dict set design_files "rd_comp_sel_ehurlqi.sv"                                                               "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rd_comp_sel_ehurlqi.sv"                                                               
    dict set design_files "rd_pri_mux_ehurlqi.sv"                                                                "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rd_pri_mux_ehurlqi.sv"                                                                
    dict set design_files "rd_sipo_plus_ehurlqi.sv"                                                              "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rd_sipo_plus_ehurlqi.sv"                                                              
    dict set design_files "wr_response_mem_ehurlqi.sv"                                                           "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/wr_response_mem_ehurlqi.sv"                                                           
    dict set design_files "wr_comp_sel_ehurlqi.sv"                                                               "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/wr_comp_sel_ehurlqi.sv"                                                               
    dict set design_files "wr_pri_mux_ehurlqi.sv"                                                                "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/wr_pri_mux_ehurlqi.sv"                                                                
    dict set design_files "wr_sipo_plus_ehurlqi.sv"                                                              "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/wr_sipo_plus_ehurlqi.sv"                                                              
    dict set design_files "rv64_qsys_altera_merlin_axi_slave_ni_1990_ehurlqi.sv"                                 "$QSYS_SIMDIR/../altera_merlin_axi_slave_ni_1990/sim/rv64_qsys_altera_merlin_axi_slave_ni_1990_ehurlqi.sv"                                 
    dict set design_files "rv64_qsys_altera_merlin_router_1921_dudx42y.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_dudx42y.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_router_1921_knrxo3i.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_knrxo3i.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_router_1921_drkbhxa.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_drkbhxa.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_router_1921_r4uo7oy.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_r4uo7oy.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_demultiplexer_1921_26jevzq.sv"                                "$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_26jevzq.sv"                               
    dict set design_files "rv64_qsys_altera_merlin_multiplexer_1922_lm3lb4a.sv"                                  "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_lm3lb4a.sv"                                   
    dict set design_files "altera_merlin_arbitrator.sv"                                                          "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"                                                           
    dict set design_files "rv64_qsys_altera_merlin_multiplexer_1922_j5gypda.sv"                                  "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_j5gypda.sv"                                   
    dict set design_files "altera_merlin_arbitrator.sv"                                                          "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"                                                           
    dict set design_files "rv64_qsys_hs_clk_xer_1940_ebkbemi.v"                                                  "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/rv64_qsys_hs_clk_xer_1940_ebkbemi.v"                                                                  
    dict set design_files "alt_hiconnect_clock_crosser.v"                                                        "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/alt_hiconnect_clock_crosser.v"                                                                        
    dict set design_files "altera_reset_synchronizer.v"                                                          "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/altera_reset_synchronizer.v"                                                                          
    dict set design_files "alt_hiconnect_pipeline_base.v"                                                        "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/alt_hiconnect_pipeline_base.v"                                                                        
    dict set design_files "altera_std_synchronizer.v"                                                            "$QSYS_SIMDIR/../hs_clk_xer_1940/sim/altera_std_synchronizer.v"                                                                            
    dict set design_files "rv64_qsys_altera_mm_interconnect_1920_cfk54zi.v"                                      "$QSYS_SIMDIR/../altera_mm_interconnect_1920/sim/rv64_qsys_altera_mm_interconnect_1920_cfk54zi.v"                                          
    dict set design_files "rv64_qsys_altera_merlin_master_translator_192_lykd4la.sv"                             "$QSYS_SIMDIR/../altera_merlin_master_translator_192/sim/rv64_qsys_altera_merlin_master_translator_192_lykd4la.sv"                         
    dict set design_files "rv64_qsys_altera_merlin_slave_translator_191_x56fcki.sv"                              "$QSYS_SIMDIR/../altera_merlin_slave_translator_191/sim/rv64_qsys_altera_merlin_slave_translator_191_x56fcki.sv"                           
    dict set design_files "rv64_qsys_altera_merlin_master_agent_1922_fy3n5ti.sv"                                 "$QSYS_SIMDIR/../altera_merlin_master_agent_1922/sim/rv64_qsys_altera_merlin_master_agent_1922_fy3n5ti.sv"                                 
    dict set design_files "rv64_qsys_altera_merlin_slave_agent_1921_b6r3djy.sv"                                  "$QSYS_SIMDIR/../altera_merlin_slave_agent_1921/sim/rv64_qsys_altera_merlin_slave_agent_1921_b6r3djy.sv"                                   
    dict set design_files "altera_merlin_burst_uncompressor.sv"                                                  "$QSYS_SIMDIR/../altera_merlin_slave_agent_1921/sim/altera_merlin_burst_uncompressor.sv"                                                   
    dict set design_files "rv64_qsys_altera_merlin_router_1921_gax7yjq.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_gax7yjq.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_router_1921_4vhu66y.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_4vhu66y.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_router_1921_6lyxb4q.sv"                                       "$QSYS_SIMDIR/../altera_merlin_router_1921/sim/rv64_qsys_altera_merlin_router_1921_6lyxb4q.sv"                                             
    dict set design_files "rv64_qsys_altera_merlin_traffic_limiter_altera_avalon_sc_fifo_1921_6ra6gnq.v"         "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/rv64_qsys_altera_merlin_traffic_limiter_altera_avalon_sc_fifo_1921_6ra6gnq.v"      
    dict set design_files "altera_merlin_reorder_memory.sv"                                                      "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/altera_merlin_reorder_memory.sv"                                                   
    dict set design_files "altera_avalon_st_pipeline_base.v"                                                     "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/altera_avalon_st_pipeline_base.v"                                                  
    dict set design_files "rv64_qsys_altera_merlin_traffic_limiter_1921_4i7wa5i.sv"                              "$QSYS_SIMDIR/../altera_merlin_traffic_limiter_1921/sim/rv64_qsys_altera_merlin_traffic_limiter_1921_4i7wa5i.sv"                           
    dict set design_files "rv64_qsys_altera_merlin_burst_adapter_altera_avalon_st_pipeline_stage_1932_3lbjpri.v" "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/rv64_qsys_altera_merlin_burst_adapter_altera_avalon_st_pipeline_stage_1932_3lbjpri.v"
    dict set design_files "rv64_qsys_altera_merlin_burst_adapter_1932_4ivjqxy.sv"                                "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/rv64_qsys_altera_merlin_burst_adapter_1932_4ivjqxy.sv"                               
    dict set design_files "altera_merlin_burst_adapter_uncmpr.sv"                                                "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_merlin_burst_adapter_uncmpr.sv"                                               
    dict set design_files "altera_merlin_burst_adapter_13_1.sv"                                                  "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_merlin_burst_adapter_13_1.sv"                                                 
    dict set design_files "altera_merlin_burst_adapter_new.sv"                                                   "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_merlin_burst_adapter_new.sv"                                                  
    dict set design_files "altera_incr_burst_converter.sv"                                                       "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_incr_burst_converter.sv"                                                      
    dict set design_files "altera_wrap_burst_converter.sv"                                                       "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_wrap_burst_converter.sv"                                                      
    dict set design_files "altera_default_burst_converter.sv"                                                    "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_default_burst_converter.sv"                                                   
    dict set design_files "altera_merlin_address_alignment.sv"                                                   "$QSYS_SIMDIR/../altera_merlin_burst_adapter_1932/sim/altera_merlin_address_alignment.sv"                                                  
    dict set design_files "rv64_qsys_altera_merlin_demultiplexer_1921_k645gia.sv"                                "$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_k645gia.sv"                               
    dict set design_files "rv64_qsys_altera_merlin_multiplexer_1922_f4omsxq.sv"                                  "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_f4omsxq.sv"                                   
    dict set design_files "altera_merlin_arbitrator.sv"                                                          "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"                                                           
    dict set design_files "rv64_qsys_altera_merlin_demultiplexer_1921_tz6jvjy.sv"                                "$QSYS_SIMDIR/../altera_merlin_demultiplexer_1921/sim/rv64_qsys_altera_merlin_demultiplexer_1921_tz6jvjy.sv"                               
    dict set design_files "rv64_qsys_altera_merlin_multiplexer_1922_bw6l42i.sv"                                  "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/rv64_qsys_altera_merlin_multiplexer_1922_bw6l42i.sv"                                   
    dict set design_files "altera_merlin_arbitrator.sv"                                                          "$QSYS_SIMDIR/../altera_merlin_multiplexer_1922/sim/altera_merlin_arbitrator.sv"                                                           
    dict set design_files "rv64_qsys_altera_merlin_width_adapter_1940_ahu7s2q.sv"                                "$QSYS_SIMDIR/../altera_merlin_width_adapter_1940/sim/rv64_qsys_altera_merlin_width_adapter_1940_ahu7s2q.sv"                               
    dict set design_files "altera_merlin_address_alignment.sv"                                                   "$QSYS_SIMDIR/../altera_merlin_width_adapter_1940/sim/altera_merlin_address_alignment.sv"                                                  
    dict set design_files "altera_merlin_burst_uncompressor.sv"                                                  "$QSYS_SIMDIR/../altera_merlin_width_adapter_1940/sim/altera_merlin_burst_uncompressor.sv"                                                 
    dict set design_files "rv64_qsys_altera_merlin_width_adapter_1940_a4n5g6y.sv"                                "$QSYS_SIMDIR/../altera_merlin_width_adapter_1940/sim/rv64_qsys_altera_merlin_width_adapter_1940_a4n5g6y.sv"                               
    dict set design_files "altera_merlin_address_alignment.sv"                                                   "$QSYS_SIMDIR/../altera_merlin_width_adapter_1940/sim/altera_merlin_address_alignment.sv"                                                  
    dict set design_files "altera_merlin_burst_uncompressor.sv"                                                  "$QSYS_SIMDIR/../altera_merlin_width_adapter_1940/sim/altera_merlin_burst_uncompressor.sv"                                                 
    dict set design_files "rv64_qsys_altera_mm_interconnect_1920_u5oryiq.v"                                      "$QSYS_SIMDIR/../altera_mm_interconnect_1920/sim/rv64_qsys_altera_mm_interconnect_1920_u5oryiq.v"                                          
    dict set design_files "altera_reset_controller.v"                                                            "$QSYS_SIMDIR/../altera_reset_controller_1922/sim/altera_reset_controller.v"                                                               
    dict set design_files "altera_reset_synchronizer.v"                                                          "$QSYS_SIMDIR/../altera_reset_controller_1922/sim/altera_reset_synchronizer.v"                                                             
    dict set design_files "rv64_qsys.v"                                                                          "$QSYS_SIMDIR/rv64_qsys.v"                                                                                                                 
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
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_axi_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_clock_bridge_1::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_reset_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_reset_in::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_clock_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_iopll_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_rv64_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_reset_bridge_1::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_clock_in::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_mm_bridge_1::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_mm_bridge_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    append ELAB_OPTIONS [get_non_duplicate_elab_option $ELAB_OPTIONS [rv64_qsys_jtag_uart_0::get_elab_options $SIMULATOR_TOOL_BITNESS]]
    if ![ string match "bit_64" $SIMULATOR_TOOL_BITNESS ] {
    } else {
    }
    return $ELAB_OPTIONS
  }
  
  
  proc get_sim_options {SIMULATOR_TOOL_BITNESS} {
    set SIM_OPTIONS ""
    append SIM_OPTIONS [rv64_qsys_axi_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_clock_bridge_1::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_reset_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_reset_in::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_clock_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_iopll_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_rv64_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_reset_bridge_1::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_clock_in::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_mm_bridge_1::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_mm_bridge_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    append SIM_OPTIONS [rv64_qsys_jtag_uart_0::get_sim_options $SIMULATOR_TOOL_BITNESS]
    if ![ string match "bit_64" $SIMULATOR_TOOL_BITNESS ] {
    } else {
    }
    return $SIM_OPTIONS
  }
  
  
  proc get_env_variables {SIMULATOR_TOOL_BITNESS} {
    set ENV_VARIABLES [dict create]
    set LD_LIBRARY_PATH [dict create]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_axi_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_clock_bridge_1::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_reset_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_reset_in::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_clock_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_iopll_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_rv64_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_reset_bridge_1::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_clock_in::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_mm_bridge_1::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_mm_bridge_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    set LD_LIBRARY_PATH [dict merge $LD_LIBRARY_PATH [dict get [rv64_qsys_jtag_uart_0::get_env_variables $SIMULATOR_TOOL_BITNESS] "LD_LIBRARY_PATH"]]
    dict set ENV_VARIABLES "LD_LIBRARY_PATH" $LD_LIBRARY_PATH
    if ![ string match "bit_64" $SIMULATOR_TOOL_BITNESS ] {
    } else {
    }
    return $ENV_VARIABLES
  }
  
  
  proc get_dpi_libraries {QSYS_SIMDIR} {
    set libraries [dict create]
    set libraries [dict merge $libraries [rv64_qsys_axi_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_axi_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_clock_bridge_1::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_1/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_reset_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_reset_in::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_in/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_clock_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_iopll_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_iopll_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_rv64_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_rv64_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_reset_bridge_1::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_reset_bridge_1/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_clock_in::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_clock_in/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_mm_bridge_1::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_1/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_mm_bridge_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_mm_bridge_0/sim/"]]
    set libraries [dict merge $libraries [rv64_qsys_jtag_uart_0::get_dpi_libraries "$QSYS_SIMDIR/../../ip/rv64_qsys/rv64_qsys_jtag_uart_0/sim/"]]
    
    return $libraries
  }
  
}
