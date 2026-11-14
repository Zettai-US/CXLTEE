#!/usr/bin/env python3
"""Run scoped CC-OFF CXL KV experiments and restore the existing GPU batch."""

import argparse, fcntl, hashlib, json, os, random, re, signal, subprocess, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
MODEL = "/home/jcsu/.cache/huggingface/hub/models--Qwen--Qwen3-4B-Instruct-2507/snapshots/cdbee75f17c01a7cc42f958dc650907174af0554"
PY = "/home/jcsu/Dev/nvclc/.venv/bin/python"
PREFIX = [
    "runuser",
    "-u",
    "jcsu",
    "--",
    "env",
    "XDG_RUNTIME_DIR=/run/user/1001",
    "DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/1001/bus",
    "systemctl",
    "--user",
]


def call(argv, timeout=120):
    return subprocess.check_output(
        argv, text=True, stderr=subprocess.STDOUT, timeout=timeout
    )


def unit(name):
    return dict(
        s.split("=", 1)
        for s in call(
            PREFIX
            + [
                "show",
                name,
                "-p",
                "ActiveState",
                "-p",
                "MainPID",
                "-p",
                "ExecStart",
                "-p",
                "Triggers",
            ]
        ).splitlines()
        if "=" in s
    )


def unused_dax():
    for p in Path("/proc").iterdir():
        if not p.name.isdigit() or int(p.name) == os.getpid():
            continue
        try:
            if "/dev/dax" in (p / "maps").read_text():
                raise RuntimeError("DAX in use by PID " + p.name)
            for f in (p / "fd").iterdir():
                try:
                    target = os.readlink(f)
                except FileNotFoundError:
                    continue
                if target.startswith("/dev/dax"):
                    raise RuntimeError("Open DAX descriptor in PID " + p.name)
        except (FileNotFoundError, ProcessLookupError):
            pass


def run_child(argv, log, timeout):
    child = subprocess.Popen(
        argv, stdout=log, stderr=subprocess.STDOUT, start_new_session=True
    )
    try:
        child.wait(timeout=timeout)
        return child
    finally:
        if child.poll() is None:
            os.killpg(child.pid, signal.SIGTERM)
            try:
                child.wait(timeout=30)
            except subprocess.TimeoutExpired:
                os.killpg(child.pid, signal.SIGKILL)
                child.wait(timeout=30)


def check_kernel(output, suffix):
    before = (output / "kernel-before.log").read_text().splitlines()
    after = call(["dmesg", "--color=never"])
    (output / ("kernel-" + suffix + ".log")).write_text(after)
    previous = set(before)
    new = [line for line in after.splitlines() if line not in previous]
    errors = [
        line
        for line in new
        if re.search(
            r"NVRM: Xid|Machine check|Hardware Error|Uncorrected|Uncorrectable|AER:.*error|PCI.*SERR",
            line,
            re.I,
        )
    ]
    if errors:
        raise RuntimeError("New hardware errors: " + "; ".join(errors))


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--stage", choices=["qualification", "matrix"], required=True)
    a = p.parse_args()
    output = HERE / a.stage
    output.mkdir(exist_ok=False)
    state = {
        "status": "PREFLIGHT",
        "security": "CC OFF host inference; no FPGA crypto translation",
        "phase": a.stage,
        "started_utc": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
        "cases": [],
        "source_hashes": {
            f.name: hashlib.sha256(f.read_bytes()).hexdigest()
            for f in HERE.glob("*.py")
        },
    }

    def save():
        state["updated_utc"] = time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())
        t = output / "state.tmp"
        t.write_text(json.dumps(state, indent=2) + "\n")
        t.replace(output / "state.json")

    save()
    paused = False
    lock = open("/run/lock/cxltee-llm-kv.lock", "w")
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)

    def interrupt(signum, frame):
        raise RuntimeError("Campaign interrupted by signal " + str(signum))

    signal.signal(signal.SIGTERM, interrupt)
    signal.signal(signal.SIGINT, interrupt)
    try:
        unused_dax()
        from inspect_fpga_gpu_source import inspect_topology

        state["topology"] = inspect_topology(Path("/sys"), "dax6.0", "0000:3b:00.0")
        state["boot_id"] = Path("/proc/sys/kernel/random/boot_id").read_text().strip()
        state["gpu_before"] = call(
            [
                "nvidia-smi",
                "--query-gpu=pci.bus_id,uuid,driver_version,memory.total",
                "--format=csv,noheader",
            ]
        )
        state["cc_before"] = call(["nvidia-smi", "conf-compute", "-q"])
        assert "CC State                   : OFF" in state["cc_before"], (
            "This campaign only qualifies CC OFF"
        )
        state["timer_before"] = unit("nvclc-eval.timer")
        state["service_before"] = unit("nvclc-eval.service")
        assert state["timer_before"]["Triggers"] == "nvclc-eval.service"
        assert (
            "/home/jcsu/Dev/nvclc/experiments/e2e/eval_tick.sh"
            in state["service_before"]["ExecStart"]
        )
        save()
        paused = True
        call(PREFIX + ["stop", "nvclc-eval.timer"])
        call(PREFIX + ["stop", "--no-block", "nvclc-eval.service"])
        for _ in range(120):
            s = unit("nvclc-eval.service")
            if s["ActiveState"] in ("inactive", "failed") and s["MainPID"] == "0":
                break
            time.sleep(1)
        else:
            raise RuntimeError("Scoped GPU workload did not stop")
        users = call(
            ["nvidia-smi", "--query-compute-apps=pid", "--format=csv,noheader"]
        ).strip()
        assert not users, "Unrelated GPU consumer remains: " + users
        (output / "kernel-before.log").write_text(call(["dmesg", "--color=never"]))
        state["status"] = "CUDA_DAX_TRANSFER_QUALIFICATION"
        save()
        with (output / "probe.log").open("w") as log:
            result = run_child([PY, str(HERE / "probe_transfer.py")], log, 120)
        assert result.returncode == 0, (
            "Physical DAX transfer probe failed; see probe.log"
        )
        check_kernel(output, "after-probe")
        if a.stage == "matrix":
            q = json.loads((HERE / "qualification/state.json").read_text())
            assert q["status"] == "COMPLETE_AND_WORKLOAD_RESTORED"
        configs = (
            [(64, 8, 1), (512, 8, 4)]
            if a.stage == "qualification"
            else [
                (n, g, b)
                for n in (512, 2048, 8192, 32768)
                for g in (128, 512)
                for b in (1, 4, 8)
            ]
        )
        random.Random(20261114).shuffle(configs)
        if a.stage == "matrix":
            # Start with a bounded measured pair before the long contexts.
            configs.remove((512, 128, 1))
            configs.insert(0, (512, 128, 1))
        state["status"] = "RUNNING_CASES"
        save()
        for prompt, generate, batch in configs:
            expected = None
            modes = ["dram_direct", "cxl_bounce", "cxl_direct"]
            random.Random(prompt + generate + batch).shuffle(modes)
            for mode in (
                ["gpu_reference", "gpu"] if a.stage == "qualification" else ["gpu"]
            ) + modes:
                item = {
                    "prompt": prompt,
                    "generate": generate,
                    "batch": batch,
                    "mode": mode,
                }
                state["cases"].append(item)
                kv_bytes = 36 * 2 * batch * 8 * (prompt + generate) * 128 * 2
                if (
                    mode.startswith("cxl_")
                    and kv_bytes > state["topology"]["size_bytes"]
                ):
                    item.update(status="SKIPPED_CXL_CAPACITY", required_bytes=kv_bytes)
                    save()
                    continue
                name = f"p{prompt}-g{generate}-b{batch}-{mode}"
                out = output / (name + ".json")
                item.update(status="RUNNING", result=out.name)
                save()
                with (output / (name + ".log")).open("w") as log:
                    result = run_child(
                        [
                            "numactl",
                            "--cpunodebind=0",
                            "--membind=0",
                            PY,
                            str(HERE / "run_case.py"),
                            "--model",
                            MODEL,
                            "--prompt",
                            str(prompt),
                            "--generate",
                            str(generate),
                            "--batch",
                            str(batch),
                            "--mode",
                            mode,
                            "--out",
                            str(out),
                            "--repeats",
                            "1" if a.stage == "qualification" else "3",
                        ],
                        log,
                        7200,
                    )
                assert result.returncode == 0, name + " failed; inspect retained log"
                data = json.loads(out.read_text())
                assert data["status"] == "CASE_COMPLETE_NOT_YET_PAIRED"
                hashes = {v["token_sha256"] for v in data["samples"]}
                assert len(hashes) == 1, name + " non-repeatable output"
                digest = hashes.pop()
                if expected is None:
                    expected = digest
                assert digest == expected, (
                    name + " differs from GPU-resident correctness control"
                )
                check_kernel(output, "latest")
                item.update(status="PAIRED_OUTPUT_VERIFIED", token_sha256=digest)
                save()
        state["status"] = "CASES_COMPLETE"
        save()
    except BaseException as error:
        state["status"] = "FAILED"
        state["error"] = type(error).__name__ + ": " + str(error)
        save()
    finally:
        if paused:
            try:
                unused_dax()
                if state["timer_before"]["ActiveState"] == "active":
                    call(PREFIX + ["start", "nvclc-eval.timer"])
                elif state["service_before"]["ActiveState"] in ("active", "activating"):
                    call(PREFIX + ["start", "--no-block", "nvclc-eval.service"])
                state["restored_timer"] = unit("nvclc-eval.timer")
                state["restored_service"] = unit("nvclc-eval.service")
                state["dax_after"] = json.loads(call(["daxctl", "list", "-D"]))
                if state["status"] == "CASES_COMPLETE":
                    state["status"] = "COMPLETE_AND_WORKLOAD_RESTORED"
            except BaseException as error:
                state["restoration_error"] = str(error)
                state["status"] = "RECOVERY_REQUIRED"
        save()
    return 0 if state["status"] == "COMPLETE_AND_WORKLOAD_RESTORED" else 1


if __name__ == "__main__":
    raise SystemExit(main())
