#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
qsys_simdir="${QSYS_SIMDIR:-$repo_root/intel_rtile_cxl_top_cxltyp2_ed/sim}"
quartus_install_dir="${QUARTUS_INSTALL_DIR:-/opt/altera_pro/25.1/quartus}"
workdir="${CXL_IP_SIM_WORKDIR:-$repo_root/sim_work/cxl_ip_questa_smoke}"

missing=0
for tool in vsim qrun vlib vmap; do
  if ! command -v "$tool" >/dev/null 2>&1; then
    echo "missing required simulator tool: $tool" >&2
    missing=1
  fi
done

if [[ "$missing" -ne 0 ]]; then
  echo "source the Questa/ModelSim environment, then rerun this script" >&2
  exit 2
fi

if [[ ! -f "$qsys_simdir/mentor/msim_setup.tcl" ]]; then
  echo "missing generated CXL IP simulation script: $qsys_simdir/mentor/msim_setup.tcl" >&2
  exit 2
fi

mkdir -p "$workdir"
tcl_file="$workdir/run_cxl_ip_smoke.tcl"

cat >"$tcl_file" <<TCL
set QSYS_SIMDIR "$qsys_simdir"
set QUARTUS_INSTALL_DIR "$quartus_install_dir"
source "\$QSYS_SIMDIR/mentor/msim_setup.tcl"

file_copy
dev_com
com
elab
run -all
quit -f
TCL

echo "running CXL IP compile/elab smoke in $workdir"
cd "$workdir"
vsim -c -do "$tcl_file"
