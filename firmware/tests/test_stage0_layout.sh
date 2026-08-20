#!/usr/bin/env bash
set -euo pipefail

firmware_dir="$(cd "$(dirname "$0")/.." && pwd)"
checker="$firmware_dir/tools/check_stage0_elf.py"

if [[ ! -x "$checker" ]]; then
    echo "FAIL: missing executable Stage 0 checker: $checker" >&2
    exit 1
fi

legacy_elf="$firmware_dir/boot_stub.elf"
if [[ -e "$legacy_elf" ]]; then
    if "$checker" "$legacy_elf" 0x80000000 0x80001000; then
        echo "FAIL: legacy boot_stub.elf unexpectedly satisfied Stage 0 policy" >&2
        exit 1
    fi
    echo "PASS: legacy dynamically linked/truncated image is rejected"
else
    echo "PASS: legacy boot stub is absent from the active firmware tree"
fi

make -C "$firmware_dir" stage0
"$checker" "$firmware_dir/stage0.elf" 0x80000000 0x80001000

test "$(wc -c < "$firmware_dir/stage0.bin")" -eq 4096
if riscv64-linux-gnu-nm "$firmware_dir/stage0.elf" |
   grep -Eq 'hmac|sha256|INSTALL_KEY|malloc|printf'; then
    echo "FAIL: Stage 0 contains a forbidden runtime dependency" >&2
    exit 1
fi
if grep -q 'CXLTEE_BOOT_STATUS_ROOT_TRUSTED' \
        "$firmware_dir/stage0/main.c"; then
    echo "FAIL: Stage 0 still requires evidence that only Stage 1 can verify" >&2
    exit 1
fi
if riscv64-linux-gnu-objdump -d "$firmware_dir/stage0.elf" |
   grep -Eq '(^|[[:space:],])sp([[:space:],]|$)'; then
    echo "FAIL: Stage 0 unexpectedly uses a stack" >&2
    exit 1
fi

echo "PASS: Stage 0 is bounded, static, stackless, and dependency-minimal"

overflow_elf="${TMPDIR:-/tmp}/cxltee-stage0-overflow.elf"
overflow_log="${TMPDIR:-/tmp}/cxltee-stage0-overflow.log"
rm -f "$overflow_elf" "$overflow_log"
if riscv64-linux-gnu-gcc \
    -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
    -nostdlib -nostartfiles -ffreestanding -fno-pie -static -no-pie \
    -Wl,--build-id=none -T "$firmware_dir/stage0/link.ld" \
    "$firmware_dir/tests/stage0_overflow.S" -o "$overflow_elf" \
    >"$overflow_log" 2>&1; then
    echo "FAIL: linker accepted a Stage 0 larger than 4 KiB" >&2
    rm -f "$overflow_elf" "$overflow_log"
    exit 1
fi
if ! grep -Eq 'will not fit|exceeds 4 KiB|overflowed' "$overflow_log"; then
    echo "FAIL: overflow build failed for an unexpected reason" >&2
    cat "$overflow_log" >&2
    rm -f "$overflow_elf" "$overflow_log"
    exit 1
fi
rm -f "$overflow_elf" "$overflow_log"
echo "PASS: a Stage 0 larger than 4 KiB fails before image generation"
