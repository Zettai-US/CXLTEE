# gen_sdm_mailbox.tcl — Generate SDM Mailbox Client IP for Agilex 7
# Usage: quartus_ipgenerate -t gen_sdm_mailbox.tcl
#    or: source this in Platform Designer Tcl console

package require -exact qsys 16.0

create_system sdm_mailbox

set_project_property DEVICE_FAMILY {Agilex 7}
set_project_property DEVICE {AGIB023R18A1E2VR0}

# Mailbox Client IP (altera_s10_mailbox_client supports Agilex 7)
add_instance mbox altera_s10_mailbox_client
set_instance_parameter_value mbox CMD_FIFO_DEPTH 16
set_instance_parameter_value mbox RSP_FIFO_DEPTH 16
set_instance_parameter_value mbox HAS_URGENT 0
set_instance_parameter_value mbox HAS_STATUS 1
set_instance_parameter_value mbox HAS_STREAM 0
set_instance_parameter_value mbox HAS_OFFLOAD 0
set_instance_parameter_value mbox DEBUG 0

# Export interfaces
add_interface clk clock sink
set_interface_property clk EXPORT_OF mbox.in_clk

add_interface reset reset sink
set_interface_property reset EXPORT_OF mbox.in_reset

add_interface avmm avalon end
set_interface_property avmm EXPORT_OF mbox.avmm

add_interface irq interrupt end
set_interface_property irq EXPORT_OF mbox.irq

save_system sdm_mailbox.qsys

# Generate HDL
generate_system sdm_mailbox -synthesis VERILOG -testbench 0
