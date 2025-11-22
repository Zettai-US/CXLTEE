# Timing constraints for Full CXL RocketChip

# Reference clocks from board
create_clock -name refclk0 -period 10.000 [get_ports {refclk0}]
create_clock -name refclk1 -period 10.000 [get_ports {refclk1}]
create_clock -name refclk4 -period 6.400 [get_ports {refclk4}]

# CXL IP generates internal clocks - these will be auto-derived
derive_pll_clocks
derive_clock_uncertainty

# False paths for resets
set_false_path -from [get_ports {pin_perst_n}]
set_false_path -from [get_ports {sys_resetn}]

# CXL RX/TX are high-speed serial - handled by IP
set_false_path -from [get_ports {cxl_rx_n cxl_rx_p}]
set_false_path -to [get_ports {cxl_tx_n cxl_tx_p}]

# Configuration inputs
set_false_path -from [get_ports {mc2ip_memsize u2ip_*_qos_devload mc2ip_*_sr_status}]
