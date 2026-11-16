#!/usr/bin/env python3
"""Check compiled Stage1 counter permissions required by the signed runtime.

This checks the explicit handoff instruction sequence, not source timestamps.
It is not a replacement for a physical clock or privilege-isolation test.
"""
import argparse
import json
import re
import subprocess
from pathlib import Path


def instructions(elf):
    text = subprocess.check_output(
        ["riscv64-linux-gnu-objdump", "-d", "-M", "no-aliases", str(elf)], text=True)
    result = []
    for line in text.splitlines():
        match = re.match(r"\s*([0-9a-f]+):\s+[0-9a-f]+\s+([^#]+)", line)
        if match:
            result.append((int(match[1], 16), re.sub(r"\s+", " ", match[2].strip())))
    return result


def check(stage1, runtime):
    run = instructions(runtime)
    if not any(re.match(r"csrr[sc] \w+,(?:cycle|0xc00),zero$", text) for _, text in run):
        return {"required": False, "reason": "runtime_has_no_cycle_read"}
    boot = instructions(stage1)
    returns = [i for i, (_, text) in enumerate(boot) if text == "mret"]
    if len(returns) != 1:
        raise ValueError("Expected one auditable Stage1 M-to-S handoff")
    # The explicit straight-line block uses t0=1 for both CSR writes.
    # Reject future compiler/assembly changes rather than guess semantics.
    block = [text for _, text in boot[max(0, returns[0] - 32):returns[0]]]
    choices = ("c.li t0,1", "addi t0,zero,1")
    expected = ("csrrc zero,mcountinhibit,t0", "csrrw zero,mcounteren,t0",
                "csrrw zero,scounteren,zero")
    starts = [i for i, text in enumerate(block) if text in choices]
    for start in starts:
        if tuple(block[start + 1:start + 4]) != expected:
            continue
        tail = block[start + 4:]
        if any(re.match(r"(?:b\w+|jal\w*|c\.[jb]\w*)\b", text) for text in tail):
            continue
        if any(re.search(r"\b(?:mcounteren|scounteren|mcountinhibit)\b", text) for text in tail):
            continue
        return {"required": True, "handoff_address": hex(boot[returns[0]][0]),
                "s_mode_cycle_enabled": True, "u_mode_cycle_disabled": True,
                "cycle_inhibition_cleared": True}
    raise ValueError("Runtime reads cycle but compiled Stage1 lacks the bounded counter handoff")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--stage1", type=Path, required=True)
    parser.add_argument("--runtime", type=Path, required=True)
    args = parser.parse_args()
    try:
        result = check(args.stage1, args.runtime)
    except (ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"COUNTER_HANDOFF FAIL: {error}\n")
    print(json.dumps(dict(status="PASS", physical_clock_verified=False, **result)))


if __name__ == "__main__":
    main()
