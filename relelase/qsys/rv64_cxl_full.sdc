# Timing constraints for Full CXL RocketChip on IA-780i

# User clock 100MHz
create_clock -name user_clk -period 10.000 [get_ports {USER_CLK}]

# PCIe reference clocks
create_clock -name pcie_refclk0 -period 10.000 [get_ports {PCIE_REFCLK0}]
create_clock -name pcie_refclk1 -period 10.000 [get_ports {PCIE_REFCLK1}]

# CXL IP generates internal clocks - these will be auto-derived
derive_pll_clocks
derive_clock_uncertainty

# False paths for reset
set_false_path -from [get_ports {PERST_L}]

# CXL RX/TX are high-speed serial - handled by IP
set_false_path -from [get_ports {PCIE_RX_P[*] PCIE_RX_N[*]}]
set_false_path -to [get_ports {PCIE_TX_P[*] PCIE_TX_N[*]}]
