#!/usr/bin/env bash
set -euo pipefail

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CY_DIR="${BASE_DIR}/external/chipyard"
RELEASE_RTL="${BASE_DIR}/relelase/qsys/rv64/rv64.v"

# Find generated Verilog
GENERATED_RTL=$(find "${CY_DIR}/sims/verilator/generated-src" -name "*.v" -type f 2>/dev/null | head -1)

if [ -z "${GENERATED_RTL}" ]; then
    echo "ERROR: No generated Verilog found in ${CY_DIR}/sims/verilator/generated-src"
    echo "Run chipyard build first: cd ${CY_DIR}/sims/verilator && make verilog CONFIG=IA780iRocketConfig"
    exit 1
fi

echo "Found generated RTL: ${GENERATED_RTL}"
echo "Creating symlink: ${RELEASE_RTL} -> ${GENERATED_RTL}"

# Backup existing file if it's not a symlink
if [ -f "${RELEASE_RTL}" ] && [ ! -L "${RELEASE_RTL}" ]; then
    echo "Backing up existing ${RELEASE_RTL} to ${RELEASE_RTL}.backup"
    mv "${RELEASE_RTL}" "${RELEASE_RTL}.backup"
fi

# Create symlink
ln -sf "${GENERATED_RTL}" "${RELEASE_RTL}"

echo "Done! ${RELEASE_RTL} now points to ${GENERATED_RTL}"
ls -lh "${RELEASE_RTL}"
