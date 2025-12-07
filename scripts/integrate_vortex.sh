#!/bin/bash
set -e

# Configuration
VORTEX_HOME=${VORTEX_HOME:-"/home/shu/src/vortex"}
FIRESIM_ROOT="/home/shu/src/firesim_qts_24_1_cxl_release"
VORTEX_RTL_DIR="$FIRESIM_ROOT/relelase/qsys/vortex_rtl"
CONFIG_DIR="$FIRESIM_ROOT/relelase/qsys/vortex_config"

echo "========================================="
echo "Vortex GPU Integration Script"
echo "========================================="
echo "Vortex Home: $VORTEX_HOME"
echo "FireSim Root: $FIRESIM_ROOT"
echo ""

# Check if Vortex repo exists
if [ ! -d "$VORTEX_HOME" ]; then
    echo "ERROR: Vortex repository not found at $VORTEX_HOME"
    echo "Cloning Vortex GPU repository..."
    cd /home/shu/src
    git clone https://github.com/vortexgpgpu/vortex.git
    cd vortex
    git checkout v4.0
    git submodule update --init --recursive
    export VORTEX_HOME=$(pwd)
    echo "Vortex cloned to: $VORTEX_HOME"
fi

# Create destination directories
echo "Creating destination directories..."
mkdir -p "$VORTEX_RTL_DIR"
mkdir -p "$CONFIG_DIR"

# Copy Vortex RTL files
echo "Copying Vortex RTL files..."
rsync -av --exclude='*.bak' --exclude='*.swp' --exclude='*.log' \
    "$VORTEX_HOME/hw/rtl/" "$VORTEX_RTL_DIR/"

echo "Vortex RTL files copied successfully."
echo "Total files: $(find $VORTEX_RTL_DIR -type f | wc -l)"

# Create FireSim-specific configuration
echo "Creating FireSim Vortex configuration..."
cat > "$CONFIG_DIR/VX_config_firesim.vh" << 'EOF'
// VX_config_firesim.vh
// Vortex GPU configuration for FireSim CXL Type-2

\`ifndef VX_CONFIG_FIRESIM_VH
\`define VX_CONFIG_FIRESIM_VH

// Synthesis mode
\`define SYNTHESIS
\`define VX_FPGA_TARGET
\`define INTEL_FPGA

// GPU Configuration (Small for initial bringup)
\`define NUM_CLUSTERS    1
\`define NUM_CORES       4
\`define NUM_WARPS       8
\`define NUM_THREADS     32

// Cache Configuration
\`define ICACHE_ENABLE
\`define DCACHE_ENABLE
\`define L2CACHE_ENABLE

\`define ICACHE_SIZE     16384
\`define DCACHE_SIZE     16384
\`define L2CACHE_SIZE    262144

// Memory Interface
\`define MEM_ADDR_WIDTH  64
\`define MEM_DATA_WIDTH  512
\`define AXI_ID_WIDTH    12

\`endif
EOF

echo "Configuration created: $CONFIG_DIR/VX_config_firesim.vh"

echo ""
echo "========================================="
echo "Integration Complete!"
echo "========================================="
echo ""
echo "Next steps:"
echo "  1. Run the Quartus compilation script"
echo "  2. cd $FIRESIM_ROOT/scripts"
echo "  3. ./compile_vortex_quartus.sh"
