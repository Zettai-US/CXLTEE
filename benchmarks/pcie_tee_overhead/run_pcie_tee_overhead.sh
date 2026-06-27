#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"
ENV_LABEL="unknown"
SIZES="4096,65536,1048576,16777216,268435456,1073741824"
ITERS="5"
WARMUP="3"
OUT_ROOT="${REPO_ROOT}/results/pcie_tee_overhead"

usage() {
  cat <<EOF
Usage: $(basename "$0") [options]

Options:
  --env LABEL       Environment label, e.g. baremetal or tdx_cc (default: ${ENV_LABEL})
  --sizes CSV       Comma-separated transfer sizes in bytes (default: ${SIZES})
  --iters N         Timed iterations per size (default: ${ITERS})
  --warmup N        Warmup iterations per size (default: ${WARMUP})
  --out-root DIR    Root directory for timestamped output (default: ${OUT_ROOT})
  -h, --help        Show this help message
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --env)
      if [[ $# -lt 2 ]]; then
        echo "Missing value for $1" >&2
        usage >&2
        exit 2
      fi
      ENV_LABEL="$2"
      shift 2
      ;;
    --sizes)
      if [[ $# -lt 2 ]]; then
        echo "Missing value for $1" >&2
        usage >&2
        exit 2
      fi
      SIZES="$2"
      shift 2
      ;;
    --iters)
      if [[ $# -lt 2 ]]; then
        echo "Missing value for $1" >&2
        usage >&2
        exit 2
      fi
      ITERS="$2"
      shift 2
      ;;
    --warmup)
      if [[ $# -lt 2 ]]; then
        echo "Missing value for $1" >&2
        usage >&2
        exit 2
      fi
      WARMUP="$2"
      shift 2
      ;;
    --out-root)
      if [[ $# -lt 2 ]]; then
        echo "Missing value for $1" >&2
        usage >&2
        exit 2
      fi
      OUT_ROOT="$2"
      shift 2
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      echo "Unknown argument: $1" >&2
      usage >&2
      exit 2
      ;;
  esac
done

STAMP="$(date -u +%Y%m%dT%H%M%SZ)"
OUT_DIR="${OUT_ROOT}/${STAMP}-${ENV_LABEL}"
mkdir -p "${OUT_DIR}"

nvcc -O3 -std=c++17 \
  "${SCRIPT_DIR}/measure_pcie_tee_overhead.cu" \
  -o "${SCRIPT_DIR}/measure_pcie_tee_overhead" \
  -lssl -lcrypto \
  >"${OUT_DIR}/build.log" 2>&1

{
  date -u
  uname -a
  echo "env=${ENV_LABEL}"
  echo "sizes=${SIZES}"
  echo "iters=${ITERS}"
  echo "warmup=${WARMUP}"
  test -d /sys/kernel/coco && echo "tdx_sysfs=present" || echo "tdx_sysfs=absent"
} >"${OUT_DIR}/environment.txt"

nvidia-smi --query-gpu=name,pci.bus_id,driver_version,pcie.link.gen.current,pcie.link.width.current,addressing_mode,dramEncryption.mode.current,protected_memory.total,protected_memory.used \
  --format=csv >"${OUT_DIR}/nvidia-smi-query.txt" 2>&1 || true
nvidia-smi conf-compute -q >"${OUT_DIR}/nvidia-smi-conf-compute.txt" 2>&1 || true

CC_STATE="$(awk -F: '/CC State/ {gsub(/^[ \t]+|[ \t]+$/, "", $2); print $2; exit}' "${OUT_DIR}/nvidia-smi-conf-compute.txt" || true)"
TDX_SYSFS="absent"
test -d /sys/kernel/coco && TDX_SYSFS="present"
if [[ "${ENV_LABEL}" == "tdx_cc" && ( "${TDX_SYSFS}" != "present" || "${CC_STATE}" != "ON" ) ]]; then
  echo "WARNING: env=tdx_cc but TDX sysfs=${TDX_SYSFS} and CC State=${CC_STATE:-unknown}" | tee -a "${OUT_DIR}/run.log"
fi
if [[ "${ENV_LABEL}" == "baremetal" && "${CC_STATE}" == "ON" ]]; then
  echo "WARNING: env=baremetal but CC State=ON" | tee -a "${OUT_DIR}/run.log"
fi

"${SCRIPT_DIR}/measure_pcie_tee_overhead" \
  --env "${ENV_LABEL}" \
  --sizes "${SIZES}" \
  --iters "${ITERS}" \
  --warmup "${WARMUP}" \
  --out "${OUT_DIR}/results.csv" \
  >>"${OUT_DIR}/run.log" 2>&1

echo "${OUT_DIR}"
