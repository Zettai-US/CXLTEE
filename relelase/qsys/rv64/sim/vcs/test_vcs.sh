#!/bin/bash
# Quick VCS compilation test script
# Run this on the VM: autumn@192.168.190.128
#
# Usage: cd /mnt/firesim_qts_24_1_cxl_release/relelase/qsys/rv64/sim/vcs
#        ./test_vcs.sh

echo "============================================"
echo "VCS Compilation Test for Vortex + CXL"
echo "============================================"

# Find VCS
echo ""
echo "Searching for VCS..."

VCS_PATHS=(
    "/opt/synopsys/vcs/bin/vcs"
    "/opt/synopsys/vcs-mx/bin/vcs"
    "/tools/synopsys/vcs/bin/vcs"
    "/eda/synopsys/vcs/bin/vcs"
    "/usr/Synopsys/vcs/T-2022.06/bin/vcs"
)

VCS_BIN=""
for path in "${VCS_PATHS[@]}"; do
    if [ -x "$path" ]; then
        VCS_BIN="$path"
        break
    fi
done

if [ -z "$VCS_BIN" ]; then
    # Try to find it
    VCS_BIN=$(find /opt /tools /eda -name "vcs" -type f -executable 2>/dev/null | head -1)
fi

if [ -z "$VCS_BIN" ]; then
    echo "ERROR: VCS not found!"
    echo "Please set VCS_HOME or add VCS to PATH"
    exit 1
fi

echo "Found VCS: $VCS_BIN"
export VCS_HOME=$(dirname $(dirname $VCS_BIN))
export PATH="${VCS_HOME}/bin:$PATH"

# Show VCS version
echo ""
echo "VCS Version:"
vcs -ID 2>&1 | head -5

# Project paths
PROJECT_ROOT="/mnt/firesim_qts_24_1_cxl_release"
SIM_DIR="${PROJECT_ROOT}/relelase/qsys/rv64/sim/vcs"
RTL_DIR="${PROJECT_ROOT}/relelase/qsys/rv64"

# Create build directory
BUILD_DIR="${SIM_DIR}/build"
mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

echo ""
echo "============================================"
echo "Starting VCS Compilation..."
echo "============================================"

# Compile
# Note: -P enables C preprocessor for __LINE__ expansion
vcs -full64 -sverilog \
    -timescale=1ps/1ps \
    +libext+.v+.sv+.vh \
    -lca \
    +v2k \
    +define+SIMULATION \
    +define+NDEBUG \
    +incdir+${RTL_DIR}/vortex \
    +incdir+${RTL_DIR} \
    -f ${SIM_DIR}/vortex_cxl.f \
    -top tb_vortex_cxl \
    -o simv \
    2>&1 | tee compile.log

if [ $? -eq 0 ]; then
    echo ""
    echo "============================================"
    echo "COMPILATION SUCCESSFUL!"
    echo "============================================"
    echo "Executable: ${BUILD_DIR}/simv"
    echo ""
    echo "To run simulation:"
    echo "  cd ${BUILD_DIR}"
    echo "  ./simv +vcs+finish+100000"
else
    echo ""
    echo "============================================"
    echo "COMPILATION FAILED"
    echo "============================================"
    echo "Check: ${BUILD_DIR}/compile.log"
    exit 1
fi
