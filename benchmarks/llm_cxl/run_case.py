#!/usr/bin/env python3
import argparse, gc, hashlib, json, time
from pathlib import Path
import numpy as np
import torch
from transformers import AutoModelForCausalLM, AutoTokenizer
from kv_cache import ExplicitKV
from transformers.cache_utils import DynamicCache


class ReferenceKV(DynamicCache):
    """Unmodified Transformers cache semantics for a separate correctness control."""

    def evidence(self):
        return {
            "mode": "gpu_reference",
            "pool": {"kind": "gpu_vram"},
            "explicit_cpu_copy_bytes": 0,
            "allocation_in_timing": True,
        }

    def close(self):
        torch.cuda.synchronize()
        self.layers = []


p = argparse.ArgumentParser()
p.add_argument("--model", required=True)
p.add_argument("--prompt", type=int, required=True)
p.add_argument("--generate", type=int, required=True)
p.add_argument("--batch", type=int, required=True)
p.add_argument(
    "--mode",
    choices=["gpu_reference", "gpu", "dram_direct", "cxl_bounce", "cxl_direct"],
    required=True,
)
p.add_argument("--out", type=Path, required=True)
p.add_argument("--repeats", type=int, default=3)
a = p.parse_args()
torch.set_num_threads(4)
torch.manual_seed(271828)
torch.backends.cuda.matmul.allow_tf32 = False
model = (
    AutoModelForCausalLM.from_pretrained(
        a.model,
        local_files_only=True,
        dtype=torch.bfloat16,
        attn_implementation="sdpa",
    )
    .to("cuda")
    .eval()
)
tok = AutoTokenizer.from_pretrained(a.model, local_files_only=True)
base = tok.encode(
    "Explain the following technical report clearly. A computer system stores previous attention keys and values to continue generating text. Compare memory placement, transfer cost, and response latency. ",
    add_special_tokens=False,
)
prompt = (base * ((a.prompt + len(base) - 1) // len(base)))[: a.prompt]
inputs = torch.tensor([prompt for _ in range(a.batch)], device="cuda", dtype=torch.long)
result = {
    "schema_version": 1,
    "model": a.model,
    "prompt_tokens": a.prompt,
    "generated_tokens_per_sequence": a.generate,
    "batch": a.batch,
    "max_sequence_tokens": a.prompt + a.generate,
    "mode": a.mode,
    "security": "native host GPU CC OFF; no FPGA crypto translation",
    "prompt_style": "fixed public technical text repeated/truncated; identical batch requests",
    "cache_policy": "synchronous per-layer offload; no speculative decode or cross-layer prefetch",
    "samples": [],
    "status": "RUNNING",
}


def save():
    a.out.write_text(json.dumps(result, indent=2) + "\n")


save()
try:
    for repeat in range(-1, a.repeats):
        cache = (
            ReferenceKV(config=model.config)
            if a.mode == "gpu_reference"
            else ExplicitKV(model.config, a.batch, a.prompt + a.generate, a.mode)
        )
        try:
            placement = cache.evidence()
            torch.cuda.synchronize()
            torch.cuda.reset_peak_memory_stats()
            steps = []
            tokens = []
            cpu_begin = time.process_time()
            start = time.perf_counter()
            with torch.inference_mode():
                out = model(
                    input_ids=inputs,
                    past_key_values=cache,
                    use_cache=True,
                    logits_to_keep=1,
                )
                next_token = out.logits[:, -1, :].argmax(-1, keepdim=True)
                tokens.append(next_token)
                del out
                torch.cuda.synchronize()
                first = time.perf_counter()
                ttft = first - start
                for _ in range(a.generate - 1):
                    t = time.perf_counter()
                    out = model(
                        input_ids=next_token,
                        past_key_values=cache,
                        use_cache=True,
                        logits_to_keep=1,
                    )
                    next_token = out.logits[:, -1, :].argmax(-1, keepdim=True)
                    tokens.append(next_token)
                    del out
                    torch.cuda.synchronize()
                    steps.append(time.perf_counter() - t)
            end = time.perf_counter()
            cpu_s = time.process_time() - cpu_begin
            output = torch.cat(tokens, dim=1).cpu().numpy()
            sample = {
                "repeat": repeat,
                "warmup": repeat < 0,
                "ttft_ms": ttft * 1000,
                "decode_step_ms": np.array(steps).tolist(),
                "tpot_median_ms": float(np.median(steps) * 1000),
                "tpot_p95_ms": float(np.percentile(steps, 95) * 1000),
                "total_s": end - start,
                "output_tokens_per_s": a.batch * a.generate / (end - start),
                "decode_tokens_per_s": a.batch * (a.generate - 1) / (end - first),
                "process_cpu_s": cpu_s,
                "peak_allocated_gpu_bytes": torch.cuda.max_memory_allocated(),
                "token_sha256": hashlib.sha256(output.tobytes()).hexdigest(),
                "tokens_shape": list(output.shape),
                "placement": placement,
                "transfers": cache.evidence(),
            }
            # Store the raw per-step series in milliseconds, consistently with its label.
            sample["decode_step_ms"] = [x * 1000 for x in steps]
            result["samples"].append(sample)
            save()
        finally:
            cache.close()
            del cache
            gc.collect()
            torch.cuda.empty_cache()
    result["status"] = "CASE_COMPLETE_NOT_YET_PAIRED"
    save()
except BaseException as error:
    result["status"] = "FAILED"
    result["error"] = type(error).__name__ + ": " + str(error)
    save()
    raise
