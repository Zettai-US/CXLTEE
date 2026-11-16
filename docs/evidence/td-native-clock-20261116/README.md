# TD policy, signed time, GPU handoff and native lifetime integration

This is a software integration checkpoint, not a physical CXLTEE pass. No
FPGA flash, GPU driver replacement, permanent provisioning, or new performance
measurement was performed for this change. Existing paper results retain their
original CC-off/CC-on and simulation labels.

## Implemented

| Boundary | Implementation |
| --- | --- |
| TD policy | `firmware/tools/td_deployment.py` generates exact TDINFO, an epoch, lease limits and immutable time-authority public key. The selected policy is covered by the runtime signature. Production/lab builds are explicit and cannot silently mix profiles. |
| Trusted time | A fresh SDM nonce binds a P-384-signed UTC anchor to the runtime measurement and TD policy digest. Firmware advances a bounded UTC interval using the private Rocket counter. It rejects corrupt/replayed/delayed anchors, counter rollback, expiry and overflow. |
| Credential lifetime | TD proofs and lab approvals must cover the entire UTC interval. GPU certificates must cover that interval and a conservative full TD lease. Failure/teardown invalidates the anchor. |
| GPU-to-RM transition | Firmware emits an encrypted terminal HANDOFF record. The TD dispatcher sends its authenticated ACK before releasing relay ownership and initializing the RM client. SPDM counters are preserved. |
| Native record lifetime | The TD coordinator acquires mappings, sends encrypted RESERVE/RESULT, submits once, waits for authenticated GPU completion, drains, acknowledges the FPGA result, then releases mappings. Failure quarantines the reservation; it does not unmap or reuse its nonce. |

Start reading at [runtime control](../../../firmware/runtime/CONTROL.md), then
[signed clock](../../../firmware/runtime/signed_clock.c),
[TD dispatcher](../../../firmware/td_verifier/src/td_gpu_bootstrap.c), and
[native flow](../../../firmware/td_verifier/src/td_native_flow.c).

## Verification scope

ASan/UBSan tests exercise the actual C crypto and encrypted TD/RM endpoints.
The clock tests use independently generated P-384 signatures and mutate every
byte of the 240-byte time response. Admission tests cover interval expiry and
rollback as well as existing proof/signature/alias cases. Handoff tests cover
success, corrupted records, lost ACK delivery and premature/repeated release.
Native flow tests cover every operation failure and bounded polling timeouts.
The composed RM tests use the real firmware native CSR adapter with a modeled
GPU and CSR bank; successful callbacks are not physical drain evidence.

RV64 replay exercises the encrypted RM server and existing native K1/K2
reservation path under QEMU, including lease revocation and stack guard failure.
It does not execute `runtime_main` on the FPGA. Separate production-default and
explicit-lab runtime builds pass the ELF memory policy; lab build credentials
are clearly marked TEST and are not deployable.

## Still required for the real-card experiment

1. Provision an approved TD profile and real operator/time public keys into a
   newly signed runtime, preserving the selected SDOS device identity. Run the
   time signer independently of the FPGA host, with accurate UTC. The default
   checked-in profile remains zero and denies admission.
2. Qualify the fitted private counter's continuous operation, reset behavior
   and oscillator bounds. Current RTL uses the independent 100 MHz `refclk4`
   for Rocket, not the 350 MHz CXL fabric target.
3. Attach the actual trusted-TD mailbox/GSP backend and register the NVIDIA
   590.48.01 firmware-owned provider. Connect native callbacks to the real CE
   IV allocator, persistent key/IV uniqueness accounting, authenticated GPU
   completion and queue drain. The new coordinator does not supply that driver.
4. Provide and verify the encrypted TD-to-CXL input write path, keep the FPGA
   output mapping pinned through GPU consumption, then collect real GPU
   authentication and failure/teardown receipts. The present read-only source
   VM mapping alone cannot write encrypted KV back into CXL.

These are correctness requirements before replacing the paper's CC-off
application results with full CXLTEE CC-on measurements.
