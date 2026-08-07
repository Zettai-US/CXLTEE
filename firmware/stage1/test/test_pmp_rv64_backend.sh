#!/usr/bin/env bash
set -euo pipefail

stage1_dir="$(cd "$(dirname "$0")/.." && pwd)"
object="${TMPDIR:-/tmp}/sb_pmp_riscv.$$.o"
dump="${TMPDIR:-/tmp}/sb_pmp_riscv.$$.dump"
trap 'rm -f "$object" "$dump"' EXIT

riscv64-linux-gnu-gcc -march=rv64imac_zicsr_zifencei -mabi=lp64 -mcmodel=medany \
    -nostdlib -nostartfiles -ffreestanding -fno-pie -Os \
    -Wall -Wextra -Werror -I"$stage1_dir/include" \
    -c "$stage1_dir/src/sb_pmp_riscv.c" -o "$object"
riscv64-linux-gnu-objdump -d "$object" > "$dump"

for csr in pmpcfg0 pmpaddr0 pmpaddr1 pmpaddr2 pmpaddr3 \
           pmpaddr4 pmpaddr5 pmpaddr6 pmpaddr7; do
    if ! grep -q "$csr" "$dump"; then
        echo "FAIL: RV64 PMP backend does not access $csr" >&2
        exit 1
    fi
done
if ! grep -q 'fence' "$dump"; then
    echo "FAIL: RV64 PMP backend has no post-lock fence" >&2
    exit 1
fi

echo "PASS: RV64 backend accesses all eight PMP entries and fences"
