#!/usr/bin/env bash
set -euo pipefail

# Build Chipyard RTL for IA780iRocketConfig and collect outputs.
# Prereqs: Java 11+, sbt. Chipyard cloned under external/chipyard.

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CY_DIR="${BASE_DIR}/external/chipyard"
OUT_DIR="${BASE_DIR}/output/rtl"

if [ ! -d "${CY_DIR}" ]; then
  echo "Chipyard not found at ${CY_DIR}. Run scripts/fetch_and_patch_sources.sh first." >&2
  exit 1
fi

# Initialize Chipyard submodules and setup build environment
echo "[chipyard] Running build-setup.sh to initialize submodules..."
cd "${CY_DIR}"
if [ ! -f ".chipyard-setup-complete" ]; then
  if [ -d ".conda-env" ] || [ -d ".conda-lock-env" ]; then
    echo "[chipyard] Conda environments already exist, skipping setup (creating marker file)"
    touch .chipyard-setup-complete
  else
    ./build-setup.sh riscv-tools
    touch .chipyard-setup-complete
    echo "[chipyard] Build setup complete"
  fi
else
  echo "[chipyard] Build setup already completed (skipping)"
fi

echo "[chipyard] Adding IA780iRocketConfig to RocketConfigs.scala"
ROCKET_CONFIGS="${CY_DIR}/generators/chipyard/src/main/scala/config/RocketConfigs.scala"
if ! grep -q "IA780iRocketConfig" "${ROCKET_CONFIGS}"; then
  # Add the config with coherence at the end of the file
  cat >> "${ROCKET_CONFIGS}" << 'EOF'

// Custom IA780i configuration with coherence
class IA780iRocketConfig extends Config(
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new chipyard.config.AbstractConfig)
EOF
  echo "[chipyard] IA780iRocketConfig added successfully"
else
  echo "[chipyard] IA780iRocketConfig already exists (skipping)"
fi

echo "[chipyard] Emitting Verilog for IA780iRocketConfig"
cd "${CY_DIR}/sims/verilator" && make CONFIG=IA780iRocketConfig verilog

echo "[collect] Searching for emitted Verilog"
mkdir -p "${OUT_DIR}"

# Try common locations across Chipyard versions
found=
while IFS= read -r -d '' f; do
  found="$f"
  break
done < <(find "${CY_DIR}" -type f -name "*.v" \( -path "*/verilog/*" -o -path "*/generated-src/*" \) -print0 | sort -z)

if [ -z "${found:-}" ]; then
  echo "No Verilog found. Check Chipyard build logs for errors." >&2
  exit 2
fi

echo "[copy] Example RTL: $found"
cp -f "$found" "${OUT_DIR}/top.v"

echo "[symlink] Creating symlink to rv64.v"
ln -sf "${BASE_DIR}/relelase/qsys/rv64/rv64.v" "${OUT_DIR}/rv64.v"

echo "[done] RTL staged at ${OUT_DIR}/top.v"
echo "[done] Symlink created at ${OUT_DIR}/rv64.v -> relelase/qsys/rv64/rv64.v"
echo "Update QSYS RTL: make -C relelase rv64-update RTL_FILE=${OUT_DIR}/top.v"
