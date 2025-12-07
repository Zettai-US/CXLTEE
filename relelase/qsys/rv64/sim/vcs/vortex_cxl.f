// VCS File List for Vortex + CXL Type-2 Simulation
// Note: Paths are relative from build/ directory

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

// Package files (must be compiled first, order matters!)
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

// Vortex library modules
../../../vortex/libs/VX_allocator.sv
../../../vortex/libs/VX_async_ram_patch.sv
../../../vortex/libs/VX_avs_adapter.sv
../../../vortex/libs/VX_axi_adapter.sv
../../../vortex/libs/VX_axi_write_ack.sv
../../../vortex/libs/VX_bits_concat.sv
../../../vortex/libs/VX_bits_insert.sv
../../../vortex/libs/VX_bits_remove.sv
../../../vortex/libs/VX_bypass_buffer.sv
../../../vortex/libs/VX_cyclic_arbiter.sv
../../../vortex/libs/VX_demux.sv
../../../vortex/libs/VX_divider.sv
../../../vortex/libs/VX_dp_ram.sv
../../../vortex/libs/VX_edge_trigger.sv
../../../vortex/libs/VX_elastic_adapter.sv
../../../vortex/libs/VX_elastic_buffer.sv
../../../vortex/libs/VX_fifo_queue.sv
../../../vortex/libs/VX_find_first.sv
../../../vortex/libs/VX_generic_arbiter.sv
../../../vortex/libs/VX_index_buffer.sv
../../../vortex/libs/VX_index_queue.sv
../../../vortex/libs/VX_lzc.sv
../../../vortex/libs/VX_matrix_arbiter.sv
../../../vortex/libs/VX_mem_bank_adapter.sv
../../../vortex/libs/VX_mem_coalescer.sv
../../../vortex/libs/VX_mem_data_adapter.sv
../../../vortex/libs/VX_mem_scheduler.sv
../../../vortex/libs/VX_multiplier.sv
../../../vortex/libs/VX_mux.sv
../../../vortex/libs/VX_nz_iterator.sv
../../../vortex/libs/VX_onehot_encoder.sv
../../../vortex/libs/VX_onehot_mux.sv
../../../vortex/libs/VX_onehot_shift.sv
../../../vortex/libs/VX_pending_size.sv
../../../vortex/libs/VX_pe_serializer.sv
../../../vortex/libs/VX_pipe_buffer.sv
../../../vortex/libs/VX_pipe_register.sv
../../../vortex/libs/VX_placeholder.sv
../../../vortex/libs/VX_popcount.sv
../../../vortex/libs/VX_priority_arbiter.sv
../../../vortex/libs/VX_priority_encoder.sv
../../../vortex/libs/VX_reduce_tree.sv
../../../vortex/libs/VX_reset_relay.sv
../../../vortex/libs/VX_rr_arbiter.sv
../../../vortex/libs/VX_scan.sv
../../../vortex/libs/VX_scope_switch.sv
../../../vortex/libs/VX_scope_tap.sv
../../../vortex/libs/VX_serial_div.sv
../../../vortex/libs/VX_serial_mul.sv
../../../vortex/libs/VX_shift_register.sv
../../../vortex/libs/VX_skid_buffer.sv
../../../vortex/libs/VX_sp_ram.sv
../../../vortex/libs/VX_stream_arb.sv
../../../vortex/libs/VX_stream_buffer.sv
../../../vortex/libs/VX_stream_omega.sv
../../../vortex/libs/VX_stream_pack.sv
../../../vortex/libs/VX_stream_switch.sv
../../../vortex/libs/VX_stream_unpack.sv
../../../vortex/libs/VX_stream_xbar.sv
../../../vortex/libs/VX_stream_xpoint.sv
../../../vortex/libs/VX_ticket_lock.sv
../../../vortex/libs/VX_toggle_buffer.sv
../../../vortex/libs/VX_transpose.sv

// Vortex memory modules
../../../vortex/mem/VX_gbar_arb.sv
../../../vortex/mem/VX_gbar_bus_if.sv
../../../vortex/mem/VX_gbar_unit.sv
../../../vortex/mem/VX_lmem_switch.sv
../../../vortex/mem/VX_local_mem.sv
../../../vortex/mem/VX_local_mem_top.sv
../../../vortex/mem/VX_lsu_adapter.sv
../../../vortex/mem/VX_lsu_mem_arb.sv
../../../vortex/mem/VX_lsu_mem_if.sv
../../../vortex/mem/VX_mem_arb.sv
../../../vortex/mem/VX_mem_bus_if.sv
../../../vortex/mem/VX_mem_switch.sv

// Vortex cache modules
../../../vortex/cache/VX_cache.sv
../../../vortex/cache/VX_cache_bank.sv
../../../vortex/cache/VX_cache_bypass.sv
../../../vortex/cache/VX_cache_cluster.sv
../../../vortex/cache/VX_cache_data.sv
../../../vortex/cache/VX_cache_flush.sv
../../../vortex/cache/VX_cache_init.sv
../../../vortex/cache/VX_cache_mshr.sv
../../../vortex/cache/VX_cache_repl.sv
../../../vortex/cache/VX_cache_tags.sv
../../../vortex/cache/VX_cache_top.sv
../../../vortex/cache/VX_cache_wrap.sv

// Vortex FPU modules
../../../vortex/fpu/VX_fcvt_unit.sv
../../../vortex/fpu/VX_fncp_unit.sv
../../../vortex/fpu/VX_fp_classifier.sv
../../../vortex/fpu/VX_fp_rounding.sv
../../../vortex/fpu/VX_fpu_csr_if.sv
../../../vortex/fpu/VX_fpu_cvt.sv
../../../vortex/fpu/VX_fpu_div.sv
../../../vortex/fpu/VX_fpu_dpi.sv
../../../vortex/fpu/VX_fpu_dsp.sv
../../../vortex/fpu/VX_fpu_fma.sv
../../../vortex/fpu/VX_fpu_fpnew.sv
../../../vortex/fpu/VX_fpu_ncp.sv
../../../vortex/fpu/VX_fpu_sqrt.sv
../../../vortex/fpu/VX_fpu_unit.sv

// Vortex TCU modules (disabled - EXT_TCU_ENABLE=0)
// TCU requires HardFloat library which is not included

// Vortex core modules
../../../vortex/core/VX_alu_int.sv
../../../vortex/core/VX_alu_muldiv.sv
../../../vortex/core/VX_alu_unit.sv
../../../vortex/core/VX_commit.sv
../../../vortex/core/VX_core.sv
../../../vortex/core/VX_core_top.sv
../../../vortex/core/VX_csr_data.sv
../../../vortex/core/VX_csr_unit.sv
../../../vortex/core/VX_dcr_data.sv
../../../vortex/core/VX_decode.sv
../../../vortex/core/VX_dispatch.sv
../../../vortex/core/VX_dispatch_unit.sv
../../../vortex/core/VX_execute.sv
../../../vortex/core/VX_fetch.sv
../../../vortex/core/VX_gather_unit.sv
../../../vortex/core/VX_ibuffer.sv
../../../vortex/core/VX_ipdom_stack.sv
../../../vortex/core/VX_issue.sv
../../../vortex/core/VX_issue_slice.sv
../../../vortex/core/VX_issue_top.sv
../../../vortex/core/VX_lsu_slice.sv
../../../vortex/core/VX_lsu_unit.sv
../../../vortex/core/VX_mem_unit.sv
../../../vortex/core/VX_mem_unit_top.sv
../../../vortex/core/VX_opc_unit.sv
../../../vortex/core/VX_operands.sv
../../../vortex/core/VX_pe_switch.sv
../../../vortex/core/VX_schedule.sv
../../../vortex/core/VX_scoreboard.sv
../../../vortex/core/VX_sfu_unit.sv
../../../vortex/core/VX_split_join.sv
../../../vortex/core/VX_uop_sequencer.sv
../../../vortex/core/VX_uuid_gen.sv
../../../vortex/core/VX_wctl_unit.sv

// Vortex top-level
../../../vortex/Vortex.sv
../../../vortex/Vortex_axi.sv
../../../vortex/VX_cluster.sv
../../../vortex/VX_socket.sv

// CXL Vortex integration modules
../../../vortex_gpu_wrapper.sv
../../../vortex_kernel_launcher.sv
../../../rv64_cxl_vortex_top.sv

// Intel CXL IP stub (for simulation only)
../intel_rtile_cxl_stub.sv

// Testbench
../tb_vortex_cxl.sv
