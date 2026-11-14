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
is running separately. The original fit and failed simulation are preserved.
A separate fit copy updates only Stage1 initialization data and reruns checks.
Following the authorized flash request, the recoverable physical-card test
runs in parallel with that simulation; their outcomes are recorded separately.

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
Manufacturer attestation, permanent provisioning and full confidential
application deployment are not claimed.

## Physical enrollment and certificate issuance

The first test completed actual Stage1 and SDOS enrollment on the IA-780i.
After the second warm boot, both CXL functions enumerated. The 409-byte public
enrollment record had a valid P-384 possession signature and matched the
expected physical UID, owner and fresh challenge. Its flags reported successful
seal/unseal and rejection of the wrong public key and altered ciphertext.
Independent verification of the captured record passed; mutations of UID,
owner, nonce, public key, sealed ciphertext and signature were all rejected.
The record SHA-256 is
`c02e786c7d82cd27c3bb3cdde60eb55e4c88c84dded07ce2fc26a1f6a93a54de`.

The deployment CA issued and verified a certificate for that captured public
key. This is an operator-managed identity with cache-only SDM roots, not an
Altera manufacturer certificate. Its root lifetime is explicitly
`managed-cache`: card power removal clears the root. Regenerating that root
requires a new device-key enrollment; it cannot be treated as restoration of
the earlier root or identity.

The follow-up image contained exactly the same 152-byte sealed object and
97-byte public key as the captured enrollment. Both CXL functions enumerated
after the second warm boot, but runtime reported `0xe737fe7f`: phase 3,
SDOS decrypt command `0x7f`, error `0x3ff`. No enrollment record was emitted.
The worker failed closed and restored the original image and workloads.
Same-key reuse across root clearing therefore **failed**, and complete
provisioning is not claimed.

The test's root-lifetime assumption was incorrect. The identical compact
certificate authorizes key generation; it does not contain a restorable copy
of the previous SDOS root. The
[Altera root-generation command](https://docs.altera.com/r/docs/d710186/current/security-technical-reference-manual/generate_service_root_key-command?contentId=IISchHR3n~ndpBGBYOrxlg)
uses internal randomness, optionally combined with client entropy. Its
[certificate format](https://docs.altera.com/r/docs/d710186/current/security-technical-reference-manual/sdos-service-root-key-certificate?contentId=yRbMThs~0_qo_TxSn_uKew)
separates cache-only storage from physical fusing. The safe next validation
must retain the same cache root through enrollment, CA issuance and image
reload. That same-powered-session flow has not yet been demonstrated;
cross-power identity persistence remains unqualified. No permanent provisioning
has been attempted. The CA tool now explicitly reports reenrollment required
after root loss and never describes root reapplication as identity restoration.

The original 350 MHz image, 16 GiB devdax configuration, CIO VM and evaluation
timer were restored after the first test. CIO initially failed to restart
because reboot had removed its ephemeral `/dev/ram0`; recreating the original
40 GiB RAM block device restored its existing launch configuration and guest
SSH. No previous RAM-disk content was restored or claimed to be backed up.
Physical fuse readbacks were unchanged, and cached provisioning roots were
no longer reported after recovery.

Two new BMC PCI SERR records were retained during the transition sequence.
They prevent a claim of error-free host/card transition stability, despite
the successful cryptographic enrollment. BMC timestamps alone do not prove
their cause. Two further SERR records (3421 and 3422) were retained during the
failed reopen test; its early runtime failure prevented completion of the
planned operational-window capture. Recovery again restored old350, DAX, CIO
and the timer, with unchanged physical fuses and cleared cache roots. Complete
boot simulation remains pending.

Board evidence (local, not published identity material):

- `build/board-managed-cache-drain-20261114/continuation-state.json`
- `build/board-managed-cache-drain-reopen-20261114/continuation-state.json`
- `build/managed-cache-drain-reopen-350-20261114/build.py`

Local evidence:

- `build/managed-stage1-350-20261114/audit-clock-migration/`
- `build/managed-stage1-350-20261114/cache-drain-diagnostic/`
- `build/managed-stage1-350-20261114/cache-drain-repair/`
- `build/managed-stage1-350-20261114/sim-cache-drain/`
- `build/managed-stage1-cache-drain-350-20261114/`
