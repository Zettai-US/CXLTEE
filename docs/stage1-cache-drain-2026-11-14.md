# Stage1 clock audit and runtime cache writeback

The managed 350 MHz fit completed with reported setup slack +0.001 ns. Its
initial fitted audit stopped because four held SYS-to-CXL bundles retained a
baseline source-clock name from before the private 100 MHz PLL migration.
The explicit opt-in migration in `scripts/stage1_dice` accepts only the known
old/new clock pair and a measured 10 ns source period. Source patterns/counts,
exact destination registers/clocks and delay/skew budgets must remain equal.
The original fitted RTL/SDC/firmware was not modified for this audit.

The read-only fitted overlay passed all five skew corners, worst slack
+0.466 ns. One positive and eight negative migration controls passed. There
are no unconstrained clocks or inputs; the report retains five unconstrained
status/reset outputs (`tee_key_ready`, `crypto_ready`, `pll_lock_o`,
`cxl_cold_rst_n`, `cxl_warm_rst_n`). This is not a new physical I/O qualification.

The longer integrated boot test finished P-384 verification and reached debug
0x53050000 at reference cycle 102,332,320. It then failed the real TileLink
monitor: a D-channel ReleaseAck was denied. Increasing the timeout further
would not resolve this failure.

Stage1 copies and verifies the runtime through a cached memory map. FENCE.I
alone leaves dirty data in the inclusive L2 cache. Once runtime admission locks
private RAM writes, a later cache eviction can be rejected. The real-core
short diagnostic demonstrates the missing drain: FENCE/FENCE.I alone yields
zero RAM writes; explicit flush64 operations yield every expected data word
and both successful AXI responses. No trust state was forced in that test.

Stage1 now drains the complete 256 KiB runtime range in 64-byte cache lines
before runtime admission. The hardware write lock, PMP, root checks and
signature verification remain enabled. The control aperture is the existing
inclusive-cache MMIO block (0x02010000 + 0x200), whose write acknowledgement
waits for its flush response. Runtime S-mode is not granted that aperture.

The corrected Stage1 compiled successfully. Complete signed-runtime simulation
is running separately; until it passes, this is a validated local repair
candidate, not a successful secure boot or provisioning result. The original
fit and failed simulation are preserved. A separate fit copy updates only
Stage1 initialization data and reruns checks; assembly is gated on the new
signed-runtime simulation. No new image has been flashed by this work.

Local evidence:

- `build/managed-stage1-350-20261114/audit-clock-migration/`
- `build/managed-stage1-350-20261114/cache-drain-diagnostic/`
- `build/managed-stage1-350-20261114/cache-drain-repair/`
- `build/managed-stage1-350-20261114/sim-cache-drain/`
- `build/managed-stage1-cache-drain-350-20261114/`
