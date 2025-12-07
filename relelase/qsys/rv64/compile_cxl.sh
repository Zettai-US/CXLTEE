#!/bin/bash

# CXL RocketChip Compilation Script
# This script compiles the RISC-V CXL Type2 device with TileLink interface

echo "===================================================="
echo "CXL RocketChip FPGA Compilation"
echo "===================================================="

# Set environment for Java 11 (required for Chipyard)
export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
export PATH=$JAVA_HOME/bin:$PATH
export JAVA_TOOL_OPTIONS="-Xmx16G -Xss8M"

# Set Quartus environment
export QUARTUS_ROOTDIR=/opt/intelFPGA_pro/24.2/quartus
export PATH=$QUARTUS_ROOTDIR/bin:$PATH

# Change to project directory
cd /home/shu/src/firesim_qts_24_1_cxl_release/relelase/qsys

echo ""
echo "1. Checking environment..."
echo "   Java version: $(java -version 2>&1 | head -1)"
echo "   Quartus version: $(quartus_sh --version | head -1)"

echo ""
echo "2. TileLink-CXL modules:"
ls -la rv64/*.sv | grep -E "(tilelink|Rocket|cxl)" | awk '{print "   - " $9}'

echo ""
echo "3. Starting Quartus compilation..."
echo "   Target: rv64_qsys with CXL Type2 device"
echo ""

# Run Quartus compilation
quartus_sh --flow compile rv64_qsys.qsf 2>&1 | tee rv64_compile.log | grep -E "Info:|Warning:|Error:|Critical"

# Check compilation result
if [ $? -eq 0 ]; then
    echo ""
    echo "✓ Compilation successful!"
    echo ""
    echo "4. Generated files:"
    ls -la output_files/*.sof 2>/dev/null | awk '{print "   - " $9 " (" $5 " bytes)"}'
else
    echo ""
    echo "✗ Compilation failed. Check rv64_compile.log for details."
    exit 1
fi

echo ""
echo "===================================================="
echo "CXL RocketChip FPGA build complete!"
echo "===================================================="