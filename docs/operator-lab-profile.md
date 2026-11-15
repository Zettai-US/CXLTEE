# Operator-approved laboratory enrollment

Experiment 5 requires the GPU to authenticate bytes produced by the physical
FPGA. The operator approved a laboratory trust profile on 15 November 2026
because the current CPU cannot obtain the required Intel production identity.
This profile changes **who authorizes the TD endpoint**. It does not replace
GPU certificate/measurement verification, FPGA identity verification, SPDM,
native GPU decryption, or physical source mapping.

The laboratory assumes the operator correctly identifies and approves the
intended TD endpoint and its deployment. It does **not** prove that those
measurements came from Intel hardware or protect against an operator who
approves a malicious endpoint. A signed approval is not an Intel quote.

## Implemented enrollment

Ordinary builds accept policy version 1 and the existing Intel proof path.
Only a separately compiled `CXLTEE_OPERATOR_LAB_PROFILE=1` build accepts
policy version 2 and encrypted `LAB_COMMIT` operation 6. Defining the macro
as 0 is an error. A lab build must link an immutable P-384 operator public
key; there is no default key or request field that replaces the root.
Version 2 requires zero Intel quote-version and evaluation fields. Its policy
digest has a separate domain. A production policy in a lab-enabled binary
still cannot be authorized with a lab approval.

The existing authenticated FPGA SPDM channel carries BEGIN and its fresh
challenge. The challenge binds the policy digest, FPGA identity digest,
private SPDM channel binding, random nonce, generation and endpoint public
key. Both peers derive the channel binding from their own authenticated
session. The operator approves that exact challenge and the endpoint signs
proof of possession with its private key. Firmware verifies both signatures,
the live channel, deadlines and policy epoch before admitting the session.

The admission retains policy version 2 after its move into runtime control
storage. Existing per-operation checks, expiry and terminal cleanup apply.
The successful encrypted acknowledgment precedes the runtime phase change.
An exact retry of an already consumed authorization is not a new authorization.

`LAB_COMMIT` is a 16-byte normal CTDE header followed by these 304 bytes:

| Offset | Length | Field |
|---:|---:|---|
| 0 | 8 | ASCII `CTLAB001` |
| 8 | 8 | Challenge generation, little endian |
| 16 | 64 | Challenge REPORTDATA binding |
| 80 | 8 | Inclusive UTC not-before, little endian |
| 88 | 8 | Exclusive UTC not-after, little endian |
| 96 | 8 | Policy epoch, little endian |
| 104 | 8 | Reserved, all zero |
| 112 | 96 | Operator P-384 raw signature, big-endian r then s |
| 208 | 96 | Endpoint P-384 raw signature, big-endian r then s |

The operator signs SHA-384 of
`"CXLTEE operator lab authorization v1\0" || body[112]`.
The endpoint signs SHA-384 of
`"CXLTEE operator lab endpoint v1\0" || body[112] || operator_signature[96]`.
Validity is at most 3600 seconds, further bounded by the local monotonic lease.
Verification checks time again after both signatures. Clock rollback, expiry,
transport replacement and malformed messages revoke authorization.

## Tools and checks

The signing tool is [lab_authorization.py](../firmware/tools/lab_authorization.py).
`root-source` emits public-key C source for the separate lab runtime. `approve`
requires independently selected policy and FPGA identity digests and an
approved endpoint public key. It recomputes the challenge binding before
signing. `endpoint` verifies the operator signature and matches the complete
authorization against the TD's own local challenge before signing possession.
`verify` reports signature validity only, not live admission or GPU execution.
Output files are created exclusively; private keys must have no group or
other access permissions. Keep the operator key outside the repository and
outside the host/TD. The TD keeps its own endpoint private key.

Run:

```sh
make -C firmware/td_verifier test-lab-admission LAB_TEST_OUTPUT=/absolute/new/output
make -C firmware/td_verifier test-lab-client LAB_CLIENT_OUTPUT=/absolute/new/client-output
python3 -m unittest discover -s firmware/tests -p test_lab_authorization.py -v
make -C firmware/td_verifier test-admission test-enrollment
```

The lab suite executes actual SPDM requester/responder record handling and
firmware verification with independently generated Python/OpenSSL signatures.
It exercises valid approval, marked-profile handoff, wrong operator/endpoint
keys, signature/body corruption, replay, session replacement, malformed
lengths, transport corruption, clock failure/rollback and exclusive deadlines.
It checks that ordinary binaries reject the lab policy and opcode and contain
no lab verifier or lab root. ASan/UBSan instrument project C; the linked
BearSSL archive is not instrumented. A freestanding RV64 binary replays a
positive encrypted enrollment, handoff, expiry and fresh-session replay
rejection under QEMU. These are software tests, not board or GPU results.

## TD enrollment client

[td_lab_client.h](../firmware/td_verifier/include/td_lab_client.h) and
[td_lab_client.c](../firmware/td_verifier/src/td_lab_client.c) provide the TD
side of encrypted laboratory enrollment. The client starts with an already
authenticated FPGA SPDM session, independently approved policy/identity,
endpoint public key, and trusted local clock. It checks the returned challenge
against its own channel binding before exporting it for operator approval.

The signing tool creates the full operator-plus-endpoint token. The C client
checks both signatures, the exact saved challenge, epoch, clock monotonicity
and deadlines before sending COMMIT. It requires the authenticated, correctly
framed acknowledgment and checks time again before handing the existing session
to the next protocol owner. A lost reply is terminal and cannot be retried.
The client has no signing private key and does not export GPU keys.

The hosted client suite passed 31 checks using the actual client, SPDM records
and firmware enrollment server, with independently generated TEST signatures.
Project C runs under ASan/UBSan; BearSSL is linked without sanitizer instrumentation.
Ordinary builds contain no client implementation. The authenticated session's
counters survive a successful handoff. The deployed TD transport, GPU bootstrap
completion protocol and NVIDIA provider registration still need integration;
this client alone does not close those gaps.

## Deployment still required

The checked-in runtime's policy and clock providers remain unconfigured and
deny admission. This change does not install a host timestamp, fixed test
clock, synthetic identity or an always-successful callback. A qualified
lab runtime still needs its signed deployment policy, immutable operator root,
trusted time/entropy provider, GPU measurement policy, and the real enrolled
FPGA identity. The test fixtures must never supply deployment credentials.

The recovered NVIDIA 590.48.01 provider has authenticated key binding and
reservation APIs and passing hosted tests. It still lacks a deployed TD
bootstrap adapter, the native IV allocator call site, and the complete
mapping/drain path. The 15 November test TD uses NVIDIA 590.48.01, matching the
recovered provider source release. Its installed vendor driver does not yet
deploy that provider. The host's 595.99.02 driver is a separate installation.

On 15 November, the host had GPU CC OFF, `kvm_intel.tdx=0`, a 16 GiB FPGA
devdax region, and a separate running FEMU VM. The new lab profile alone
does not enable TDX or make the currently loaded FPGA image an application
runtime. Following the explicit request to boot the TD and run experiment 5,
the existing FEMU process was stopped, KVM TDX was enabled at runtime, and a
new Secure Boot TD was launched with the GPU in CC ON mode. Fresh GPU
attestation and three compute/copy controls passed. The lab application
authorization is not yet provisioned on the FPGA; these controls do not prove
the FPGA producer path. See the
[live run record](evidence/tdx-gpu-auth-20261115/README.md).

Later that evening, a separate TD successfully exposed the physical 16 GiB
FPGA DAX through a read-only PCI shared-memory BAR. Before adding it to the GPU
TD, the existing GPU TD developed RCU stalls and GPU VFIO ownership changed.
Recovery could not reopen the GPU's missing VFIO device interface. The latest
state and the pending coordination check are in the
[mapping continuation record](evidence/tdx-fpga-map-20261115/README.md).

The later recovery successfully booted a TD with the GPU and physical FPGA
window together and repeated fresh GPU attestation and ordinary controls. A
QEMU private-memory alias on the source window prevented an observed DMA
mapping; an isolated candidate removes that alias only for the read-only
device source. Its separate TD boot preserves private working RAM. The latest
[recovery record](evidence/tdx-shared-source-20261115/README.md) distinguishes
those prerequisites from the still-unrun physical authentication experiment.

The corrected combined candidate subsequently booted and mapped the complete
16 GiB physical source read-only into the GPU's IOMMU domain. It passed fresh
GPU attestation and three ordinary controls totaling 7,665 rounds. This closes
the observed IOMMU mapping gap for that configuration; native submission,
mapping retention during an operation and FPGA-produced-record authentication
remain unqualified. The existing FPGA image and deployment policy were not
changed by this QEMU work.

The physical experiment and its pass conditions are in
[fpga-gpu-physical-proof.md](fpga-gpu-physical-proof.md). No physical GPU
authentication, complete provisioning, or full experiment pass is claimed.
