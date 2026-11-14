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

The first firmware-only update exposed another packaging issue: Quartus used
the generated `ram1_*.hdl.mif`, which still contained the original Stage1,
even though the source HEX was new. All 16,384 words matched the old HEX;
1,114 differed from the replacement. That attempt was stopped before assembly.
`firmware/tools/update_fitted_stage1_mif.py` now checks the synthesis report's
Stage1 instance binding, 64-bit/16,384-word geometry, and every original word
before replacing only that generated MIF in the private fit copy. It preserves
the original MIF and records hashes. The corrected worker checks that Quartus
processed this exact file and committed its database, and that all other MIFs
and original-build inputs stayed unchanged. Five tests cover word ordering,
backup, incorrect baseline/binding, incomplete or duplicate addresses, and
unknown bits. This is an initialization-data update, not a new fit.

Quartus documents the two-step memory update/assembler flow in
[Update Memory Contents Without Recompiling](https://docs.altera.com/r/docs/683432/26.1/quartus-prime-pro-edition-user-guide/update-memory-contents-without-recompiling).
The local 25.1 update log and full-word comparisons are the evidence for this
particular inferred RAM; source HEX equality alone is insufficient.

The corrected Quartus update completed and committed the cloned database.
Repeated timing, private/CXL clock checks and the fitted skew audit passed;
setup remains +0.001 ns, hold 0 ns, and worst held-bundle skew +0.466 ns.
The complete boot simulation remains pending. Following the explicit request
to flash and validate on the real card, it runs concurrently with the recoverable
hardware diagnostic. The assembled candidate is explicitly labelled
`MANAGED_CACHE_DRAIN_DIAGNOSTIC_READY_BOOT_SIM_PENDING`; this does not mark
simulation or provisioning as passed. The first dependent worker requires the
fitted checks, exact firmware/MIF binding and completed rejection checks, signs
the image with the existing device-bound owner key, tests Stage1/SDOS enrollment, restores
the original image and workloads, and issues the deployment certificate only
after checking the physical device's fresh possession proof. The second then
builds a signed runtime containing that certificate and sealed object, reapplies
the cache-only roots, and tests that the same key reopens and signs a new
challenge. It also restores the original configuration. Each worker's seven
offline recovery tests passed. Both refuse unrelated workload or memory changes.
Neither result is yet a real-card pass; manufacturer attestation, permanent
provisioning and full confidential application deployment are not claimed.

Queued board evidence:

- `build/board-managed-cache-drain-20261114/continuation-state.json`
- `build/board-managed-cache-drain-reopen-20261114/continuation-state.json`
- `build/managed-cache-drain-reopen-350-20261114/build.py`

Local evidence:

- `build/managed-stage1-350-20261114/audit-clock-migration/`
- `build/managed-stage1-350-20261114/cache-drain-diagnostic/`
- `build/managed-stage1-350-20261114/cache-drain-repair/`
- `build/managed-stage1-350-20261114/sim-cache-drain/`
- `build/managed-stage1-cache-drain-350-20261114/`
