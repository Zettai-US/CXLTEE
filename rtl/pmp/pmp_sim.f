// =============================================================================
// pmp_sim.f — VCS Filelist for Zero-Copy PMP Standalone Simulation
// =============================================================================
// Usage: vcs -sverilog -f pmp_sim.f
// =============================================================================

// Compilation options
+libext+.v+.sv
-sverilog
+define+SIMULATION

// Include paths
+incdir+../../rtl/pmp

// Package (must compile first)
../../rtl/pmp/zerocopy_pmp_pkg.sv

// Design modules
../../rtl/pmp/zerocopy_pmp_csr.sv
../../rtl/pmp/zerocopy_pmp_checker.sv
../../rtl/pmp/zerocopy_pmp_top.sv

// Testbench
../../rtl/pmp/tb_zerocopy_pmp.sv
