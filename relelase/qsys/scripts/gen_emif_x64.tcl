# gen_emif_x64.tcl - Generate EMIF IP for x64 non-ECC DDR4
# Usage: /opt/altera_pro/25.1/qsys/bin/qsys-script --script=gen_emif_x64.tcl --new-quartus-project=emif_x64_proj
#
# This creates emif_x64.ip configured for IA-780i board with x64 DDR4

# Package require removed - qsys-script auto-loads in Quartus 25.1

# Create new system
create_system emif_x64

# Set device family
set_project_property DEVICE_FAMILY "Agilex 7"
set_project_property DEVICE "AGIB023R18A1E1V"
set_project_property DEVICE_SPEEDGRADE "1"

# Add EMIF instance
add_instance emif altera_emif_fm 24.1

# ============================================================
# Memory Protocol Settings
# ============================================================
set_instance_parameter_value emif PROTOCOL_ENUM {PROTOCOL_DDR4}

# ============================================================
# Memory Device Settings - x64 non-ECC
# ============================================================
set_instance_parameter_value emif MEM_DDR4_FORMAT_ENUM {MEM_FORMAT_DISCRETE}
set_instance_parameter_value emif MEM_DDR4_DQ_WIDTH {64}
set_instance_parameter_value emif MEM_DDR4_DQ_PER_DQS {8}

# Addressing - 16GB per channel (2x 8Gb components per rank)
set_instance_parameter_value emif MEM_DDR4_ROW_ADDR_WIDTH {17}
set_instance_parameter_value emif MEM_DDR4_COL_ADDR_WIDTH {10}
set_instance_parameter_value emif MEM_DDR4_BANK_ADDR_WIDTH {2}
set_instance_parameter_value emif MEM_DDR4_BANK_GROUP_WIDTH {2}

# Chip select
set_instance_parameter_value emif MEM_DDR4_DISCRETE_CS_WIDTH {1}
set_instance_parameter_value emif MEM_DDR4_RANKS_PER_DIMM {1}

# ============================================================
# Timing Parameters - DDR4-2666
# ============================================================
set_instance_parameter_value emif MEM_DDR4_SPEEDBIN_ENUM {DDR4_SPEEDBIN_2666}
set_instance_parameter_value emif MEM_DDR4_TCL {19}
set_instance_parameter_value emif MEM_DDR4_WTCL {14}
set_instance_parameter_value emif MEM_DDR4_TRCD_NS {14.25}
set_instance_parameter_value emif MEM_DDR4_TRP_NS {14.25}
set_instance_parameter_value emif MEM_DDR4_TRFC_NS {350.0}
set_instance_parameter_value emif MEM_DDR4_TRAS_NS {32.0}
set_instance_parameter_value emif MEM_DDR4_TREFI_US {7.8}

# ============================================================
# PHY Settings
# ============================================================
set_instance_parameter_value emif PHY_DDR4_MEM_CLK_FREQ_MHZ {1333.0}
set_instance_parameter_value emif PHY_DDR4_REF_CLK_FREQ_MHZ {33.333}
set_instance_parameter_value emif PHY_DDR4_USER_CLK_RATIO {2}
set_instance_parameter_value emif PHY_DDR4_DEFAULT_IO {true}
set_instance_parameter_value emif PHY_DDR4_DEFAULT_REF_CLK_FREQ {true}

# DBI mode - enable DBI using DM pins
set_instance_parameter_value emif PHY_DDR4_DBI_MODE {DBI_WR_RD}

# ============================================================
# Controller Settings - No ECC
# ============================================================
set_instance_parameter_value emif CTRL_DDR4_ECC_EN {false}
set_instance_parameter_value emif CTRL_DDR4_ECC_AUTO_CORRECTION_EN {false}
set_instance_parameter_value emif CTRL_DDR4_REORDER_EN {true}
set_instance_parameter_value emif CTRL_DDR4_ADDR_ORDER_ENUM {DDR4_CTRL_ADDR_ORDER_CS_R_B_C_BG}

# AMM interface
set_instance_parameter_value emif CTRL_DDR4_AVL_PROTOCOL_ENUM {CTRL_AVL_PROTOCOL_MM}

# ============================================================
# Export interfaces
# ============================================================
add_interface pll_ref_clk clock sink
set_interface_property pll_ref_clk EXPORT_OF emif.pll_ref_clk

add_interface emif_usr_clk clock source
set_interface_property emif_usr_clk EXPORT_OF emif.emif_usr_clk

add_interface emif_usr_reset_n reset source
set_interface_property emif_usr_reset_n EXPORT_OF emif.emif_usr_reset_n

add_interface mem conduit end
set_interface_property mem EXPORT_OF emif.mem

add_interface oct conduit end
set_interface_property oct EXPORT_OF emif.oct

add_interface status conduit end
set_interface_property status EXPORT_OF emif.status

add_interface ctrl_amm_0 avalon slave
set_interface_property ctrl_amm_0 EXPORT_OF emif.ctrl_amm_0

add_interface emif_calbus conduit end
set_interface_property emif_calbus EXPORT_OF emif.emif_calbus

add_interface local_reset_req conduit end
set_interface_property local_reset_req EXPORT_OF emif.local_reset_req

add_interface local_reset_status conduit end
set_interface_property local_reset_status EXPORT_OF emif.local_reset_status

add_interface pll_locked conduit end
set_interface_property pll_locked EXPORT_OF emif.pll_locked

# ============================================================
# Save and generate
# ============================================================
set output_dir [file dirname [info script]]/../emif_x64
file mkdir $output_dir

save_system "${output_dir}/emif_x64.ip"

puts "============================================================"
puts "EMIF x64 non-ECC IP generated: ${output_dir}/emif_x64.ip"
puts "============================================================"
puts ""
puts "Key parameters:"
puts "  DQ Width:      64 bits (non-ECC)"
puts "  DQS Pairs:     8"
puts "  DBI/DM Pins:   8"
puts "  Data Width:    512 bits (Avalon-MM)"
puts "  Memory Clock:  1333 MHz (DDR4-2666)"
puts ""
puts "To generate HDL files, run:"
puts "  qsys-generate ${output_dir}/emif_x64.ip --synthesis=VERILOG"
puts ""
