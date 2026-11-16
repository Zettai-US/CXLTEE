# GPU boot-window diagnosis and prevalidated deployment identity

The preceding physical runtime waited 4.498765 seconds between receiving
GET_CERTIFICATE and sending KEY_EXCHANGE, then timed out. Its complete
X.509 validation ran during that interval. The retained public diagnostic
traces isolate the following observations on the same physical GPU, with a
GPU function reset before each attempt:

| Diagnostic | Observation |
| --- | --- |
| No inserted delay | KEY_EXCHANGE returned a 310-byte response in 3.871 ms. |
| Requested 4.5-s delay, CTExponent 0 | KEY_EXCHANGE timed out. |
| Requested 4.5-s delay, CTExponent 31 | KEY_EXCHANGE timed out. |
| Repeated certificate request every 500 ms | First repeated response matched; the second request timed out. |
| Requested 4.5-s delay, LibOS watchdog registry set to 60 s | KEY_EXCHANGE timed out. |

These diagnostics deliberately stop before FINISH and never authorize a
session, derive application keys, or submit a record. Each case was run once.
They establish sensitivity to a boot-time pause, not the identity of a
particular watchdog. The driver's reported 4,000-ms timeout also differs
from the observed elapsed wait; it is not a measured four-second window.

Fresh AK certificate bytes changed after GPU reset but the public key matched
the previously captured certificate. Both old and fresh certificates validate
through the same NVIDIA issuer chain and original root. The new runtime
therefore validates the deployment's public AK/IK certificates against that
root and signed time **before GSP starts**. During the live handshake it
checks the current leaf against this certificate-backed pin and verifies the
fresh KEY_EXCHANGE signature. No private key is cached or transferred.

The pin permits only boot control. Actual current certificates, fresh signed
GPU measurements, nonce, reference measurements and validity through the TD
lease still have to pass before hardware GPU authorization, K1 installation
and native-channel enablement. A pin match alone is insufficient: the hosted
test shows that a fresh certificate with a corrupted signature still exposes
the same public key, but full chain validation rejects it.

Configure `boot_identity_der` in the GPU profile JSON with `[AK.der, IK.der]`
in leaf-first order. `issuer_der` and `root_der` retain the original audited
issuer hierarchy and trust anchor. The generator checks the ordered signatures;
runtime independently checks the X.509 path and signed time. Changing GPU
identity requires a newly signed matching deployment. Missing boot identity
fails closed in runtime.

Handshake/session/RM KATs, seven generator tests, nine profile checks and the
ASan/UBSan real-certificate test passed. Reproduce the latter with
`python3 firmware/tests/test_gpu_boot_identity.py`; its fixtures contain
only public certificates, with hashes in `public-certificates/SHA256.json`.
Physical qualification of the new
signed runtime is pending. These logs supply neither RQ performance data nor
the eight physical fault outcomes.
