#!/usr/bin/env bash
set -euo pipefail

ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
GEN="$ROOT/hardware_test_design/common/rv64/gen-collateral"
TB="$ROOT/hardware_test_design/common/rv64/tb/tb_rocket_private_memory.sv"
PMP_TB="$ROOT/hardware_test_design/common/rv64/tb/tb_rocket_pmp_checker.sv"
MEMS="$GEN/chipyard.harness.TestHarness.IA780iCXLTEERocketConfig.top.mems.v"
OUT=${ROCKET_SIM_MDIR:-/tmp/cxltee_rocket_private_sim}
PMP_OUT=${ROCKET_PMP_SIM_MDIR:-/tmp/cxltee_rocket_pmp_sim}
JOBS=${ROCKET_SIM_JOBS:-4}

if [[ ! -f "$GEN/DigitalTop.sv" || ! -f "$GEN/filelist.f" || ! -f "$MEMS" ]]; then
    printf 'FAIL: generated Rocket collateral or SRAM models are missing\n' >&2
    exit 1
fi

if ! grep -q 'nPMPs = 16' \
    "$ROOT/hardware_test_design/common/rv64/generator/CXLTEERocketConfig.scala"; then
    printf 'FAIL: Rocket configuration does not request 16 PMP entries\n' >&2
    exit 1
fi

if [[ $(grep -o 'io_pmp_[0-9][0-9]*_cfg_a' "$GEN/PMPChecker_s3.sv" | sort -u | wc -l) -lt 16 ]]; then
    printf 'FAIL: generated Rocket PMP checker exposes fewer than 16 entries\n' >&2
    exit 1
fi

cd "$GEN"
verilator --binary --timing -Wno-fatal --build-jobs "$JOBS" \
    --top-module tb_rocket_private_memory --Mdir "$OUT" \
    -f "$GEN/filelist.f" \
    "$GEN/DigitalTop.sv" "$MEMS" "$TB"

cd "$ROOT"
"$OUT/Vtb_rocket_private_memory"

verilator --binary --timing -Wno-fatal --build-jobs "$JOBS" \
    --top-module tb_rocket_pmp_checker --Mdir "$PMP_OUT" \
    "$GEN/PMPChecker_s3.sv" "$PMP_TB"

"$PMP_OUT/Vtb_rocket_pmp_checker"
