# SDC for CXL Type-2 + Vortex GPU Integration
# Intel Agilex 7 FPGA on BittWare IA-780i
#
# IMPORTANT: The Intel CXL R-Tile IP generates its own SDC constraints
# that include clock definitions for refclk0/refclk1.

#============================================================
# PCIe/CXL Reference Clocks - 100MHz HCSL
#============================================================
# R-Tile reference clocks (100MHz)
create_clock -name PCIE_REFCLK0 -period 10.000 [get_ports {PCIE_REFCLK0}]
create_clock -name PCIE_REFCLK1 -period 10.000 [get_ports {PCIE_REFCLK1}]

#============================================================
# Fabric PLL Reference Clock - 100MHz
#============================================================
# USER_CLK provides the reference for the CXL IP's internal fabric PLL
create_clock -name USER_CLK -period 10.000 [get_ports {USER_CLK}]

#============================================================
# PERST_L - Asynchronous Reset
#============================================================
# PCIe/CXL reset is asynchronous
set_false_path -from [get_ports {PERST_L}]

#============================================================
# Clock Derivation
#============================================================
# Derive clocks from PLLs automatically
derive_pll_clocks -create_base_clocks

# Derive clock uncertainty for all clocks
derive_clock_uncertainty

#============================================================
# Notes for CXL Enumeration
#============================================================
# 1. PCIE_REFCLK0/1 are 100MHz HCSL clocks for R-Tile
# 2. USER_CLK (100MHz) feeds the CXL IP's fabric PLL via refclk4
# 3. PERST_L must be properly deasserted after power-on
# 4. CXL link training occurs after reset deasserts
