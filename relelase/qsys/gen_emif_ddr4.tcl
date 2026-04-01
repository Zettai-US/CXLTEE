# gen_emif_ddr4.tcl - Generate DDR4 EMIF IP for IA-780i CXL TEE design
#
# Usage: $QUARTUS_ROOTDIR/../qsys/bin/qsys-script \
#          --quartus-project=rv64_cxl_full --script=gen_emif_ddr4.tcl
#        $QUARTUS_ROOTDIR/../qsys/bin/qsys-generate emif_ddr4.ip \
#          --synthesis=VERILOG --quartus-project=rv64_cxl_full

package require -exact qsys 24.1

create_system emif_ddr4

add_instance emif_0 emif_io96b_ddr4dimm

# DDR4-3200, single rank SODIMM
set_instance_parameter_value emif_0 MEM_SPEEDBIN "3200W"
set_instance_parameter_value emif_0 MEM_CHANNEL_CS_WIDTH 1

# x64 data width (8 DQS groups x 8 DQ per group), no ECC
set_instance_parameter_value emif_0 MEM_CHANNEL_DATA_DQ_WIDTH 64
set_instance_parameter_value emif_0 MEM_CHANNEL_ECC_DQ_WIDTH 0
set_instance_parameter_value emif_0 MEM_DIE_DQ_WIDTH 16
set_instance_parameter_value emif_0 MEM_DQ_PER_DQS 8

# Single channel
set_instance_parameter_value emif_0 MEM_NUM_CHANNELS 1

# Auto-export all interfaces (mem_0, s0_axi4, emif_usr_clk, etc.)
set_instance_property emif_0 AUTO_EXPORT 1

save_system emif_ddr4.ip
