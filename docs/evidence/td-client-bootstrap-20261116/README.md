# TD client bootstrap integration

The trusted TD client now composes signed boot-time relay, physical-device
certificate pinning, authenticated SPDM, laboratory TD admission, the typed GPU
relay, authenticated HANDOFF and RM/maintenance initialization. This checkpoint
is **software validation, not a physical CC-on E2E pass**.

`firmware/td_verifier/client/td_fpga_client.c` checks the independently approved
CA, exact device leaf certificate, validity across a trusted time interval and
the SPDM handshake signature. It rejects a different device under the same CA.

`td_lab_bootstrap.c` generates an ephemeral TD endpoint key, verifies the
operator signature and sends both signatures through the existing admission
protocol. It erases that private signing key after use. The GPU backend receives
only the actual descriptors from the authenticated FPGA relay; the GPU session
ID becomes available to RM only after the verified HANDOFF. Firmware retains
GPU certificate/measurement verification. Errors erase acquired secrets and
preserve only a public failure step; ambiguous operations are never retried.

`firmware/tools/generate_td_client_policy.py` verifies an approved SDOS
certificate's CA, device UID and root-lifetime policy, verifies the runtime
slot signature, and emits the TD client pins. It reuses runtime TD-policy
validation. The emitted C policy digest is checked against the Python/runtime
generator. It does not prove that a cache root is still present.

Validation with ASan/UBSan:

- 306 assertions across 34 actual SPDM/certificate cases, including bad
  signatures, wrong CA/leaf pins, expired certificates, malformed time,
  interrupted transport and retry refusal.
- 188 assertions across twelve composed startup scenarios over bounded Unix
  sockets. Positive flow reaches encrypted RM key retrieval and post-handoff
  heartbeat. Negative cases include corrupted time/admission signatures,
  wrong runtime/session binding, expired authorization, a lost admission ACK,
  a lost HANDOFF ACK, and exhausted relay-record budget.
- Deployment generation checks signed-slot tampering, wrong signing key,
  device/lifetime mismatch and compiled policy-digest equality.

The FPGA and GPU are software models. The modeled GPU's handshake key is
checked, but this test does not verify real GPU certificates or measurements.
The production firmware performs those additional checks before HANDOFF.
No model is installed as a physical driver backend.

```sh
make -C firmware/td_verifier test-lab-bootstrap
python3 firmware/tests/check_td_client_policy.py
make -C kernel_driver/cxltee-mailbox test
```

The separate PF1 mailbox module compiled in the live TD for kernel
`6.8.0-106-generic` and passed 21,179 hosted transport assertions. It was not
loaded, and PF1 is not yet passed through to that VM. Its RTL register contract
and mailbox/router simulations passed separately.

Still required: the physical identity enrollment/reload within one retained
SDOS cache-root lifetime, real deployment/operator/time configuration, NVIDIA
provider registration with actual OS/GSP callbacks, bounded encrypted CXL
ingress, native IV reservation/submission, authenticated GPU completion and
verified drain. The 350 MHz activation build remains an enrollment image;
the signed full runtime must be installed after its identity is issued.
