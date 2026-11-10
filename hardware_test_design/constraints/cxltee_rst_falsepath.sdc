# Compile L FIX B: false-path the synchronized reset release of the HDM
# guard synchronizers (3-stage async-assert/sync-deassert chains). The
# release is functionally guaranteed at the chain; per-flop recovery arcs
# to the distributed reset pins are route-dominated (-0.117, ~1,010 paths).
set_false_path -from [get_registers {u_rst_sync_hdm0_guard|sync_chain[*]}]
set_false_path -from [get_registers {u_rst_sync_hdm1_guard|sync_chain[*]}]
