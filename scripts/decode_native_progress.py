#!/usr/bin/env python3
"""Decode read-only NDAT snapshots; these are diagnostic states, not RQ timings.

Counters saturate at 255 and count cycles with a handshake, not transactions
or bytes. The two admitted-port counters OR simultaneous port handshakes.
JTAG reads E350 and NDAT sequentially; their snapshots are not simultaneous.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re

COUNTERS = ("hip_aw0", "hip_w0", "hip_aw1", "hip_w1", "admitted_aw_any",
            "admitted_w_any", "native_mc_aw", "native_mc_b")
FLAGS = ("cleanup_done", "session_valid", "mc_busy", "endpoint_busy",
         "k1_authenticated", "authority_valid", "admission_enabled", "external_revoke")
PORT_STATES = ("idle", "data", "response", "final")
REPLAY_STATES = ("idle", "address", "data", "response", "done")


def decode(text):
    transitions = []
    previous = None
    samples = 0
    decreases = []
    max_counts = dict.fromkeys(COUNTERS, 0)
    saturated = set()
    for line in text.splitlines():
        if not line.startswith("NDATA "):
            continue
        match = re.fullmatch(r"NDATA (\d+) (\d+) ([0-9a-fA-F]{32})", line)
        if not match:
            raise ValueError("Malformed NDAT sample")
        start, end = map(int, match.group(1, 2))
        raw = match.group(3).lower()
        value = int(raw, 16)
        if value >> 104 != 0x4e4401:
            raise ValueError("Unexpected NDAT tag or version")
        if start > end or (previous and start < previous["read_end_ms"]):
            raise ValueError("Unordered JTAG read intervals")
        flags, progress = (value >> 96) & 255, (value >> 64) & 0xffffffff
        replay, unique = (progress >> 10) & 7, (progress >> 13) & 127
        if progress & 63 or replay >= len(REPLAY_STATES) or unique > 68:
            raise ValueError("Invalid collector state or reserved bits")
        counts = {name: (value >> (8 * i)) & 255 for i, name in enumerate(COUNTERS)}
        if previous:
            falling = [name for name in COUNTERS if counts[name] < previous["handshake_cycles"][name]]
            if falling:
                decreases.append({"read_start_ms": start, "counters": falling,
                                  "meaning": "counter discontinuity; possible reset, not proof of reset"})
        for name, count in counts.items():
            max_counts[name] = max(max_counts[name], count)
            if count == 255:
                saturated.add(name)
        item = dict(read_start_ms=start, read_end_ms=end, raw=raw,
                    flags={name: bool(flags & (1 << i)) for i, name in enumerate(FLAGS)},
                    scalar_error=(progress >> 24) & 255,
                    scalar_authenticated=bool(progress & (1 << 23)),
                    bound=bool(progress & (1 << 22)), aborted=bool(progress & (1 << 21)),
                    scrubbing=bool(progress & (1 << 20)), unique_lines=unique,
                    replay_state=REPLAY_STATES[replay],
                    port_states=[PORT_STATES[(progress >> shift) & 3] for shift in (8, 6)],
                    handshake_cycles=counts)
        if previous is None or raw != previous["raw"]:
            transitions.append(item)
        previous = item
        samples += 1
    if not samples:
        raise ValueError("No NDAT samples")
    return dict(kind="public_native_datapath_diagnostic", samples=samples, last=previous,
                transitions=transitions, maximum_observed_handshake_cycles=max_counts,
                saturated_counters=sorted(saturated), counter_discontinuities=decreases,
                clock="collector host JTAG read intervals; not calibrated FPGA stage timing",
                counters_are_bytes=False, counters_are_per_record=False,
                authentication_proven=False, application_benchmark=False)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("transcript", type=Path)
    args = parser.parse_args()
    raw = args.transcript.read_bytes()
    result = decode(raw.decode())
    result["transcript_sha256"] = hashlib.sha256(raw).hexdigest()
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
