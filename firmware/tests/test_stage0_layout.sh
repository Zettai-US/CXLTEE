#!/usr/bin/env bash
set -euo pipefail

firmware_dir="$(cd "$(dirname "$0")/.." && pwd)"
checker="$firmware_dir/tools/check_stage0_elf.py"

if [[ ! -x "$checker" ]]; then
    echo "FAIL: missing executable Stage 0 checker: $checker" >&2
    exit 1
fi

if "$checker" "$firmware_dir/boot_stub.elf" 0x80000000 0x80001000; then
    echo "FAIL: legacy boot_stub.elf unexpectedly satisfied Stage 0 policy" >&2
    exit 1
fi

echo "PASS: legacy dynamically linked/truncated image is rejected"
