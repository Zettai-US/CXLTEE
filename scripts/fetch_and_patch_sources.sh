#!/usr/bin/env bash
set -euo pipefail

# Fetch Chipyard, init submodules, apply patches, and ensure TEE config exists
# Usage: scripts/fetch_and_patch_sources.sh [chipyard_ref]

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PATCH_DIR="${BASE_DIR}/relelase/patches"
EXT_DIR="${BASE_DIR}/external"
CHIPYARD_REF="${1:-}"

mkdir -p "${EXT_DIR}"

# =============================================================================
# Helpers
# =============================================================================

clone_or_update() {
  local repo_url="$1" dest_dir="$2" ref="${3:-}"
  if [ -d "${dest_dir}/.git" ]; then
    echo "[update] ${dest_dir}"
    git -C "${dest_dir}" fetch --all --tags --prune
    if [ -n "${ref}" ]; then
      git -C "${dest_dir}" checkout "${ref}"
    fi
    git -C "${dest_dir}" pull --ff-only || true
  else
    echo "[clone] ${repo_url} -> ${dest_dir}"
    git clone "${repo_url}" "${dest_dir}"
    if [ -n "${ref}" ]; then
      git -C "${dest_dir}" checkout "${ref}"
    fi
  fi
}

patch_already_applied() {
  grep -rq "$2" "$1" 2>/dev/null
}

apply_patch_if_needed() {
  local target_dir="$1" patch_file="$2" marker="$3"
  if patch_already_applied "$target_dir" "$marker"; then
    echo "[patch] Already applied: $(basename "$patch_file")"
    return 0
  fi
  echo "[patch] Applying $(basename "$patch_file") in ${target_dir}"
  git -C "${target_dir}" apply --index "${patch_file}" 2>/dev/null \
    || git -C "${target_dir}" apply "${patch_file}" 2>/dev/null \
    || git -C "${target_dir}" apply --3way "${patch_file}" 2>/dev/null \
    || { echo "[warn] Patch did not apply cleanly: $(basename "$patch_file")"; return 1; }
}

# =============================================================================
# Clone Chipyard
# =============================================================================

echo "==== Chipyard ===="
clone_or_update https://github.com/ucb-bar/chipyard.git "${EXT_DIR}/chipyard" "${CHIPYARD_REF}"

CHIPYARD_DIR="${EXT_DIR}/chipyard"
cd "${CHIPYARD_DIR}"

# =============================================================================
# Initialize Submodules
# =============================================================================

echo ""
echo "==== Submodules ===="

needs_init=0
for check_path in \
  "tools/cde/cde/src/chipsalliance/rocketchip/config.scala" \
  "generators/rocket-chip/src/main/scala/rocket/Rocket.scala" \
  "generators/diplomacy/diplomacy/src/diplomacy/package.scala" \
  "tools/firrtl2/src/main/scala/firrtl2/package.scala" \
  "tools/firrtl2/bridge/src/main/scala/Bridge.scala"
do
  [ ! -e "$check_path" ] && needs_init=1
done

if [ "$needs_init" -eq 1 ]; then
  echo "[init] Initializing submodules (this may take a while on first run)..."

  # Init only what's needed for IA780iTEERocketConfig
  git submodule update --init --recursive \
    generators/rocket-chip \
    generators/diplomacy \
    generators/hardfloat \
    generators/testchipip \
    tools/cde \
    tools/firrtl2
else
  echo "[init] Submodules already initialized"
fi

# =============================================================================
# Apply Patches
# =============================================================================

echo ""
echo "==== Patches ===="

if [ -f "${PATCH_DIR}/rocket-chip.diff" ]; then
  apply_patch_if_needed \
    "${CHIPYARD_DIR}/generators/rocket-chip" \
    "${PATCH_DIR}/rocket-chip.diff" \
    "WithAFUMemPort"
fi

if [ -f "${PATCH_DIR}/chipyard.patch" ]; then
  apply_patch_if_needed \
    "${CHIPYARD_DIR}" \
    "${PATCH_DIR}/chipyard.patch" \
    "WithAFUMemPort.*16G" || true
fi

# =============================================================================
# Fix Merge Conflicts
# =============================================================================

ROCC_FILE="${CHIPYARD_DIR}/generators/chipyard/src/main/scala/config/RoCCAcceleratorConfigs.scala"
if [ -f "$ROCC_FILE" ] && grep -q "<<<<<<< " "$ROCC_FILE" 2>/dev/null; then
  echo "[fix] Resolving merge conflict in RoCCAcceleratorConfigs.scala"
  cat > "$ROCC_FILE" << 'SCALA_EOF'
package chipyard

import org.chipsalliance.cde.config.{Config}

class ReRoCCTestConfig extends Config(
  new rerocc.WithReRoCC ++
  new chipyard.config.WithCharacterCountRoCC ++
  new chipyard.config.WithAccumulatorRoCC ++
  new chipyard.config.WithAccumulatorRoCC ++
  new chipyard.config.WithAccumulatorRoCC ++
  new chipyard.config.WithAccumulatorRoCC ++
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new chipyard.config.AbstractConfig)
SCALA_EOF
fi

# =============================================================================
# TEE Configuration Fragments
# =============================================================================

echo ""
echo "==== TEE Configuration ===="

TILE_FRAGMENTS="${CHIPYARD_DIR}/generators/chipyard/src/main/scala/config/fragments/TileFragments.scala"
ROCKET_CONFIGS="${CHIPYARD_DIR}/generators/chipyard/src/main/scala/config/RocketConfigs.scala"

# Add WithTEECore fragment (U-mode, S-mode, 16 PMPs)
if [ -f "$TILE_FRAGMENTS" ] && ! grep -q "WithTEECore" "$TILE_FRAGMENTS" 2>/dev/null; then
  echo "[config] Adding WithTEECore to TileFragments.scala"
  cat >> "$TILE_FRAGMENTS" << 'EOF'

// TEE config fragment: enables U-mode, S-mode, 16 PMP entries
class WithTEECore extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => up(TilesLocated(InSubsystem), site) map {
    case tp: RocketTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(
        useUser = true,
        useSupervisor = true,
        nPMPs = 16
      )))
    case other => other
  }
})
EOF
else
  echo "[config] WithTEECore already present"
fi

# Add IA780iTEERocketConfig (single core, TEE-enabled)
if [ -f "$ROCKET_CONFIGS" ] && ! grep -q "class IA780iTEERocketConfig" "$ROCKET_CONFIGS" 2>/dev/null; then
  echo "[config] Adding IA780iTEERocketConfig to RocketConfigs.scala"
  cat >> "$ROCKET_CONFIGS" << 'EOF'

// TEE-enabled single-core Rocket for CXL (IA-780i)
class IA780iTEERocketConfig extends Config(
  new chipyard.config.WithTEECore ++
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new freechips.rocketchip.rocket.WithNBreakpoints(4) ++
  new freechips.rocketchip.rocket.WithNoFPU ++
  new chipyard.config.WithSystemBusWidth(128) ++
  new freechips.rocketchip.subsystem.WithAFUMemPort((1L << 30) * 16L) ++
  new chipyard.config.AbstractConfig)
EOF
else
  echo "[config] IA780iTEERocketConfig already present"
fi

# =============================================================================
# Verification
# =============================================================================

echo ""
echo "==== Verification ===="

ok=0 warn=0
for marker in WithAFUMemPort WithTEECore IA780iTEERocketConfig; do
  if grep -rq "class ${marker}" "${CHIPYARD_DIR}/generators" 2>/dev/null; then
    echo "[OK] ${marker}"
    ((ok++)) || true
  else
    echo "[WARN] ${marker} not found"
    ((warn++)) || true
  fi
done

echo ""
echo "==== Done ($ok OK, $warn warnings) ===="
echo "Next: ./scripts/build_chipyard_rtl.sh"
