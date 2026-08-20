package require -exact qsys 25.1

# qsys-script rewrites [info script] to "." when a Quartus project is supplied,
# so deriving the destination from it silently writes into the caller's CWD.
# This generator is invoked from the repository root by the build tooling.
set output_file hardware_test_design/common/rv64/sdm_mailbox_hw.qsys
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

add_instance mailbox altera_s10_mailbox_client
foreach {name value} {
    CMD_FIFO_DEPTH 32 CMD_USE_MEMORY_BLOCKS 1
    RSP_FIFO_DEPTH 32 RSP_USE_MEMORY_BLOCKS 1
    URG_FIFO_DEPTH 4 URG_USE_MEMORY_BLOCKS 1
    HAS_URGENT 0 HAS_STATUS 1 HAS_STREAM 0 STREAM_WIDTH 32
    HAS_OFFLOAD 1 CRYPTO_MEMORY_TIMEOUT_VALUE 100000
} {
    set_instance_parameter_value mailbox $name $value
}

add_instance private_workspace intel_onchip_memory
foreach {name value} {
    interfaceType 1 AXI_interface 1 dataWidth 64 idWidth 4
    memorySize 65536 dualPort 0 writable 1
    allowInSystemMemoryContentEditor 0 initMemContent 0
    resetrequest_enabled 1
} {
    set_instance_parameter_value private_workspace $name $value
}

add_connection clock_bridge.out_clk reset_bridge.clk
add_connection clock_bridge.out_clk mailbox.in_clk
add_connection clock_bridge.out_clk mailbox.axi_in_clk
add_connection clock_bridge.out_clk private_workspace.clk1
add_connection reset_bridge.out_reset mailbox.in_reset
add_connection reset_bridge.out_reset mailbox.axi_in_reset
add_connection reset_bridge.out_reset private_workspace.reset1
add_connection mailbox.axi_target private_workspace.axi_s1
set_connection_parameter_value mailbox.axi_target/private_workspace.axi_s1 baseAddress 0x00000000

add_interface clk clock sink
set_interface_property clk EXPORT_OF clock_bridge.in_clk
add_interface reset reset sink
set_interface_property reset EXPORT_OF reset_bridge.in_reset
add_interface avmm avalon slave
set_interface_property avmm EXPORT_OF mailbox.avmm
add_interface irq interrupt sender
set_interface_property irq EXPORT_OF mailbox.irq

save_system $output_file
