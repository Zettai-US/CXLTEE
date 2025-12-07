// VCS File List for Vortex + CXL Type-2 with Synopsys VIP
// Note: Paths are relative from build/ directory
// This file is used in conjunction with VIP compile files

// Compilation options
+libext+.v+.sv+.vh
+systemverilogext+.sv
-sverilog
+incdir+../../../vortex
+incdir+../../../vortex/cache
+incdir+../../../vortex/core
+incdir+../../../vortex/fpu
+incdir+../../../vortex/tcu
+incdir+../../../vortex/mem
+incdir+../../../vortex/libs
+incdir+../../../vortex/interfaces
+incdir+../../../

// Define macros
+define+SIMULATION
+define+NDEBUG
+define+EXT_TCU_ENABLE=0

// Package files (must be compiled first)
../../../cxl_memuring_pkg.sv
../../../cxl_memuring_vortex_pkg.sv
../../../vortex/VX_gpu_pkg.sv
../../../vortex/fpu/VX_fpu_pkg.sv
../../../vortex/tcu/VX_tcu_pkg.sv
../../../vortex/VX_trace_pkg.sv

// Vortex interfaces
../../../vortex/interfaces/VX_branch_ctl_if.sv
../../../vortex/interfaces/VX_commit_csr_if.sv
../../../vortex/interfaces/VX_commit_if.sv
../../../vortex/interfaces/VX_commit_sched_if.sv
../../../vortex/interfaces/VX_dcr_bus_if.sv
../../../vortex/interfaces/VX_decode_if.sv
../../../vortex/interfaces/VX_decode_sched_if.sv
../../../vortex/interfaces/VX_dispatch_if.sv
../../../vortex/interfaces/VX_execute_if.sv
../../../vortex/interfaces/VX_fetch_if.sv
../../../vortex/interfaces/VX_ibuffer_if.sv
../../../vortex/interfaces/VX_issue_sched_if.sv
../../../vortex/interfaces/VX_operands_if.sv
../../../vortex/interfaces/VX_result_if.sv
../../../vortex/interfaces/VX_sched_csr_if.sv
../../../vortex/interfaces/VX_schedule_if.sv
../../../vortex/interfaces/VX_scoreboard_if.sv
../../../vortex/interfaces/VX_warp_ctl_if.sv
../../../vortex/interfaces/VX_writeback_if.sv

// Vortex library modules (same as vortex_cxl.f)
-f ../vortex_cxl.f

// CXL Vortex integration modules
../../../vortex_gpu_wrapper.sv
../../../vortex_kernel_launcher.sv
../../../rv64_cxl_vortex_top.sv

// VIP testbench
../tb_vortex_cxl_vip.sv
