#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
qsys_simdir="${QSYS_SIMDIR:-$repo_root/intel_rtile_cxl_top_cxltyp2_ed/sim}"
quartus_install_dir="${QUARTUS_INSTALL_DIR:-/opt/altera_pro/25.1/quartus}"
flow="${CXL_IP_SYNOPSYS_FLOW:-vcs}"
sim_options="${CXL_IP_SYNOPSYS_SIM_OPTIONS:-+vcs+finish+100}"
workdir="${CXL_IP_SIM_WORKDIR:-$repo_root/sim_work/cxl_ip_synopsys_${flow}_smoke}"

missing=0
for tool in tclsh vcs; do
  if ! command -v "$tool" >/dev/null 2>&1; then
    echo "missing required Synopsys tool: $tool" >&2
    missing=1
  fi
done

if [[ "$flow" == "vcsmx" ]]; then
  for tool in vlogan; do
    if ! command -v "$tool" >/dev/null 2>&1; then
      echo "missing required Synopsys VCS-MX tool: $tool" >&2
      missing=1
    fi
  done
fi

if [[ "$missing" -ne 0 ]]; then
  echo "source the Synopsys VCS/VCS-MX environment, then rerun this script" >&2
  exit 2
fi

case "$flow" in
  vcs)
    setup_script="$qsys_simdir/synopsys/vcs/vcs_setup.sh"
    ;;
  vcsmx)
    setup_script="$qsys_simdir/synopsys/vcsmx/vcsmx_setup.sh"
    ;;
  *)
    echo "unsupported CXL_IP_SYNOPSYS_FLOW=$flow; expected vcs or vcsmx" >&2
    exit 2
    ;;
esac

if [[ ! -f "$setup_script" ]]; then
  echo "missing generated CXL IP Synopsys setup script: $setup_script" >&2
  exit 2
fi

mkdir -p "$workdir"
cd "$workdir"

if [[ "$flow" == "vcsmx" ]]; then
  cp -f "$qsys_simdir/synopsys/vcsmx/synopsys_sim.setup" ./synopsys_sim.setup
fi

echo "running CXL IP Synopsys $flow compile/elab smoke in $workdir"
bash "$setup_script" \
  TOP_LEVEL_NAME=intel_rtile_cxl_top_cxltyp2_ed \
  QSYS_SIMDIR="$qsys_simdir" \
  QUARTUS_INSTALL_DIR="$quartus_install_dir" \
  USER_DEFINED_SIM_OPTIONS="$sim_options"
