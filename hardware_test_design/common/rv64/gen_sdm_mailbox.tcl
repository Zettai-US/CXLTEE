package require -exact qsys 25.1

set output_file [file normalize [file join [file dirname [info script]] \
                                      sdm_mailbox_hw.qsys]]
create_system sdm_mailbox_hw
set_project_property DEVICE_FAMILY "Agilex 7"
set_project_property DEVICE AGIB023R18A1E2VR0

add_instance clock_bridge altera_clock_bridge
set_instance_parameter_value clock_bridge EXPLICIT_CLOCK_RATE 100000000
set_instance_parameter_value clock_bridge NUM_CLOCK_OUTPUTS 1
add_instance reset_bridge altera_reset_bridge
set_instance_parameter_value reset_bridge ACTIVE_LOW_RESET 0
set_instance_parameter_value reset_bridge SYNCHRONOUS_EDGES both
set_instance_parameter_value reset_bridge NUM_RESET_OUTPUTS 1
set_instance_parameter_value reset_bridge USE_RESET_REQUEST 0

add_instance mailbox_core altera_s10_mailbox_client_core
foreach {name value} {
    CMD_FIFO_DEPTH 16 CMD_USE_MEMORY_BLOCKS 1
    RSP_FIFO_DEPTH 16 RSP_USE_MEMORY_BLOCKS 1
    URG_FIFO_DEPTH 4 URG_USE_MEMORY_BLOCKS 1
    HAS_URGENT 0 HAS_STATUS 1 HAS_STREAM 0 STREAM_WIDTH 32 HAS_OFFLOAD 0
} {
    set_instance_parameter_value mailbox_core $name $value
}

add_instance sdm_endpoint altera_config_stream_endpoint
foreach {name value} {
    READY_LATENCY 0 HAS_URGENT 0 HAS_STATUS 1 HAS_STREAM 0
    MAX_SIZE 256 STREAM_WIDTH 32
} {
    set_instance_parameter_value sdm_endpoint $name $value
}

add_connection clock_bridge.out_clk reset_bridge.clk
add_connection clock_bridge.out_clk mailbox_core.clk
add_connection clock_bridge.out_clk sdm_endpoint.clk
add_connection reset_bridge.out_reset mailbox_core.reset
add_connection reset_bridge.out_reset sdm_endpoint.reset
add_connection sdm_endpoint.response mailbox_core.response
add_connection mailbox_core.command sdm_endpoint.command
add_connection mailbox_core.command_status sdm_endpoint.command_status

add_interface clk clock sink
set_interface_property clk EXPORT_OF clock_bridge.in_clk
add_interface reset reset sink
set_interface_property reset EXPORT_OF reset_bridge.in_reset
add_interface avmm avalon slave
set_interface_property avmm EXPORT_OF mailbox_core.avmm
add_interface irq interrupt sender
set_interface_property irq EXPORT_OF mailbox_core.irq

save_system $output_file
