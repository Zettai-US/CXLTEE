# NVIDIA partial GPU certificate-chain repair

The physical public `GET_CERTIFICATE` query returns an IK/AK suffix. Its
SHA-384 `RootHash` equals H(IK), not H(NVIDIA L1). The previous generic
parser required H(L1), so it necessarily rejected this wire format. The
runtime also lacked the two issuer certificates required to verify IK.

The dedicated NVIDIA parser checks H(first wire certificate) and retains
**every wire certificate as untrusted**. The GPU profile supplies NVIDIA
GB202 L3 and GB20X L2; both match the certificates distributed with NVIDIA
590.48.01. Full X.509 verification still terminates at the original NVIDIA
Device Identity CA. Neither IK nor its wire hash becomes a trust anchor.
Peer signature authentication and signed measurement verification remain
required before native keys or the data plane are admitted. The generic
FPGA identity parser retains its original pinned-root-hash requirement.

The recorded query is public negotiation only and unconditionally denies
session establishment. It is not completed provisioning or an end-to-end
record. The paired repair was subsequently loaded. Its public `gpu_attest` failure
phase (`bf000024`) occurs after full certificate verification and peer
signature authentication succeeded. The next physical blocker was a GPU
measurement request made before GSP RPC initialization. See `result.json` for
the exact image and runtime hashes; no physical data record passed.

Validation includes real public GPU certificates and ephemeral P-384 chains:
missing issuers, reversed issuer order, altered leaf signature, altered IK
with a recomputed wire hash, invalid time, and malformed wire hashes are
rejected. Valid partial and overlapping complete chains verify. Run the
reproducible test with `python3 firmware/tests/test_gpu_chain.py`; it uses
ASan/UBSan and the actual BearSSL chain verifier. Captured public certificates
remain under `build/gpu-chain-completion-20261116` for local inspection.
