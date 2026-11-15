"""Scoped host quiesce, health and CPU placement helpers reused from the LLM campaign."""

import os,re,signal,subprocess,time
from pathlib import Path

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

def cpu_plan(budgets):
    """Use one thread per physical core on node 0, with a separate observer."""
    allowed = os.sched_getaffinity(0)
    cores = {}
    topology = call(["lscpu", "-p=CPU,CORE,SOCKET,NODE"])
    for line in topology.splitlines():
        if line.startswith("#"):
            continue
        cpu, core, socket, node = map(int, line.split(","))
        if node == 0 and cpu in allowed:
            cores.setdefault((socket, core), cpu)
    candidates = sorted(cores.values())
    # Keep the first core available for housekeeping and the second for sampling.
    if len(candidates) < max(budgets) + 2:
        raise RuntimeError("Insufficient distinct node-0 cores for requested CPU budgets")
    return {"kind": "host_cpu_budget", "vm_vcpus": None,
            "budgets": budgets, "observer_cpu": candidates[1],
            "affinities": {str(n): candidates[2:2+n] for n in budgets},
            "exclusive_cpu_isolation": False, "lscpu": topology}
