# Four-RQ CC-on evaluation

`plan-20261116.json` is a specification, not a measurement receipt. It fixes
22 RQ1 configurations, 14 RQ3 configurations and eight single physical fault
cases. RQ2 uses the RQ1/RQ3 traces and creates no additional campaign. The
shared 1-MiB/depth-one transfer point has one run per path, used in both plots.

Qwen prompt lengths are 512, 2,048, 8,192, 32,768, 65,536 and 131,072;
batch one, 128 generated tokens, BF16 KV and four vCPUs remain fixed.
The actual model is Qwen3-4B-Instruct-2507 at revision
`cdbee75f17c01a7cc42f958dc650907174af0554`, not the earlier Qwen3-4B release.
Its public configuration was read from the existing 6787p model cache;
`model-config.json` preserves those bytes and the plan records their hash.
The [publisher's model card](https://huggingface.co/Qwen/Qwen3-4B-Instruct-2507)
also specifies native 262,144-position context.

Full BF16 KV allocation uses 147,456 bytes/token. Including capacity for 128
generated tokens, 64K needs 9,682,550,784 bytes (9.017578125 GiB), and 128K
needs 19,346,227,200 bytes (18.017578125 GiB), before encryption metadata,
alignment or live input/output slots. At plan creation, the physical DAX size
read from `/sys/bus/dax/devices/dax6.0/size` was 17,179,869,184 bytes. The new
two-channel image subsequently exposed a 34,359,738,368-byte firmware route;
adopting that route required replacing the old 16-GiB module parameter for
this boot. The candidate TD still exposes only the first 16 GiB read-only,
plus its bounded 2-MiB writable ingress. Thus the two 128K configurations are
capacity-ineligible within the current TD view under full CXL KV residency,
not inherently beyond the new board's physical capacity. Expanding the TD
view requires matching its driver bounds and measured deployment identity.
Keep these configurations in the outcome ledger; do not invent throughput,
truncate prompts, spill into DRAM or change KV precision. A lower bound
fitting at 64K does not establish an executable encrypted allocation.

Regenerate a separate plan (the tool refuses to overwrite an existing file):

```sh
python3 benchmarks/rq_eval/campaign.py \
  --model-config benchmarks/rq_eval/model-config.json \
  --cxl-bytes 17179869184 --output /tmp/rq-plan-review.json
```

The old `llm_cxl` and `ann_cxl` campaigns explicitly require CC off and are
not backends for this campaign. Do not relax their guards or relabel their
results. The full physical path still needs a same-lifetime SDOS identity,
matching signed runtime and TD policy, real native GPU submission/drain,
bounded ciphertext ingress, and actual GPU-origin KV export/import. Neither
a compile, a protocol simulation nor a CC-on GPU probe closes those gates.

The plan contains metric definitions, the CPU accounting boundary, stage
event fields, matching requirements, fault outcome fields and publication
rules. Clock-domain rate/offset calibration and uncertainty are required
before cross-device timestamp subtraction. Preserve overlapping spans;
do not sum them to manufacture end-to-end latency. Physical stage timing
cannot be substituted by existing RTL cycles. Absent stages are inapplicable,
not measured zero. Save all operations from each warmed-up RQ3 window of at
least 30 seconds and preserve outstanding requests at the window boundary.

The updated paper is in `69b9d800c6776c7b3e614828/sections/evaluation.tex`.
Its pending physical cases remain explicit. Historical component and CC-off
measurements are retained with their original scope, and the earlier complete
evaluation text remains in the paper's `experiments/legacy-evaluation/`.
