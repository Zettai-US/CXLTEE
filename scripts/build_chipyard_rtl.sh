#!/usr/bin/env bash
set -euo pipefail

# Build Chipyard RTL for CXL TEE configurations
# Usage: ./scripts/build_chipyard_rtl.sh [CONFIG_NAME]
# Default: IA780iRocketConfig

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CY_DIR="${BASE_DIR}/external/chipyard"
OUT_DIR="${BASE_DIR}/output/rtl"
CONFIG_NAME="${1:-IA780iRocketConfig}"

# =============================================================================
# Helper Functions
# =============================================================================

log() { echo "[chipyard] $*"; }
err() { echo "[ERROR] $*" >&2; }
warn() { echo "[WARN] $*"; }

# =============================================================================
# Check Prerequisites
# =============================================================================

if [ ! -d "${CY_DIR}" ]; then
  err "Chipyard not found at ${CY_DIR}. Run scripts/fetch_and_patch_sources.sh first."
  exit 1
fi

# =============================================================================
# Fix Java Version (Chipyard requires Java 8 or 11, not 21+)
# =============================================================================

fix_java_version() {
  local java_ver
  java_ver=$(java -version 2>&1 | head -1 | grep -oP '"\K[0-9]+' || echo "0")

  if [ "$java_ver" -ge 17 ]; then
    warn "Java $java_ver detected. Chipyard requires Java 8 or 11."

    # Try to find Java 8
    if [ -d "/usr/lib/jvm/java-8-openjdk-amd64" ]; then
      log "Switching to Java 8..."
      export JAVA_HOME=/usr/lib/jvm/java-8-openjdk-amd64
      export PATH=$JAVA_HOME/bin:$PATH
    elif [ -d "/usr/lib/jvm/java-11-openjdk-amd64" ]; then
      log "Switching to Java 11..."
      export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
      export PATH=$JAVA_HOME/bin:$PATH
    else
      err "No compatible Java found. Install openjdk-8-jdk or openjdk-11-jdk"
      exit 1
    fi

    log "Now using: $(java -version 2>&1 | head -1)"
  else
    log "Java version OK: $(java -version 2>&1 | head -1)"
  fi
}

# =============================================================================
# Fix Merge Conflicts in Scala Files
# =============================================================================

fix_merge_conflicts() {
  local file="$1"

  if [ ! -f "$file" ]; then
    return 0
  fi

  # Check for merge conflict markers
  if grep -q "<<<<<<< " "$file" 2>/dev/null; then
    warn "Fixing merge conflict in $(basename "$file")"

    # For RoCCAcceleratorConfigs.scala, keep only the clean version
    if [[ "$file" == *"RoCCAcceleratorConfigs.scala" ]]; then
      cat > "$file" << 'SCALA_EOF'
package chipyard

import org.chipsalliance.cde.config.{Config}

// ------------------------------
// Configs with RoCC Accelerators
// ------------------------------

class ReRoCCTestConfig extends Config(
  new rerocc.WithReRoCC ++
  new chipyard.config.WithCharacterCountRoCC ++                // rerocc tile4 is charcnt
  new chipyard.config.WithAccumulatorRoCC ++                   // rerocc tile3 is accum
  new chipyard.config.WithAccumulatorRoCC ++                   // rerocc tile2 is accum
  new chipyard.config.WithAccumulatorRoCC ++                   // rerocc tile1 is accum
  new chipyard.config.WithAccumulatorRoCC ++                   // rerocc tile0 is accum
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new chipyard.config.AbstractConfig)
SCALA_EOF
      log "Fixed RoCCAcceleratorConfigs.scala"
    else
      # Generic conflict resolution: keep "theirs" (after =======)
      sed -i '/^<<<<<<< /,/^=======/d; /^>>>>>>> /d' "$file"
      log "Fixed conflicts in $(basename "$file")"
    fi
  fi
}

# =============================================================================
# Setup Chipyard Environment (firtool, etc.)
# =============================================================================

setup_chipyard_env() {
  local conda_env="${CY_DIR}/.conda-env"

  # Add conda env bin to PATH for firtool and other tools
  if [ -d "${conda_env}/bin" ]; then
    export PATH="${conda_env}/bin:$PATH"
    log "Added Chipyard conda env to PATH"
  fi

  # Verify firtool is available
  if ! command -v firtool &> /dev/null; then
    err "firtool not found in PATH"
    err "Install it with: cd ${CY_DIR} && ./build-setup.sh"
    err "Or download manually from https://github.com/llvm/circt/releases"
    exit 1
  fi

  log "firtool: $(firtool --version 2>&1 | grep CIRCT || echo 'available')"
}

# =============================================================================
# Main Script
# =============================================================================

log "Building Chipyard RTL for config: $CONFIG_NAME"

# Fix Java version
fix_java_version

# Setup Chipyard environment (firtool, etc.)
setup_chipyard_env

# Fix any merge conflicts
fix_merge_conflicts "${CY_DIR}/generators/chipyard/src/main/scala/config/RoCCAcceleratorConfigs.scala"

cd "${CY_DIR}"

# =============================================================================
# Initialize Chipyard (if needed)
# =============================================================================

log "Checking build setup..."
if [ ! -f ".chipyard-setup-complete" ]; then
  if [ -d ".conda-env" ] || [ -d ".conda-lock-env" ]; then
    log "Conda environments exist, creating marker file"
    touch .chipyard-setup-complete
  else
    log "Running build-setup.sh (this may take a while)..."
    ./build-setup.sh riscv-tools -s 6 -s 7 -s 8 -s 9 -s 10 || {
      warn "build-setup.sh had issues, continuing anyway..."
    }
    touch .chipyard-setup-complete
  fi
else
  log "Build setup already completed"
fi

# =============================================================================
# Add Custom Configuration
# =============================================================================

ROCKET_CONFIGS="${CY_DIR}/generators/chipyard/src/main/scala/config/RocketConfigs.scala"

# Add IA780iRocketConfig if not present
if ! grep -q "class IA780iRocketConfig" "${ROCKET_CONFIGS}" 2>/dev/null; then
  log "Adding IA780iRocketConfig to RocketConfigs.scala"
  cat >> "${ROCKET_CONFIGS}" << 'EOF'

// Custom IA780i configuration for CXL integration
class IA780iRocketConfig extends Config(
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new chipyard.config.WithSystemBusWidth(128) ++
  new freechips.rocketchip.subsystem.WithAFUMemPort((1L << 30) * 16L) ++
  new chipyard.config.AbstractConfig)
EOF
fi

# Add IA780iTEERocketConfig if not present
if ! grep -q "class IA780iTEERocketConfig" "${ROCKET_CONFIGS}" 2>/dev/null; then
  log "Adding IA780iTEERocketConfig to RocketConfigs.scala"
  cat >> "${ROCKET_CONFIGS}" << 'EOF'

// TEE-enabled IA780i configuration with PMP support
class IA780iTEERocketConfig extends Config(
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new freechips.rocketchip.rocket.WithNBreakpoints(4) ++
  new chipyard.config.WithSystemBusWidth(128) ++
  new freechips.rocketchip.subsystem.WithAFUMemPort((1L << 30) * 16L) ++
  new chipyard.config.AbstractConfig)
EOF
fi

log "Configuration $CONFIG_NAME ready"

# =============================================================================
# Generate Verilog
# =============================================================================

log "Emitting Verilog for $CONFIG_NAME (this may take 30+ minutes)..."
cd "${CY_DIR}/sims/verilator"

# Clean any stale state
make clean CONFIG="$CONFIG_NAME" 2>/dev/null || true

# Generate Verilog
if ! make CONFIG="$CONFIG_NAME" verilog; then
  err "Verilog generation failed"
  err "Check logs above for Scala compilation errors"
  exit 1
fi

# =============================================================================
# Collect Output
# =============================================================================

log "Searching for generated Verilog..."
mkdir -p "${OUT_DIR}"

# Find the generated source directory (Chipyard places RTL in gen-collateral/)
GEN_SRC_DIR=""
for pattern in \
  "${CY_DIR}/sims/verilator/generated-src/chipyard.harness.TestHarness.${CONFIG_NAME}" \
  "${CY_DIR}/sims/verilator/generated-src/chipyard.TestHarness.${CONFIG_NAME}" \
  "${CY_DIR}/sims/verilator/generated-src/*${CONFIG_NAME}*"
do
  for d in $pattern; do
    if [ -d "$d/gen-collateral" ]; then
      GEN_SRC_DIR="$d"
      break 2
    fi
  done
done

if [ -z "$GEN_SRC_DIR" ]; then
  err "No generated source directory found. Build may have failed."
  exit 2
fi

log "Found generated sources: $GEN_SRC_DIR"

# Copy gen-collateral (all RTL files)
if [ -d "$GEN_SRC_DIR/gen-collateral" ]; then
  log "Copying RTL files (gen-collateral/)..."
  cp -r "$GEN_SRC_DIR/gen-collateral" "${OUT_DIR}/"
fi

# Copy filelists
log "Copying filelists..."
cp -f "$GEN_SRC_DIR"/*.f "${OUT_DIR}/" 2>/dev/null || true

# Create symlink to main design file
if [ -f "${OUT_DIR}/gen-collateral/DigitalTop.sv" ]; then
  ln -sf gen-collateral/DigitalTop.sv "${OUT_DIR}/top.sv"
  log "Main design: ${OUT_DIR}/top.sv -> DigitalTop.sv"
fi

# Count files
FILE_COUNT=$(ls -1 "${OUT_DIR}/gen-collateral"/*.sv 2>/dev/null | wc -l)
log "Copied $FILE_COUNT SystemVerilog files"

echo ""
echo "=========================================="
echo "  Chipyard RTL Build Complete"
echo "=========================================="
echo ""
echo "  Config:  $CONFIG_NAME"
echo "  Output:  ${OUT_DIR}/"
echo "           ├── top.sv -> DigitalTop.sv (main design)"
echo "           ├── gen-collateral/ ($FILE_COUNT .sv files)"
echo "           └── *.f (synthesis filelists)"
echo ""
echo "  Key RTL files:"
echo "    - DigitalTop.sv    SoC top-level"
echo "    - RocketTile.sv    RISC-V tile with PMP"
echo "    - Rocket.sv        Rocket core"
echo ""
echo "  Next steps:"
echo "    1. Link RTL:  ./scripts/link_rtl.sh"
echo "    2. Build FPGA: ./scripts/build_fpga.sh intel-ed compile"
echo ""
