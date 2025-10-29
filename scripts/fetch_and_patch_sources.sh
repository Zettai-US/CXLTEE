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

apply_patch_or_die() {
  local target_dir="$1" patch_file="$2"
  echo "[patch] Applying ${patch_file} in ${target_dir}"
  if git -C "${target_dir}" apply --index "${patch_file}"; then
    echo "[patch] Applied with index"
  elif git -C "${target_dir}" apply "${patch_file}"; then
    echo "[patch] Applied without index"
  else
    echo "[ERROR] Failed to apply ${patch_file} to ${target_dir}" >&2
    exit 1
  fi
}

echo "==== Chipyard ===="
clone_or_update https://github.com/ucb-bar/chipyard.git "${EXT_DIR}/chipyard" "${CHIPYARD_REF}"
# Initialize only what we need for patching: rocket-chip
(cd "${EXT_DIR}/chipyard" && git submodule update --init --recursive generators/rocket-chip)

if [ -f "${PATCH_DIR}/chipyard.patch" ]; then
  echo "[patch] Trying chipyard.patch (may not match current tree)"
  if ! git -C "${EXT_DIR}/chipyard" apply --index "${PATCH_DIR}/chipyard.patch"; then
    echo "[warn] chipyard.patch did not apply cleanly; proceeding. (IA780i config has been added separately)"
  fi
fi

if [ -f "${PATCH_DIR}/rocket-chip.diff" ]; then
  apply_patch_or_die "${EXT_DIR}/chipyard/generators/rocket-chip" "${PATCH_DIR}/rocket-chip.diff"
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

echo "==== Done ===="
echo "Sources are under: ${EXT_DIR}"
echo "- Chipyard: ${EXT_DIR}/chipyard"
echo "- OpenOCD : ${EXT_DIR}/openocd"
