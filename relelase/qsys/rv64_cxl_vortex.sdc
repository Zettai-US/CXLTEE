# Minimal SDC for Vortex GPU + CXL Integration
# Intel Agilex 7 FPGA on BittWare IA-780i
#
# IMPORTANT: The Intel CXL R-Tile IP generates its own SDC constraints
# that include clock definitions for refclk0. We should not re-define those.

#============================================================
# False Paths for Asynchronous Signals
#============================================================

# PCIe/CXL reset is asynchronous
set_false_path -from [get_ports {pcie_perst_n}]
set_false_path -from [get_ports {rst_n}]

# LED outputs are not timing critical
set_false_path -to [get_ports {led[*]}]

#============================================================
# Timing Relaxation for Initial Bringup
#============================================================

# Relax all paths initially - unconstrained paths will use defaults
# The CXL IP provides its own timing constraints

# Derive clocks from PLLs automatically
derive_pll_clocks -create_base_clocks

# Derive clock uncertainty for all clocks
derive_clock_uncertainty

#============================================================
# Notes for Timing Closure
#============================================================
# After initial bringup succeeds:
# 1. Add specific constraints for Vortex GPU paths
# 2. Tighten timing with set_max_delay constraints
# 3. Enable Hyper-Retiming for optimization
