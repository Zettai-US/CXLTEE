#!/usr/bin/env bash
set -euo pipefail

# Build OpenOCD locally into external/openocd/build
# Note: xvc_jtag.patch in this repo targets a driver (xlnx-pcie-xvc.c)
# not present in upstream. Build proceeds without that patch.

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OCD_DIR="${BASE_DIR}/external/openocd"
BUILD_DIR="${OCD_DIR}/build"

if [ ! -d "${OCD_DIR}" ]; then
  echo "OpenOCD not found at ${OCD_DIR}. Run scripts/fetch_and_patch_sources.sh first." >&2
  exit 1
fi

mkdir -p "${BUILD_DIR}"
cd "${OCD_DIR}"

if [ ! -f configure ]; then
  echo "[bootstrap]"
  ./bootstrap
fi

echo "[configure] prefix=${BUILD_DIR}/install"
./configure --disable-werror --prefix="${BUILD_DIR}/install"

echo "[build]"
make -j"$(nproc)"

echo "[install]"
make install

echo "[done] OpenOCD at ${BUILD_DIR}/install/bin/openocd"
echo "Run: ${BUILD_DIR}/install/bin/openocd -f ${BASE_DIR}/external/openocd/board/xvc_rv.cfg"

