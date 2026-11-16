# Native session activation, 2026-11-16

Status: source-level fixes and simulation qualified; physical CC-on E2E is NOT
qualified. No card flash, GPU driver reload, VM restart or DAX permission change
was performed by these tests. Existing CC-off paper results remain unchanged.

## Defect and correction

The runtime required POLICY_LOCKED for every native request while the board
required RUN, bulk permission and a committed CXL session. Native K2 occupied
its own protected slot, so it could not satisfy the old legacy H2D/D2H-pair
readiness predicate. Installing more ordinary vault keys would not repair that
ownership mismatch.

The compile-time native profile now combines the real installed native slot
signal with the producer domain. Existing root, measurement, debug, GPU
attestation and IOPMP checks still govern RUN. Legacy mode still requires the
legacy pair. RUN alone cannot open CXL HDM: the runtime commits a session and
waits for a separate destination-domain CONTEXT_LIVE receipt. Lost receipts,
wrong profile, stale context, root loss and invalid generation fail closed.
Native record callbacks require the privately tracked active state and live
hardware status; they no longer require POLICY_LOCKED after binding.

The main service loop renews the hardware's one-second lease only after TD
admission/time polling succeeds. Busy transport defers refresh. The revoke
command is no longer suppressed by transport-busy, while cleanup and mapping
release still require their normal lifecycle/drain proofs. A revoke is not a
drain receipt.

## Verification scope

- 57 admission checks with ASan/UBSan, including delayed/missing commit receipt,
  all native readiness prerequisites, lost authority, stale context, epoch
  truncation and lease refresh refusal.
- Native and legacy security-boundary RTL tests with assertions. The native
  test composes the actual policy and production three-domain session/lifecycle
  owner; it proves that native-only keys can reach RUN, RUN alone has no CXL
  context, COMMIT publishes the expected session/epoch, and revoke removes it.
  K2 slot readiness and initially empty writer acknowledgements are modeled.
  Physical GPU, DDR, attestation cryptography and firmware instruction execution
  are absent from this test.
- Existing trust-control and three-domain teardown integration regressions.
- Actual rv64_cxl_top decoder and native CSR interface: distinct profile/slot/
  context status bits, busy-transport revoke, default-off and disabled-hook
  negative mutation. DigitalTop and prerequisite evidence are modeled.
- Independent checkout of the staged sources passed native/legacy/trust RTL,
  actual MMIO acceptance, and RV64 runtime ELF layout checks (110224 bytes,
  16 KiB stack allocation). This is compilation/layout, not physical runtime
  execution or full runtime stack qualification.

The existing wiring audits were stale relative to already committed dedicated
lifecycle/reset lanes. They now inspect those actual lanes and retain negative
mutations for omitted gates, incorrect resets and disconnected ownership.
Pre-existing unrelated SDOS/generated-IP changes remain outside this commit.

An early new test incorrectly modeled both initial writer acknowledgements as
absent; actual lifecycle logic correctly refused the context. The final test
models empty writers acknowledging only initial epoch zero, and cannot
acknowledge the later teardown epoch. An initial revoke expectation also
confused clearing the session with completing the whole teardown; final checks
require context and data permission to close without inventing a scrub receipt.

## Deployment and outstanding work

A separate full 350 MHz RTL build runs at
`6787p:/home/5iri/cxltee-native-activation-350-20261116`, with progress in
`state.json`, `syn.log`, `fit.log` and `sta.log`. It uses the previous managed
100 MHz SDM/private-clock source and a four-file activation RTL overlay. Its
Stage1 and signed SDOS enrollment runtime are byte-identical to the prior
prepared enrollment image. It is an enrollment bootstrap, NOT the complete
CC-on TD/GPU runtime. The build never auto-flashes and must pass new timing and
fitted-clock checks before producing an eligible artifact.

Still required: physical identity enrollment/Stage1 qualification, deployed
operator-approved lab TD policy and independent time authority, bounded writable
ciphertext ingress, and the concrete NVIDIA provider/IV allocation/native
completion/drain path. TD client and firmware must also both use the new
record-specific ingress K1 schedule from the preceding commit. No CC-on E2E
performance results are claimed here.

Reproduce the RTL groups with:

```sh
python3 scripts/run_cxltee_security_rtl_tests.py --assertions --jobs 4 \
  --test tb_cxltee_native_activation --test tb_cxltee_security_boundary \
  --test tb_cxltee_trust_control --test tb_cxltee_pf1_secure_teardown_integration
python3 scripts/run_native_riscv_mmio_tests.py --output /tmp/native-mmio-new --jobs 4
python3 scripts/check_secure_session_control.py
make -C firmware runtime/build/test_admission
firmware/runtime/build/test_admission
```

Use a fresh MMIO output directory. Detailed local artifacts are in
`build/native-activation-20261116/`; the machine-readable receipt below records
source and log hashes without treating simulation as board evidence.
