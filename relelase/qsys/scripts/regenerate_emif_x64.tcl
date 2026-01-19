# regenerate_emif_x64.tcl
# TCL script to regenerate EMIF IP for x64 non-ECC DDR4 on IA-780i board
#
# Usage: quartus_sh -t regenerate_emif_x64.tcl
#
# This script creates a new EMIF IP configured for:
# - 64-bit DQ width (x64 non-ECC)
# - 8 DQS pairs
# - 8 DM/DBI pins
# - DDR4-2666 speed

package require -exact qsys 20.0

# Define output directory
set output_dir "/home/victoryang00/firesim_qts/relelase/qsys/emif_x64"
file mkdir $output_dir

# Create new IP instance
create_system emif_x64

# Set device
set_project_property DEVICE_FAMILY "Agilex 7"
set_project_property DEVICE AGIB023R18A1E1V

# Add EMIF DDR4 component
add_instance emif altera_emif_fm

# Configure for x64 non-ECC DDR4
# Protocol
set_instance_parameter_value emif {PROTOCOL_ENUM} {PROTOCOL_DDR4}

# Memory format - discrete components (not DIMM)
set_instance_parameter_value emif {MEM_DDR4_FORMAT_ENUM} {MEM_FORMAT_DISCRETE}

# DQ width - 64-bit for non-ECC
set_instance_parameter_value emif {MEM_DDR4_DQ_WIDTH} {64}
set_instance_parameter_value emif {MEM_DDR4_DQ_PER_DQS} {8}

# Chip select
set_instance_parameter_value emif {MEM_DDR4_DISCRETE_CS_WIDTH} {1}

# Bank addressing
set_instance_parameter_value emif {MEM_DDR4_BANK_ADDR_WIDTH} {2}
set_instance_parameter_value emif {MEM_DDR4_BANK_GROUP_WIDTH} {2}

# Row/Column addressing - 8Gb component
set_instance_parameter_value emif {MEM_DDR4_ROW_ADDR_WIDTH} {16}
set_instance_parameter_value emif {MEM_DDR4_COL_ADDR_WIDTH} {10}

# Timing parameters for DDR4-2666
set_instance_parameter_value emif {MEM_DDR4_SPEEDBIN_ENUM} {DDR4_SPEEDBIN_2666}
set_instance_parameter_value emif {MEM_DDR4_TCL} {19}
set_instance_parameter_value emif {MEM_DDR4_TRCD_NS} {14.25}
set_instance_parameter_value emif {MEM_DDR4_TRP_NS} {14.25}
set_instance_parameter_value emif {MEM_DDR4_TRRD_S_CYC} {4}
set_instance_parameter_value emif {MEM_DDR4_TRRD_L_CYC} {6}
set_instance_parameter_value emif {MEM_DDR4_TFAW_NS} {21.0}
set_instance_parameter_value emif {MEM_DDR4_TWTR_S_CYC} {3}
set_instance_parameter_value emif {MEM_DDR4_TWTR_L_CYC} {9}

# PLL reference clock - 33.33MHz (standard for DDR4)
set_instance_parameter_value emif {PHY_DDR4_MEM_CLK_FREQ_MHZ} {1333.0}
set_instance_parameter_value emif {PHY_DDR4_REF_CLK_FREQ_MHZ} {33.33}

# User clock ratio - 2x PHY clock
set_instance_parameter_value emif {PHY_DDR4_USER_CLK_RATIO} {2}

# DBI mode - Enable DBI for data bus inversion (uses DM pins as DBI)
set_instance_parameter_value emif {PHY_DDR4_DBI_MODE} {DBI_WR_RD}

# Controller ECC - Disabled for x64
set_instance_parameter_value emif {CTRL_DDR4_ECC_EN} {0}
set_instance_parameter_value emif {CTRL_DDR4_ECC_AUTO_CORRECTION_EN} {0}

# Controller settings
set_instance_parameter_value emif {CTRL_DDR4_REORDER_EN} {1}
set_instance_parameter_value emif {CTRL_DDR4_ADDR_ORDER_ENUM} {DDR4_CTRL_ADDR_ORDER_CS_R_B_C_BG}

# AMM interface - 512-bit data width (64 bytes per burst)
# Note: With x64 DQ, data width is 64*8 = 512 bits
set_instance_parameter_value emif {CTRL_DDR4_AVL_PROTOCOL_ENUM} {CTRL_AVL_PROTOCOL_MM}

# Export AMM interface
set_instance_parameter_value emif {CTRL_DDR4_MMR_EN} {0}

# Calibration - use external calibration IP
set_instance_parameter_value emif {PHY_DDR4_CALIBRATION} {SKIP}

# Generate IP
save_system "${output_dir}/emif_x64.ip"

puts "EMIF IP generated at: ${output_dir}/emif_x64.ip"
puts ""
puts "Next steps:"
puts "1. Open Platform Designer (qsys) and load emif_x64.ip"
puts "2. Verify settings and regenerate HDL"
puts "3. Copy generated files to mc_top/emif_ip/"
puts "4. Update mc_top.sv parameters for x64"
puts ""
puts "Or use the GUI to generate EMIF IP:"
puts "  quartus_shw --platform_designer"

