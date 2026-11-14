#!/usr/bin/env python3
import argparse, gc, hashlib, json, os, resource, time
from pathlib import Path
from resource_metrics import MemoryObserver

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
p.add_argument("--cpu-threads", type=int, default=4)
p.add_argument("--cpu-set", help="Comma-separated host CPU IDs; this is not a VM vCPU setting")
p.add_argument("--observer-cpu", type=int)
p.add_argument("--cpu-wait-policy", choices=["inherit", "active", "passive"], default="inherit")
a = p.parse_args()
if a.cpu_threads < 1:
    p.error("--cpu-threads must be positive")
if a.cpu_set:
    selected = {int(value) for value in a.cpu_set.split(",")}
    if not selected or not selected.issubset(os.sched_getaffinity(0)):
        p.error("--cpu-set must be a nonempty subset of the allowed CPUs")
    os.sched_setaffinity(0, selected)
os.environ["OMP_NUM_THREADS"] = str(a.cpu_threads)
os.environ["MKL_NUM_THREADS"] = str(a.cpu_threads)
os.environ["OPENBLAS_NUM_THREADS"] = str(a.cpu_threads)
if a.cpu_wait_policy != "inherit":
    os.environ["OMP_WAIT_POLICY"] = a.cpu_wait_policy.upper()
    if a.cpu_wait_policy == "passive":
        os.environ["KMP_BLOCKTIME"] = "0"
        os.environ["GOMP_SPINCOUNT"] = "0"
    else:
        os.environ.pop("KMP_BLOCKTIME", None)
        os.environ.pop("GOMP_SPINCOUNT", None)
import numpy as np
import torch
from transformers import AutoModelForCausalLM, AutoTokenizer
from kv_cache import ExplicitKV
from transformers.cache_utils import DynamicCache


class ReferenceKV(DynamicCache):
    """Unmodified Transformers cache semantics for a separate correctness control."""

    def evidence(self):
        return {"mode": "gpu_reference", "pool": {"kind": "gpu_vram"},
                "explicit_cpu_copy_bytes": 0, "allocation_in_timing": True}

    def close(self):
        torch.cuda.synchronize()
        self.layers = []


torch.set_num_threads(a.cpu_threads)
torch.set_num_interop_threads(1)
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
    "schema_version": 2,
    "model": a.model,
    "prompt_tokens": a.prompt,
    "generated_tokens_per_sequence": a.generate,
    "batch": a.batch,
    "max_sequence_tokens": a.prompt + a.generate,
    "mode": a.mode,
    "security": "native host GPU CC OFF; no FPGA crypto translation",
    "cpu_configuration": {"kind": "host_cpu_budget", "vm_vcpus": None,
                          "affinity": sorted(os.sched_getaffinity(0)),
                          "intraop_threads": torch.get_num_threads(),
                          "interop_threads": torch.get_num_interop_threads(),
                          "wait_policy_profile": a.cpu_wait_policy,
                          "thread_environment": {key: os.environ.get(key) for key in
                              ("OMP_NUM_THREADS", "MKL_NUM_THREADS", "OPENBLAS_NUM_THREADS",
                               "OMP_WAIT_POLICY", "KMP_BLOCKTIME", "GOMP_SPINCOUNT")},
                          "parallel_runtime": torch.__config__.parallel_info()},
    "model_gpu_allocated_bytes": torch.cuda.memory_allocated(),
    "prompt_style": "fixed public technical text repeated/truncated; identical batch requests",
    "cache_policy": "synchronous per-layer offload; no speculative decode or cross-layer prefetch",
    "samples": [],
    "status": "RUNNING",
}


def save():
    a.out.write_text(json.dumps(result, indent=2) + "\n")


save()
observer = MemoryObserver(a.observer_cpu)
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
            memory_baseline = observer.start()
            usage_begin = resource.getrusage(resource.RUSAGE_SELF)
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
            usage_end = resource.getrusage(resource.RUSAGE_SELF)
            memory_footprint = observer.stop()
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
                "cpu_user_s": usage_end.ru_utime - usage_begin.ru_utime,
                "cpu_system_s": usage_end.ru_stime - usage_begin.ru_stime,
                "cpu_s_per_output_token": cpu_s / (a.batch * a.generate),
                "cpu_core_equivalents": cpu_s / (end - start),
                "cpu_budget_utilization_pct": 100 * cpu_s / (end - start) / len(os.sched_getaffinity(0)),
                "voluntary_context_switches": usage_end.ru_nvcsw - usage_begin.ru_nvcsw,
                "involuntary_context_switches": usage_end.ru_nivcsw - usage_begin.ru_nivcsw,
                "minor_faults": usage_end.ru_minflt - usage_begin.ru_minflt,
                "major_faults": usage_end.ru_majflt - usage_begin.ru_majflt,
                "memory_before_inference": memory_baseline["baseline"],
                "memory_footprint": memory_footprint,
                "peak_allocated_gpu_bytes": torch.cuda.max_memory_allocated(),
                "peak_reserved_gpu_bytes": torch.cuda.max_memory_reserved(),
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
finally:
    observer.close()
