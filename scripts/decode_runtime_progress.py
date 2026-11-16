#!/usr/bin/env python3
"""Decode the existing public JTAG boot probe; never grants admission.

Milestones are observations from the matched signed firmware. A WAIT_TD
milestone is not a certificate-possession proof or completed provisioning.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re

PHASES = (
    None, "enter", "gpu_policy", "identity_open", "identity_opened", "wait_td",
    "td_ready", "clock_ready", "td_admitted", "gpu_session", "gpu_verified",
    "rm_keys", "rm_ready",
)
CLOCK_PHASES = (None, "policy_digest", "sdm_entropy", "counter_read",
                "challenge_construction", "mailbox_exchange", "signature_verification")
GPU_PHASES = dict(enumerate(("gpu_keyed", "gpu_cert_parse", "gpu_cert_verify",
                             "gpu_peer_auth", "gpu_attest", "gpu_report_verify", "gpu_boot_keys",
                             "gpu_boot_cert_verify", "gpu_report_time_ready",
                             "gpu_report_current_verified", "gpu_report_lease_verify"), 0x20))
NATIVE_PHASES = dict(enumerate(("native_bind", "native_bound", "native_reserve",
                              "native_queued", "native_query", "native_pending",
                              "native_result", "native_ack", "native_acked"), 0x30))
SERVICE_PHASES = GPU_PHASES | NATIVE_PHASES


def decode(text):
    observations = []
    for elapsed, raw in re.findall(r"^SNAPSHOT (\d+) ([0-9a-fA-F]{32})$", text, re.M):
        value = int(raw, 16)
        if value >> 112 != 0x3251:
            raise ValueError("Unexpected public probe tag")
        boot = value & ((1 << 64) - 1)
        if (boot >> 16) & 0xffff != 0x5331:
            raise ValueError("Unexpected boot diagnostic tag")
        firmware, flags = boot >> 32, boot & 0xffff
        ready = (value >> 96) & 0xffff
        if ready & 0x400:
            raise ValueError("Reserved readiness bit set")
        marker, phase = firmware >> 24, firmware & 0xffffff
        item = {"time_ms": int(elapsed), "firmware": f"{firmware:08x}",
                "boot_flags": f"{flags:04x}", "readiness": f"{ready:04x}",
                "heartbeat": (value >> 64) & 0xffffffff,
                "boot_state": flags & 7, "boot_error": flags >> 8,
                "bulk_enabled": bool(flags & 8), "control_enabled": bool(flags & 16),
                "root_live": bool(flags & 32), "runtime_admitted": bool(flags & 64),
                "zeroizing": bool(flags & 128)}
        if marker in (0xb0, 0xbf):
            if not 1 <= phase < len(PHASES) and phase not in SERVICE_PHASES:
                raise ValueError("Unknown runtime milestone")
            item.update(phase=SERVICE_PHASES[phase] if phase in SERVICE_PHASES else PHASES[phase],
                        failed=marker == 0xbf)
            if marker == 0xb0:
                if (item["boot_error"] or item["zeroizing"] or
                    not item["runtime_admitted"] or not item["root_live"] or
                    not item["control_enabled"] or item["boot_state"] not in (3, 4)):
                    raise ValueError("Runtime milestone without live Stage1 admission")
                if phase != 12 and phase not in NATIVE_PHASES and (item["bulk_enabled"] or item["boot_state"] != 3):
                    raise ValueError("Data plane enabled before runtime service ready")
        elif marker == 0xb1:
            if not 1 <= phase < len(CLOCK_PHASES):
                raise ValueError("Unknown clock initialization milestone")
            if (item["boot_error"] or item["zeroizing"] or item["bulk_enabled"] or
                not item["runtime_admitted"] or not item["root_live"] or
                not item["control_enabled"] or item["boot_state"] != 3):
                raise ValueError("Clock initialization without live Stage1 control-only admission")
            item.update(phase="clock_initialization", clock_phase=CLOCK_PHASES[phase], failed=False)
        observations.append(item)
    if not observations:
        raise ValueError("No public probe samples")
    milestones = [x for x in observations if "phase" in x]
    last = observations[-1]
    stable = len(observations) >= 10 and all(
        x["firmware"] == last["firmware"] and x["boot_flags"] == last["boot_flags"]
        for x in observations[-10:])
    failures = [x for x in observations if x.get("failed") or x["boot_error"] or
                x["boot_state"] in (5, 6, 7)]
    return {
        "samples": len(observations), "last": last,
        "milestones": list(dict.fromkeys(x["phase"] for x in milestones)),
        "stable_last_ten": stable,
        "waiting_for_td_observed": stable and last.get("phase") == "wait_td" and not failures,
        "rm_ready_observed": stable and last.get("phase") == "rm_ready" and not failures,
        "failure_observed": bool(failures), "failures": failures[:3],
        "cryptographic_possession_verified": False,
        "provisioning_complete": False, "physical_e2e_passed": False,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("transcript", type=Path)
    args = parser.parse_args()
    result = decode(args.transcript.read_text())
    result["transcript_sha256"] = hashlib.sha256(args.transcript.read_bytes()).hexdigest()
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
