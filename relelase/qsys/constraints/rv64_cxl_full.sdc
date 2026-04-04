# rv64_cxl_full.sdc - Timing constraints for rv64_cxl_fpga_top on IA-780i
# Adapted from reference cxltyp2_ed.sdc (EMIF clocks removed, no DDR4)

#-----------------------------------------------
# Create Input Clocks
#-----------------------------------------------

#-----------------------------------------------
# Create generated clocks
#-----------------------------------------------

#-------------------------------------------------
# JTAG Timing Constraints
#-------------------------------------------------

set_time_format -unit ns -decimal_places 3

proc set_jtag_timing_constraints { } {

   set use_fitter_specific_constraint 1
   set_jtag_timing_spec_for_timing_analysis
}

proc set_default_quartus_fit_timing_directive { } {
   set jtag_33Mhz_t_period 30

   create_clock -name {altera_reserved_tck} -period $jtag_33Mhz_t_period [get_ports {altera_reserved_tck}]
   set_clock_groups -asynchronous -group {altera_reserved_tck}

   set_max_delay -to [get_ports { altera_reserved_tdo } ] 0
}

proc set_jtag_timing_spec_for_timing_analysis { } {
   derive_clock_uncertainty

   set_tck_timing_spec
   set_tms_timing_spec

   set tdi_is_driven_by_blaster 1

   if { $tdi_is_driven_by_blaster } {
      set_tdi_timing_spec_when_driven_by_blaster
   } else {
      set_tdi_timing_spec_when_driven_by_device
   }

   set tdo_drive_blaster 1

   if { $tdo_drive_blaster } {
      set_tdo_timing_spec_when_drive_blaster
   } else {
      set_tdo_timing_spec_when_drive_device
   }

   set_optional_ntrst_timing_spec

   set_false_path -from [get_ports {altera_reserved_tdi}] -to [get_ports {altera_reserved_tdo}]
   if { [get_collection_size [get_registers -nowarn *~jtag_reg]] > 0 } {
      set_false_path -from [get_registers *~jtag_reg] -to [get_ports {altera_reserved_tdo}]
   }
}

proc set_tck_timing_spec { } {
   set ub1_t_period 166.666
   set ub2_default_t_period 41.666
   set ub2_safe_t_period 62.5

   set tck_t_period $ub2_safe_t_period

   create_clock -name {altera_reserved_tck} -period $tck_t_period  [get_ports {altera_reserved_tck}]
   set_clock_groups -asynchronous -group {altera_reserved_tck}
}

proc get_tck_delay_max { } {
   set tck_blaster_tco_max 14.603
   set tck_cable_max 11.627

   set tck_header_trace_max 0.5

   return [expr $tck_blaster_tco_max + $tck_cable_max + $tck_header_trace_max]
}

proc get_tck_delay_min { } {
   set tck_blaster_tco_min 14.603
   set tck_cable_min 10.00

   set tck_header_trace_min 0.1

   return [expr $tck_blaster_tco_min + $tck_cable_min + $tck_header_trace_min]
}

proc set_tms_timing_spec { } {
   set tms_blaster_tco_max 9.468
   set tms_blaster_tco_min 9.468

   set tms_cable_max 11.627
   set tms_cable_min 10.0

   set tms_header_trace_max 0.5
   set tms_header_trace_min 0.1

   set tms_in_max [expr $tms_cable_max + $tms_header_trace_max + $tms_blaster_tco_max - [get_tck_delay_min]]
   set tms_in_min [expr $tms_cable_min + $tms_header_trace_min + $tms_blaster_tco_min - [get_tck_delay_max]]

   set_input_delay -add_delay -clock_fall -clock altera_reserved_tck -max $tms_in_max [get_ports {altera_reserved_tms}]
   set_input_delay -add_delay -clock_fall -clock altera_reserved_tck -min $tms_in_min [get_ports {altera_reserved_tms}]
}

proc set_tdi_timing_spec_when_driven_by_blaster { } {
   set tdi_blaster_tco_max 8.551
   set tdi_blaster_tco_min 8.551

   set tdi_cable_max 11.627
   set tdi_cable_min 10.0

   set tdi_header_trace_max 0.5
   set tdi_header_trace_min 0.1

   set tdi_in_max [expr $tdi_cable_max + $tdi_header_trace_max + $tdi_blaster_tco_max - [get_tck_delay_min]]
   set tdi_in_min [expr $tdi_cable_min + $tdi_header_trace_min + $tdi_blaster_tco_min - [get_tck_delay_max]]

   set_input_delay -add_delay -clock_fall -clock altera_reserved_tck -max $tdi_in_max [get_ports {altera_reserved_tdi}]
   set_input_delay -add_delay -clock_fall -clock altera_reserved_tck -min $tdi_in_min [get_ports {altera_reserved_tdi}]
}

proc set_tdi_timing_spec_when_driven_by_device { } {
   set previous_device_tdo_tco_max 10.0
   set previous_device_tdo_tco_min 10.0

   set tdi_trace_max 0.5
   set tdi_trace_min 0.1

   set tdi_in_max [expr $previous_device_tdo_tco_max + $tdi_trace_max - [get_tck_delay_min]]
   set tdi_in_min [expr $previous_device_tdo_tco_min + $tdi_trace_min - [get_tck_delay_max]]

   set_input_delay -add_delay -clock_fall -clock altera_reserved_tck -max $tdi_in_max [get_ports {altera_reserved_tdi}]
   set_input_delay -add_delay -clock_fall -clock altera_reserved_tck -min $tdi_in_min [get_ports {altera_reserved_tdi}]
}

proc set_tdo_timing_spec_when_drive_blaster { } {
   set tdo_blaster_tsu 5.831
   set tdo_blaster_th -1.651

   set tdo_cable_max 11.627
   set tdo_cable_min 10.0

   set tdo_header_trace_max 0.5
   set tdo_header_trace_min 0.1

   set tdo_out_max [expr $tdo_cable_max + $tdo_header_trace_max + $tdo_blaster_tsu + [get_tck_delay_max]]
   set tdo_out_min [expr $tdo_cable_min + $tdo_header_trace_min - $tdo_blaster_th + [get_tck_delay_min]]

   set_output_delay -add_delay -clock_fall -clock altera_reserved_tck -max $tdo_out_max [get_ports {altera_reserved_tdo}]
   set_output_delay -add_delay -clock_fall -clock altera_reserved_tck -min $tdo_out_min [get_ports {altera_reserved_tdo}]
}

proc set_tdo_timing_spec_when_drive_device { } {
   set next_device_tdi_tco_max 10.0
   set next_device_tdi_tco_min 10.0

   set tdo_trace_max 0.5
   set tdo_trace_min 0.1

   set tdo_out_max [expr $next_device_tdi_tco_max + $tdo_trace_max + [get_tck_delay_max]]
   set tdo_out_min [expr $next_device_tdi_tco_min + $tdo_trace_min + [get_tck_delay_min]]

   set_output_delay -add_delay -clock altera_reserved_tck -max $tdo_out_max [get_ports {altera_reserved_tdo}]
   set_output_delay -add_delay -clock altera_reserved_tck -min $tdo_out_min [get_ports {altera_reserved_tdo}]
}

proc set_optional_ntrst_timing_spec { } {
   if { [get_collection_size [get_ports -nowarn {altera_reserved_ntrst}]] > 0 } {
      set_false_path -from [get_ports {altera_reserved_ntrst}]
   }
}

if { [get_collection_size [get_ports -nowarn {altera_reserved_tck}]] > 0 } {
   set_jtag_timing_constraints
   if {[string equal quartus_sta $::TimeQuestInfo(nameofexecutable)]} {
      post_message -type warning "The CXL IP Example Design is using default JTAG timing constraints. For correct hardware behavior, review the timing constraints for your JTAG topology and clock speed."
   }
}

#-----------------------------------------------
# CXL IP Clock Derivation (wildcard paths resolve regardless of top-level entity)
#-----------------------------------------------

set pld_clk      [get_clocks *|cxl_ip|rtile_cxl_ip.coreclkout_hip]
set side_hip_clk [get_clocks *|cxl_ip|rtile_cxl_ip.pld_clkout_slow]
set cam_clk      [get_clocks *|cxl_t2ip_sip_top|gen_clkrst|cxl_memexp_sip_clkgen|rnr_ial_sip_clkgen_pll_cam_clk]
set sbr_clk      [get_clocks *|cxl_t2ip_sip_top|gen_clkrst|cxl_memexp_sip_clkgen|rnr_ial_sip_clkgen_pll_sbr_clk]
set tck [get_clocks altera_reserved_tck]

#-----------------------------------------------
# Synchronizer Constraints
#-----------------------------------------------
proc apply_sdc_synchronizer_nocut__to_node {to_node_list} {
   set num_to_node_list [get_collection_size $to_node_list]
   if { $num_to_node_list > 0} {
      set_max_delay -to $to_node_list 100
      set_min_delay -to $to_node_list -100
   }
}

proc apply_sdc_pre_synchronizer_nocut_data__din_s1 {entity_name} {
   foreach each_inst [get_entity_instances $entity_name] {
      set to_node_list [get_keepers -nowarn $each_inst|din_s1]
      apply_sdc_synchronizer_nocut__to_node $to_node_list
      }
   }

apply_sdc_pre_synchronizer_nocut_data__din_s1 *synchronizer_nocut

#-----------------------------------------------
# Clock Uncertainty
#-----------------------------------------------
derive_clock_uncertainty

#-----------------------------------------------
# Asynchronous Clock Groups (no EMIF clocks - no DDR4 in our design)
#-----------------------------------------------

set_clock_groups -asynchronous -group $pld_clk -group $cam_clk -group $sbr_clk -group $tck -group $side_hip_clk

#-----------------------------------------------
# Fitter Overconstrain (0.2ns setup uncertainty during P&R)
#-----------------------------------------------

if {![is_post_route]} {
   set_clock_uncertainty -setup -add -from $pld_clk 0.1ns
}

#-----------------------------------------------
# False Paths - Reset and Serial Interfaces
#-----------------------------------------------
set_false_path -from [get_ports {pin_perst_n}]
set_false_path -from [get_ports {sys_resetn}]

set_false_path -from [get_ports {cxl_rx_n[*] cxl_rx_p[*]}]
set_false_path -to   [get_ports {cxl_tx_n[*] cxl_tx_p[*]}]

#-----------------------------------------------
# DCFIFO Constraints
#-----------------------------------------------
proc apply_sdc_dcfifo {hier_path} {
apply_sdc_dcfifo_rdptr $hier_path
apply_sdc_dcfifo_wrptr $hier_path
}

proc apply_sdc_dcfifo_for_ptrs {from_node_list to_node_list} {
set_max_skew -from $from_node_list -to $to_node_list -get_skew_value_from_clock_period src_clock_period -skew_value_multiplier 0.8
if { ![string equal "quartus_syn" $::TimeQuestInfo(nameofexecutable)] } {
set_net_delay -from $from_node_list -to $to_node_list -max -get_value_from_clock_period dst_clock_period -value_multiplier 0.8
}
set_max_delay -from $from_node_list -to $to_node_list 100
set_min_delay -from $from_node_list -to $to_node_list -100
}

proc apply_sdc_dcfifo_mstable_delay {from_node_list to_node_list} {
if { ![string equal "quartus_syn" $::TimeQuestInfo(nameofexecutable)] } {
set_net_delay -from $from_node_list -to $to_node_list -max -get_value_from_clock_period dst_clock_period -value_multiplier 0.8
}
}

proc apply_sdc_dcfifo_rdptr {hier_path} {
set from_node_list [get_keepers $hier_path|dcfifo_component|auto_generated|*rdptr_g*]
set to_node_list [get_keepers $hier_path|dcfifo_component|auto_generated|ws_dgrp|dffpipe*|dffe*]
apply_sdc_dcfifo_for_ptrs $from_node_list $to_node_list
set from_node_mstable_list [get_keepers $hier_path|dcfifo_component|auto_generated|ws_dgrp|dffpipe*|dffe*]
set to_node_mstable_list [get_keepers $hier_path|dcfifo_component|auto_generated|ws_dgrp|dffpipe*|dffe*]
apply_sdc_dcfifo_mstable_delay $from_node_mstable_list $to_node_mstable_list
}

proc apply_sdc_dcfifo_wrptr {hier_path} {
set from_node_list [get_keepers $hier_path|dcfifo_component|auto_generated|delayed_wrptr_g*]
set to_node_list [get_keepers $hier_path|dcfifo_component|auto_generated|rs_dgwp|dffpipe*|dffe*]
apply_sdc_dcfifo_for_ptrs $from_node_list $to_node_list
set from_node_mstable_list [get_keepers $hier_path|dcfifo_component|auto_generated|rs_dgwp|dffpipe*|dffe*]
set to_node_mstable_list [get_keepers $hier_path|dcfifo_component|auto_generated|rs_dgwp|dffpipe*|dffe*]
apply_sdc_dcfifo_mstable_delay $from_node_mstable_list $to_node_mstable_list
}

proc apply_sdc_pre_dcfifo {entity_name} {
set inst_list [get_entity_instances $entity_name]
foreach each_inst $inst_list {
        apply_sdc_dcfifo ${each_inst}
    }
}

#-----------------------------------------------
# CDC: sys_clk (refclk4, 156.25 MHz) for Rocket + crypto
#-----------------------------------------------
create_clock -name sys_clk -period 6.400 [get_ports {refclk4}]

# refclk4 also feeds the CXL IP PLL as a reference, creating
# rnr_ial_sip_clkgen_pll_refclk on the same physical net.
# Group both names together and declare async to ALL CXL IP clocks.
set refclk [get_clocks -nowarn *|rnr_ial_sip_clkgen_pll_refclk]

set_clock_groups -asynchronous \
    -group [get_clocks {sys_clk}] \
    -group $pld_clk \
    -group $sbr_clk \
    -group $cam_clk \
    -group $side_hip_clk

if { [get_collection_size $refclk] > 0 } {
    set_clock_groups -asynchronous \
        -group $refclk \
        -group $pld_clk \
        -group $sbr_clk
}

#-----------------------------------------------
# Internal Oscillator (altera_int_osc_clk) - asynchronous to all design clocks.
# Used by CXL IP housekeeping (reset controller, init sequencing).
# nInit_done feeds init_done_s_sync inside the IP — a proper 2-stage
# synchronizer — so the recovery check on that path is meaningless.
#-----------------------------------------------
set int_osc [get_clocks -nowarn {altera_int_osc_clk}]
if { [get_collection_size $int_osc] > 0 } {
    set_clock_groups -asynchronous \
        -group $int_osc \
        -group [get_clocks {sys_clk}] \
        -group $pld_clk \
        -group $cam_clk \
        -group $sbr_clk \
        -group $side_hip_clk
    if { [get_collection_size $refclk] > 0 } {
        set_clock_groups -asynchronous -group $int_osc -group $refclk
    }
}

#-----------------------------------------------
# DDR4 EMIF clock domains (asynchronous to CXL and sys_clk)
#-----------------------------------------------
# EMIF user clock and PHY clock are generated by the EMIF PLL,
# asynchronous to both CXL IP clocks and sys_clk.
# The AXI-to-AVMM adapters operate in ip2hdm_clk domain;
# the EMIF user interface runs on emif_usr_clk.
set_clock_groups -asynchronous \
    -group [get_clocks {*u_emif|emif_ddr4_core_usr_clk}] \
    -group $pld_clk \
    -group [get_clocks sys_clk]

# EMIF PHY clocks are also asynchronous to fabric clocks
set_clock_groups -asynchronous \
    -group [get_clocks {*u_emif|emif_ddr4_phy_clk*}] \
    -group $pld_clk \
    -group [get_clocks sys_clk]

#-----------------------------------------------
# DCFIFO constraints for AXI4 async bridge
#-----------------------------------------------
apply_sdc_pre_dcfifo fifo2_top

#-----------------------------------------------
# Key synchronizer false paths (quasi-static data)
#-----------------------------------------------
set_false_path -from [get_keepers {*u_key_sync|k1_key_dst[*]}]
set_false_path -from [get_keepers {*u_key_sync|k1_iv_dst[*]}]
set_false_path -from [get_keepers {*u_key_sync|k2_key_dst[*]}]
set_false_path -from [get_keepers {*u_key_sync|k2_iv_dst[*]}]

# 2-flop synchronizer on keys_valid
set_max_delay -from [get_keepers {*u_key_sync|keys_valid_meta}] \
              -to   [get_keepers {*u_key_sync|keys_valid_sync}] 100
set_min_delay -from [get_keepers {*u_key_sync|keys_valid_meta}] \
              -to   [get_keepers {*u_key_sync|keys_valid_sync}] -100

#-----------------------------------------------
# DMA MMIO toggle CDC (sys_clk → ip2hdm_clk)
# Data is quasi-static: latched on sys_clk, held stable while
# toggle propagates through 3-stage synchronizer dma_wr_sync.
#-----------------------------------------------
set_false_path -from [get_keepers {dma_wr_data_lat[*]}]
set_false_path -from [get_keepers {dma_wr_addr_lat[*]}]

#-----------------------------------------------
# Mailbox TX toggle CDC (sys_clk → ip2cafu_avmm_clk)
# Same pattern: data latched, toggle handshake guarantees stability.
#-----------------------------------------------
set_false_path -from [get_keepers {tx_data_lat[*]}]
