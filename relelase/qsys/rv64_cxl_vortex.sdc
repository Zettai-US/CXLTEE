# Synopsys Design Constraints (SDC) for Vortex GPU + CXL Integration
# FireSim with Vortex RISC-V SIMT GPU on Intel Agilex 7 FPGA
# Generated: November 2025

#============================================================
# Clock Definitions
#============================================================

# Main system clock (derived from CXL RefClk)
# Target: 400 MHz for high-performance operation
# May need to reduce to 300 MHz for initial bringup if timing fails
create_clock -name sys_clk -period 2.500 [get_ports clk]

# CXL Reference Clock (100 MHz differential)
create_clock -name cxl_refclk -period 10.000 [get_ports cxl_refclk_p]

# DDR4 Clock (for device local memory)
# Typically 300 MHz for DDR4-2400
create_clock -name ddr4_ck -period 3.333 [get_ports ddr4_ck_p]

#============================================================
# Clock Groups (Asynchronous Clocks)
#============================================================

# CXL clock domain is asynchronous to system clock
set_clock_groups -asynchronous \
    -group [get_clocks cxl_refclk] \
    -group [get_clocks sys_clk] \
    -group [get_clocks ddr4_ck]

#============================================================
# Input Delays
#============================================================

# CXL physical interface inputs
set_input_delay -clock cxl_refclk -max 0.5 [get_ports cxl_rx_p*]
set_input_delay -clock cxl_refclk -max 0.5 [get_ports cxl_rx_n*]
set_input_delay -clock cxl_refclk -min 0.0 [get_ports cxl_rx_p*]
set_input_delay -clock cxl_refclk -min 0.0 [get_ports cxl_rx_n*]

# PCIe reset (asynchronous)
set_false_path -from [get_ports pcie_perst_n]
set_false_path -from [get_ports rst_n]

#============================================================
# Output Delays
#============================================================

# CXL physical interface outputs
set_output_delay -clock cxl_refclk -max 0.5 [get_ports cxl_tx_p*]
set_output_delay -clock cxl_refclk -max 0.5 [get_ports cxl_tx_n*]
set_output_delay -clock cxl_refclk -min 0.0 [get_ports cxl_tx_p*]
set_output_delay -clock cxl_refclk -min 0.0 [get_ports cxl_tx_n*]

# LED outputs (not timing critical)
set_false_path -to [get_ports led*]

#============================================================
# Vortex GPU-Specific Timing Constraints
#============================================================

# Vortex internal register-to-register paths
# Constrain Vortex wrapper paths to meet 400 MHz (2.5ns)
set_max_delay -from [get_registers {*vortex_gpu_wrapper*}] \
              -to [get_registers {*vortex_gpu_wrapper*}] 2.5

# Vortex kernel launcher paths
set_max_delay -from [get_registers {*vortex_kernel_launcher*}] \
              -to [get_registers {*vortex_kernel_launcher*}] 2.5

# Multicycle paths for Vortex performance counters (not critical)
set_multicycle_path 2 -from [get_registers {*vortex_gpu_wrapper*perf_counters*}]
set_multicycle_path 1 -hold -from [get_registers {*vortex_gpu_wrapper*perf_counters*}]

# Multicycle paths for CSR register file (MMIO can be slower)
set_multicycle_path 2 -from [get_registers {*vortex_gpu_wrapper*csr_registers*}]
set_multicycle_path 1 -hold -from [get_registers {*vortex_gpu_wrapper*csr_registers*}]

#============================================================
# AXI Interface Timing Constraints
#============================================================

# CAFU Port0 (Host Memory) - Critical path, full speed
set_max_delay -from [get_registers {*m_axi_port0*}] \
              -to [get_registers {*cafu_port0*}] 2.5

# CAFU Port1 (Device Memory) - Critical path, full speed
set_max_delay -from [get_registers {*m_axi_port1*}] \
              -to [get_registers {*cafu_port1*}] 2.5

# AXI state machines can use multicycle paths (2 cycles for arbitration)
set_multicycle_path 2 -from [get_registers {*axi_port0_state*}]
set_multicycle_path 1 -hold -from [get_registers {*axi_port0_state*}]
set_multicycle_path 2 -from [get_registers {*axi_port1_state*}]
set_multicycle_path 1 -hold -from [get_registers {*axi_port1_state*}]

#============================================================
# Memory Interface Timing
#============================================================

# DDR4 interface constraints (managed by Intel DDR4 IP)
# These will be refined when DDR4 controller is instantiated
set_output_delay -clock ddr4_ck -max 0.4 [get_ports ddr4_a*]
set_output_delay -clock ddr4_ck -min -0.4 [get_ports ddr4_a*]
set_output_delay -clock ddr4_ck -max 0.4 [get_ports ddr4_ba*]
set_output_delay -clock ddr4_ck -min -0.4 [get_ports ddr4_ba*]

#============================================================
# False Paths (Cross-Clock Domain)
#============================================================

# Reset synchronizers (handled by reset synchronizer modules)
set_false_path -from [get_registers {*rst_sync_reg[0]}]

# Kernel launch interface (handshake protocol handles CDC)
set_false_path -from [get_registers {*kernel_launch_valid*}] \
               -to [get_registers {*vortex_gpu_wrapper*kernel_launch_valid*}]

#============================================================
# Timing Exceptions for Long Paths
#============================================================

# Vortex core may have long combinational paths in initial integration
# Relax timing for first compilation, then optimize
set_max_delay -from [get_keepers {*vortex_core*}] \
              -to [get_keepers {*vortex_core*}] 3.0

#============================================================
# Intel CXL IP Timing (Managed by IP)
#============================================================

# The Intel CXL R-Tile IP will generate its own SDC constraints
# These will be automatically included via the QIP file
# Do not override CXL IP internal timing constraints

#============================================================
# Physical Constraints
#============================================================

# Place Vortex GPU close to CAFU ports to minimize routing delay
# (This is a suggestion; Quartus will optimize placement)
# set_location_assignment -comment "Vortex GPU Core" AUTO [get_registers {vortex_gpu_wrapper*}]

#============================================================
# Resource Constraints
#============================================================

# Limit Vortex DSP usage if needed (comment out for full performance)
# set_global_assignment -name MAX_NUM_DSP_BLOCKS_FOR_A_BLOCK 100

#============================================================
# Recovery/Removal Constraints
#============================================================

# Set recovery/removal times for reset signals
set_min_pulse_width -low 2.0 [get_ports rst_n]
set_min_pulse_width -low 2.0 [get_ports pcie_perst_n]

#============================================================
# Setup/Hold Margins
#============================================================

# Add timing margin for first-pass compilation (can tighten later)
set_clock_uncertainty -setup 0.2 [get_clocks sys_clk]
set_clock_uncertainty -hold 0.1 [get_clocks sys_clk]

#============================================================
# Notes for Timing Closure
#============================================================

# If timing fails during initial compilation:
# 1. Reduce sys_clk from 400 MHz to 300 MHz (period 3.333ns)
# 2. Increase max_delay constraints from 2.5ns to 3.0ns
# 3. Enable more aggressive retiming: set_global_assignment -name ALLOW_REGISTER_RETIMING ON
# 4. Use Hyper-Retiming: set_global_assignment -name HYPER_RETIMER_ENABLE ON
# 5. Reduce Vortex configuration (NUM_CORES=2, NUM_WARPS=4)

# For production after timing closure:
# 1. Remove timing margins (clock_uncertainty)
# 2. Tighten max_delay constraints
# 3. Enable incremental compilation
# 4. Use Design Space Explorer II (DSE II) for optimization
