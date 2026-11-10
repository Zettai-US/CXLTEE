import hashlib
import re

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def parse_timing(path):
    text = path.read_text()
    entries = []
    for block in re.split(r"\n\s*\n", text):
        kind = re.search(r"^Type\s*:\s*(.+)$", block, re.M)
        if not kind:
            continue
        slack = re.search(r"^Slack\s*:\s*(-?\d+(?:\.\d+)?)\s*$", block, re.M)
        if not slack:
            raise ValueError("Missing numeric slack: " + kind[1])
        corner = re.search(r"^Corner\s*:\s*(.+)$", block, re.M)
        entries.append({"type": kind[1], "slack_ns": float(slack[1]),
                        "corner": corner[1] if corner else None})
    required = ("Setup '", "Hold '", "Recovery '", "Removal '",
                "Setup Data Delay '", "Minimum Pulse Width '", "Net Delay '")
    for prefix in required:
        if not any(e["type"].startswith(prefix) for e in entries):
            raise ValueError("Missing timing category: " + prefix)
    skew_corners = {e["type"].split(" Max Skew")[0]
                    for e in entries if " Max Skew '" in e["type"]}
    if len(skew_corners) != 5:
        raise ValueError("Expected all five max-skew corners: " + repr(skew_corners))
    groups = {}
    for entry in entries:
        kind = entry["type"].split(" '")[0]
        groups[kind] = min(groups.get(kind, float("inf")), entry["slack_ns"])
    failures = [e for e in entries if e["slack_ns"] < 0]
    return {"timing_met": not failures, "entry_count": len(entries),
            "minimum_slack_ns": groups, "violations": failures,
            "summary_sha256": digest(path)}

