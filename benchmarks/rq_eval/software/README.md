# Software replacement for the RQ1–4 campaign

This directory implements the user-approved **software-only** comparison. It
does not require an FPGA, produce FPGA-authenticated records, or establish
Stage1/provisioning success. The original physical plan remains in
`../plan-20261116.json`.

Both implementations keep K1 ciphertext in private TD RAM, authenticate it
with CPU OpenSSL AES-256-GCM, and submit through the same stock NVIDIA CC-on
driver. The driver owns native K2 encryption and GPU authentication.

* `software_direct` authenticates/decrypts into the private pinned CUDA input.
  No CUDA submission occurs until all tags verify; failed output is cleared.
* `software_bounce` authenticates/decrypts into a separate private buffer and
  copies the verified bytes into the same pinned CUDA input.

“Direct” only removes this explicit application copy. Neither variant claims
to eliminate or measure the driver's internal confidential-compute staging.
The laboratory TD authorization is not Intel production attestation. GPU
mode queries are not attestation; fresh NVIDIA verification precedes admission.

## Files and measurement scope

| File | Purpose |
|---|---|
| `aead.c`, `crypto.py` | Real AES-256-GCM, at most 4 KiB per record (short tails allowed), unique reserved nonces, session/object/row/length AAD, pitched output and failure clearing. Secrets are generated in the TD. |
| `kv_cache.py`, `qwen.py` | Export real GPU KV, encrypt it in TD RAM, authenticate and reload every prefix; batch 1, identical prompts/model and BF16 precision. GPU-resident mode is a correctness control only. |
| `ann.py` | Frozen SIFT1M IVF1024-Flat index: Faiss CPU coarse routing and identical PyTorch GPU exact rerank on both paths. Includes query encryption and records one-time index encryption separately and in inclusive metrics. This is not the old Faiss GPU/CC-off campaign. |
| `transfer.py` | RQ3 fixed 4 KiB AEAD records and bounded interface depth; every operation includes K1 seal/open, vendor H2D, authenticated D2H readback and full byte comparison. |
| `lease.py`, `security.py` | Software ownership used by the transfer collector, with actual GPU roundtrip recovery. Reports native K2 tag injection as unsupported and distinguishes an observed pending GPU request from a software completion gate. No FPGA physical fault result is inferred. |
| `platform_check.py` | Requires a TD, pinned driver, CC-on/Ready, and absence of FPGA producer modules; preserves laboratory trust limits. |
| `scheduler.py` | Records interface enqueue, executor waiting, service, completion collection and bounded outstanding requests. Service time alone is not interface latency. |
| `summarize.py` | Checks matched inputs/outputs, CPU budgets, GPU/boot identity, all operation samples and security outcomes before deriving CSV, PDF figures and paper tables. |
| `package_results.py` | Archives only validated collector artifacts and public GPU evidence, compresses raw traces, and records original and archived hashes. |
| `test_*.py` | Local implementation checks, including independent AES-GCM comparison and concurrent ownership checks. These are not physical RQ4 observations. |
| `plan-20261116.json` | Frozen software scope and all 36 performance configurations plus eight security rows. |

Compile the crypto library **inside the guest**:

```sh
cc -O3 -Wall -Wextra -Werror -fPIC -shared aead.c -lcrypto -o libaead.so
python3 -m unittest discover -p 'test_*.py' -v
```

RQ1 uses a 4-vCPU total QEMU quota and four application CPU affinities; RQ3
uses eight. The VM exposes eight vCPUs throughout. Record host QEMU CPU
separately from guest application CPU; they are overlapping accounting scopes
and must not be added. Each RQ3 pair uses the same operation count, selected
from both calibration runs with margin; both measured windows must exceed
30 seconds. Keep raw operation samples and invalid attempts.

RQ2 uses TD monotonic API intervals from these runs. Vendor K2 timing, FPGA
stages, physical PCIe bytes and internal driver copy bytes are unobservable,
not zero. GPU computation can overlap API work in general; only explicitly
drained phases here are sequential. Time decomposition is not a new causal
ablation.

The [completed campaign](../results/software-20261116/README.md) contains all
36 validated performance runs, including the 64K and 128K Qwen pairs. It
preserves raw samples, invalid attempts and public GPU admission evidence.
Security coverage is five observed software injections, two gate-only outcomes
without pending GPU work, and one unsupported native K2 injection. Published
plots read completed, paired results and display the software scope.

The final analysis requires schema-2 transfer traces. Keep older service-only
attempts and short windows outside the accepted result set. If either side is
invalid, repeat both sides with the same operation count and instrumentation.
Do not merge samples across attempts. The security collector probes the actual
software output gate and checks a foreign session against an existing GPU
output; software rejection is not a measurement of the FPGA's enforcement.

To regenerate the paper's results from a complete downloaded campaign:

```sh
python3 summarize.py --results /path/to/accepted-results \
  --out /path/to/paper/figures/eval \
  --style-dir /path/to/paper/tools \
  --paper-dir /path/to/paper/experiments/software-rq-20261116
```

Each input configuration has one measurement, in direct-then-bounce order.
Within-window latency percentiles are not between-run confidence intervals.
Qwen first warms one full prefill with the same prompt length, cache capacity
and path, then uses a fresh cache/key for measurement. Its TTFT is not a cold
boot measurement. Earlier 32-token warmups did not cover the large KV working
set; those attempts are retained separately and do not enter accepted curves.

Qwen always produces 128 greedy output tokens, without early EOS termination.
Its measured 512-token prompt prefix must also match the independent
GPU-resident eight-token correctness control. KV increments and ANN list
tails can use shorter AEAD records; RQ3 uses fixed full 4 KiB records.

`gpu_delay.py` and `security_pending.py` provide an optional completion of
the two initially unobserved pending-GPU injections. Additional device runs
are paused pending explicit user authorization; their presence is not evidence
of execution. If authorized, they run after performance measurement ends. A
bounded GPU recurrence consumes authenticated input; an independent CPU
calculation checks its result. Both queries bracketing the injection must
return CUDA NOT_READY. The GPU cycle counter is diagnostic only and cannot
control termination. Original gate-only attempts remain archived. Revocation
affects the software K1 lease, not the native NVIDIA channel.
