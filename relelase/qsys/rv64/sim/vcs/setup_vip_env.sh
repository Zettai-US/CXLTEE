#!/bin/bash
# setup_vip_env.sh
# Setup environment for Synopsys CXL VIP

# VIP installation path
export DESIGNWARE_HOME="/home/edatools/VIP/vip_cxl_subsystem_svt_W-2024.09/"

# VIP version
export SVT_VERSION="W-2024.09"

# CXL Subsystem VIP paths
export CXL_SUBSYSTEM_VIP="${DESIGNWARE_HOME}/vip/svt/cxl_subsystem_svt/${SVT_VERSION}"
export PCIE_SVT_VIP="${DESIGNWARE_HOME}/vip/svt/pcie_svt/${SVT_VERSION}"
export CXS_SVT_VIP="${DESIGNWARE_HOME}/vip/svt/cxs_svt/${SVT_VERSION}"

# UVM settings - use VCS native UVM
export UVM_HOME="${VCS_HOME}/etc/uvm"

# VCS settings (should already be set on the VM)
if [ -z "$VCS_HOME" ]; then
    export VCS_HOME="/usr/Synopsys/vcs/T-2022.06"
fi
export PATH="${VCS_HOME}/bin:$PATH"

# License settings - use correct license file
export SNPSLMD_LICENSE_FILE="/home/edatools/setups/license/Synopsys.dat"
export LM_LICENSE_FILE="27000@eda"

# Project paths
export PROJECT_ROOT="/mnt/firesim_qts_24_1_cxl_release"
export RTL_DIR="${PROJECT_ROOT}/relelase/qsys/rv64"
export SIM_DIR="${PROJECT_ROOT}/relelase/qsys/rv64/sim/vcs"

echo "============================================"
echo "CXL VIP Environment Setup"
echo "============================================"
echo "DESIGNWARE_HOME = ${DESIGNWARE_HOME}"
echo "CXL_SUBSYSTEM_VIP = ${CXL_SUBSYSTEM_VIP}"
echo "VCS_HOME = ${VCS_HOME}"
echo "UVM_HOME = ${UVM_HOME}"
echo "PROJECT_ROOT = ${PROJECT_ROOT}"
echo "============================================"
