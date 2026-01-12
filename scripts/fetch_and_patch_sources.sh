#!/usr/bin/env bash
set -euo pipefail

# Clone Chipyard and OpenOCD, then apply repo patches
# Usage: scripts/fetch_and_patch_sources.sh [chipyard_ref]

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PATCH_DIR="${BASE_DIR}/relelase/patches"
EXT_DIR="${BASE_DIR}/external"
CHIPYARD_REF="${1:-}"

mkdir -p "${EXT_DIR}"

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

# Check if a patch marker exists in target file
patch_already_applied() {
  local target_dir="$1" marker="$2"
  if grep -rq "$marker" "$target_dir" 2>/dev/null; then
    return 0  # Already applied
  fi
  return 1  # Not applied
}

apply_patch_if_needed() {
  local target_dir="$1" patch_file="$2" marker="$3"

  # Check if patch content already exists
  if patch_already_applied "$target_dir" "$marker"; then
    echo "[patch] Already applied: $(basename $patch_file) (found: $marker)"
    return 0
  fi

  echo "[patch] Applying ${patch_file} in ${target_dir}"
  if git -C "${target_dir}" apply --index "${patch_file}" 2>/dev/null; then
    echo "[patch] Applied with index"
  elif git -C "${target_dir}" apply "${patch_file}" 2>/dev/null; then
    echo "[patch] Applied without index"
  elif git -C "${target_dir}" apply --3way "${patch_file}" 2>/dev/null; then
    echo "[patch] Applied with 3-way merge"
  else
    echo "[warn] Patch did not apply cleanly: $(basename $patch_file)"
    echo "[warn] This may be OK if the changes were already made manually"
    return 1
  fi
  return 0
}

echo "==== Chipyard ===="
clone_or_update https://github.com/ucb-bar/chipyard.git "${EXT_DIR}/chipyard" "${CHIPYARD_REF}"

# Initialize only what we need: rocket-chip
echo "[init] Initializing rocket-chip submodule..."
(cd "${EXT_DIR}/chipyard" && git submodule update --init --recursive generators/rocket-chip)

# Apply rocket-chip patch (adds WithAFUMemPort)
if [ -f "${PATCH_DIR}/rocket-chip.diff" ]; then
  apply_patch_if_needed \
    "${EXT_DIR}/chipyard/generators/rocket-chip" \
    "${PATCH_DIR}/rocket-chip.diff" \
    "WithAFUMemPort"
fi

# Apply chipyard patch (modifies GemminiRocketConfig - may not exist in newer versions)
if [ -f "${PATCH_DIR}/chipyard.patch" ]; then
  echo "[patch] Trying chipyard.patch (optional - depends on Chipyard version)"
  apply_patch_if_needed \
    "${EXT_DIR}/chipyard" \
    "${PATCH_DIR}/chipyard.patch" \
    "WithAFUMemPort.*16G" || true
fi

echo "==== OpenOCD ===="
clone_or_update https://github.com/openocd-org/openocd.git "${EXT_DIR}/openocd"

if [ -f "${PATCH_DIR}/xvc_jtag.patch" ]; then
  # Upstream OpenOCD does not ship xlnx-pcie-xvc.c; store patch for manual use
  mkdir -p "${EXT_DIR}/openocd/local_patches"
  cp -f "${PATCH_DIR}/xvc_jtag.patch" "${EXT_DIR}/openocd/local_patches/xvc_jtag.patch"
  echo "[note] Stored XVC PCIe patch at external/openocd/local_patches/xvc_jtag.patch"
fi

mkdir -p "${EXT_DIR}/openocd/board"
if [ -f "${PATCH_DIR}/xvc_rv.cfg" ]; then
  cp -f "${PATCH_DIR}/xvc_rv.cfg" "${EXT_DIR}/openocd/board/xvc_rv.cfg"
fi

echo ""
echo "==== Verification ===="

# Verify WithAFUMemPort exists
if grep -q "class WithAFUMemPort" "${EXT_DIR}/chipyard/generators/rocket-chip/src/main/scala/subsystem/Configs.scala" 2>/dev/null; then
  echo "[OK] WithAFUMemPort found in rocket-chip"
else
  echo "[WARN] WithAFUMemPort NOT found - may need manual addition"
fi

echo ""
echo "==== Done ===="
echo "Sources are under: ${EXT_DIR}"
echo "- Chipyard: ${EXT_DIR}/chipyard"
echo "- OpenOCD : ${EXT_DIR}/openocd"
echo ""
echo "Next steps:"
echo "  1. Enable TEE config: ./scripts/enable_tee_config.sh"
echo "  2. Build RTL:         ./scripts/build_chipyard_rtl.sh IA780iTEERocketConfig"
