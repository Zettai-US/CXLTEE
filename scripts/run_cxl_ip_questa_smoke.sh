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

# Keep simulator-specific elaboration workarounds out of the generated setup.
# Values are whitespace-separated Questa options, for example -novopt.
if {[info exists ::env(CXL_IP_ELAB_OPTIONS)]} {
  set USER_DEFINED_ELAB_OPTIONS [split $::env(CXL_IP_ELAB_OPTIONS)]
} else {
  # Questa reports this diagnostic while optimizing the opaque 25.1 HSSI
  # protected model; suppress it so the protected boundary remains intact.
  set USER_DEFINED_ELAB_OPTIONS {-suppress 7063}
}

# The protected CXL models mix ANSI and legacy port declarations. Without
# this compatibility mode, Questa reports suppressible vlog-2388 errors after
# decrypting the source.
set USER_DEFINED_VERILOG_COMPILE_OPTIONS "-mixedansiports"

# Quartus 25.1 emits protected sources with a final .iv suffix. qrun 2024.3
# does not recognize that suffix unless it is added explicitly.
set qrun_path [auto_execok qrun]
proc qrun args {
  global qrun_path
  set command [list \$qrun_path]
  lappend command {*}\$args
  lappend command {-vlog.ext=+.iv}
  puts [exec {*}\$command]
}

source "\$QSYS_SIMDIR/mentor/msim_setup.tcl"

file_copy
dev_com
com
elab
# This is an elaboration smoke test, not a functional testbench run. The IP
# has free-running clocks and no testbench termination condition.
run 0
quit -f
TCL

echo "running CXL IP compile/elab smoke in $workdir"
cd "$workdir"
vsim -c -do "$tcl_file"
