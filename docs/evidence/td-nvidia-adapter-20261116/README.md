# TD/NVIDIA adapter checkpoint — 2026-11-16

Full physical CC-on E2E remains open. This checkpoint adds a concrete
590.48.01 RM adapter, Linux mailbox binding, public operator-signature channel
and the explicitly approved laboratory VM-clock service. The runtime remains
responsible for actual TD admission, GPU certificate/measurement verification,
key derivation, reservation acceptance and independent hardware expiry.

The new hosted regression drives the actual provider registry and TD bootstrap
against real protocol/cryptographic implementations and modeled FPGA/GPU/OS.
It passes channel allocation, rotation, retirement, heartbeat with nested
locked-RPC updates, bootstrap negatives and deferred close during a GPU
callback. Separate sanitizer tests exercise the mailbox and public-signature
packet state machines, signed time, and strict deployment inputs. Counts and
source hashes are in `receipt.json`; none is a physical acceptance receipt.

The OS-independent NVIDIA core builds with the adapter registered before the
real SPDM/GSP startup call. The Linux module links for guest kernel
6.8.0-106-generic. That compile-only module contains public TEST credentials
and explicitly refuses physical bootstrap. It was not loaded. Its first
kernel link exposed userspace libc imports from the crypto build; disabling
userspace entropy discovery and libc fortify in the freestanding core removed
those imports. The successful interface build still warns that its GCC 13.4
differs from the guest kernel's GCC 13.3; an exact-compiler candidate and kernel
stack qualification remain deployment checks. Individual record encode/decode
frames are about 4.2 KiB; this is not a full call-chain stack bound.

The initial attempt to compile inside the existing TD VM stopped during
kernel compatibility checks. Serial output recorded RCU stalls, missing NMI
responses and CPU soft lockups. No new module had been loaded, and no FPGA
image changed; the cause is not established. The same VM configuration was
restarted after saving the logs. Its prior owner retained the operation locks
until exit, then the recovery worker acquired them. The restored TD reports
GPU CC ON. Module compilation moved to an isolated host directory using the
guest's kernel headers. The host was not rebooted and the FPGA fitter kept
running. This recovery does not establish long-term VM reliability.

The operator explicitly accepted trust in VM monotonic-clock configuration on
2026-11-16. UTC is anchored to an independent signature; bounds, rollback,
age and round-trip checks fail closed. Malicious VM clock changes/suspension
are outside this lab profile. FPGA expiry remains independent. The paper now
states this assumption; neither Intel TD attestation nor production trusted
TD time is claimed. A fresh raw TDREPORT was collected after recovery: nonce
and TDINFO hash were internally consistent, with unchanged TDINFO hash. This
was operator-controlled SSH collection, not an Intel quote verification.

Independent operator/time keys were created only on the operator machine;
private keys were not copied to the FPGA host or guest and are not in Git.
Public policy sources are prepared for the recovered VM. A deployable client
policy still requires the fresh physical SDOS certificate and matching signed
runtime from one retained root lifetime.

Next physical gates remain Stage1/runtime pairing, SDOS identity reopen
without clearing its root, PF1 assignment, real firmware-mediated GPU
authentication, bounded ciphertext ingress, effective-IV ownership, native
GPU submit/authenticated readback and drain. Qualified bounce/no-bounce
performance requires this whole chain. Existing CC-off paper data remains
labeled as such.
