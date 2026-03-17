#!/usr/bin/env bash
set -euo pipefail

# Build Chipyard RTL and link output to qsys project
# Generates IA780iTEERocketConfig: single HugeCore with TEE (U/S-mode, 16 PMPs, no FPU)
# Usage: ./scripts/build_chipyard_rtl.sh

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CY_DIR="${BASE_DIR}/external/chipyard"
OUT_DIR="${BASE_DIR}/output/rtl"
QSYS_RV64="${BASE_DIR}/relelase/qsys/rv64"
CONFIG_NAME="IA780iTEERocketConfig"

log() { echo "[build] $*"; }
err() { echo "[ERROR] $*" >&2; }
warn() { echo "[WARN] $*"; }

# =============================================================================
# Prerequisites
# =============================================================================

if [ ! -d "${CY_DIR}" ]; then
  err "Chipyard not found. Run scripts/fetch_and_patch_sources.sh first."
  exit 1
fi

if ! grep -rq "class ${CONFIG_NAME}" "${CY_DIR}/generators" 2>/dev/null; then
  err "${CONFIG_NAME} not found in Chipyard. Run scripts/fetch_and_patch_sources.sh first."
  exit 1
fi

check_prerequisites() {
  local missing=()
  if ! command -v dtc &> /dev/null; then
    missing+=("device-tree-compiler")
  fi
  if [ ! -x "/usr/lib/jvm/java-8-openjdk-amd64/bin/javac" ] && ! command -v javac &> /dev/null; then
    missing+=("openjdk-8-jdk")
  fi
  if [ ${#missing[@]} -gt 0 ]; then
    err "Missing: ${missing[*]}"
    err "Install: sudo apt-get install -y ${missing[*]}"
    exit 1
  fi
}

check_prerequisites

# =============================================================================
# Java Setup (Chipyard requires Java 8 or 11)
# =============================================================================

fix_java_version() {
  if [ -x "/usr/lib/jvm/java-8-openjdk-amd64/bin/javac" ]; then
    export JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64
  elif [ -x "/usr/lib/jvm/java-11-openjdk-amd64/bin/javac" ]; then
    export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
  else
    local java_ver
    java_ver=$(java -version 2>&1 | head -1 | grep -oP '"\K[0-9]+' || echo "0")
    if [ "$java_ver" -ge 17 ]; then
      err "Java $java_ver detected but no Java 8/11 JDK found."
      err "Install: sudo apt-get install -y openjdk-8-jdk"
      exit 1
    fi
    export JAVA_HOME="${JAVA_HOME:-$(dirname $(dirname $(readlink -f $(which java))))}"
  fi
  export PATH="$JAVA_HOME/bin:$PATH"
  log "Java: $(java -version 2>&1 | head -1)"
}

fix_java_version

# =============================================================================
# Chipyard Environment (firtool)
# =============================================================================

setup_chipyard_env() {
  local conda_env="${CY_DIR}/.conda-env"
  [ -d "${conda_env}/bin" ] && export PATH="${conda_env}/bin:$PATH"

  if ! command -v firtool &> /dev/null; then
    err "firtool not found. Run: cd ${CY_DIR} && ./build-setup.sh"
    exit 1
  fi
  log "firtool: $(firtool --version 2>&1 | grep CIRCT || echo 'available')"
}

setup_chipyard_env

# =============================================================================
# Build Setup
# =============================================================================

cd "${CY_DIR}"

if [ ! -f ".chipyard-setup-complete" ]; then
  if [ -d ".conda-env" ] || [ -d ".conda-lock-env" ]; then
    touch .chipyard-setup-complete
  else
    log "Running build-setup.sh..."
    ./build-setup.sh riscv-tools -s 6 -s 7 -s 8 -s 9 -s 10 || warn "build-setup.sh had issues, continuing..."
    touch .chipyard-setup-complete
  fi
fi

# =============================================================================
# Generate Verilog
# =============================================================================

log "Generating Verilog for ${CONFIG_NAME}..."
cd "${CY_DIR}/sims/verilator"

SBT_CMD="${JAVA_HOME}/bin/java -jar ${CY_DIR}/scripts/sbt-launch.jar"

if ! make CONFIG="$CONFIG_NAME" SBT="$SBT_CMD" verilog; then
  err "Verilog generation failed"
  exit 1
fi

# =============================================================================
# Collect Output
# =============================================================================

log "Collecting generated RTL..."
mkdir -p "${OUT_DIR}"

GEN_SRC_DIR=""
for pattern in \
  "${CY_DIR}/sims/verilator/generated-src/chipyard.harness.TestHarness.${CONFIG_NAME}" \
  "${CY_DIR}/sims/verilator/generated-src/chipyard.TestHarness.${CONFIG_NAME}" \
  "${CY_DIR}/sims/verilator/generated-src/*${CONFIG_NAME}*"
do
  for d in $pattern; do
    [ -d "$d/gen-collateral" ] && GEN_SRC_DIR="$d" && break 2
  done
done

if [ -z "$GEN_SRC_DIR" ]; then
  err "No generated source directory found"
  exit 2
fi

log "Found: $GEN_SRC_DIR"
[ -d "$GEN_SRC_DIR/gen-collateral" ] && cp -r "$GEN_SRC_DIR/gen-collateral" "${OUT_DIR}/"
cp -f "$GEN_SRC_DIR"/*.f "${OUT_DIR}/" 2>/dev/null || true

# =============================================================================
# Link RTL to QSYS Project
# =============================================================================

log "Linking RTL to qsys project..."
mkdir -p "${QSYS_RV64}"

# Symlink gen-collateral (relative path for portability)
[ -L "${QSYS_RV64}/gen-collateral" ] && rm "${QSYS_RV64}/gen-collateral"
ln -sf ../../../output/rtl/gen-collateral "${QSYS_RV64}/gen-collateral"

# Copy filelists
cp -f "${OUT_DIR}"/*.f "${QSYS_RV64}/" 2>/dev/null || true

# Symlink main design file
if [ -f "${OUT_DIR}/gen-collateral/DigitalTop.sv" ]; then
  ln -sf gen-collateral/DigitalTop.sv "${QSYS_RV64}/rv64.sv"
fi

# =============================================================================
# Summary
# =============================================================================

FILE_COUNT=$(ls -1 "${OUT_DIR}/gen-collateral"/*.sv 2>/dev/null | wc -l)

echo ""
echo "=========================================="
echo "  Build Complete: ${CONFIG_NAME}"
echo "=========================================="
echo ""
echo "  Output:  ${OUT_DIR}/ ($FILE_COUNT .sv files)"
echo "  Linked:  relelase/qsys/rv64/gen-collateral"
echo ""
echo "  Next: ./scripts/build_fpga.sh [config] compile"
echo ""
