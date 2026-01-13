#!/bin/bash
# run_sim.sh - Run crypto testbench simulation
# Supports: Verilator, ModelSim/QuestaSim, or Icarus Verilog

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
RTL_DIR="$SCRIPT_DIR/../rv64"
TB_FILE="$SCRIPT_DIR/tb_crypto_tee.sv"

# RTL files to compile
RTL_FILES=(
    "$RTL_DIR/aes_gcm_256.sv"
    "$RTL_DIR/hkdf_sha256.sv"
)

echo "=========================================="
echo "  CXL TEE Crypto Simulation"
echo "=========================================="

# Detect available simulator
if command -v vlog &> /dev/null; then
    SIM="questasim"
elif command -v verilator &> /dev/null; then
    SIM="verilator"
elif command -v iverilog &> /dev/null; then
    SIM="icarus"
else
    echo "Error: No supported simulator found!"
    echo "Install one of: QuestaSim, Verilator, or Icarus Verilog"
    exit 1
fi

echo "Using simulator: $SIM"
echo ""

case $SIM in
    questasim)
        echo "Compiling with QuestaSim..."
        cd "$SCRIPT_DIR"
        rm -rf work
        vlib work
        vlog -sv "${RTL_FILES[@]}" "$TB_FILE"
        echo ""
        echo "Running simulation..."
        vsim -c -do "run -all; quit" tb_crypto_tee
        ;;

    verilator)
        echo "Compiling with Verilator..."
        cd "$SCRIPT_DIR"
        rm -rf obj_dir
        verilator --cc --exe --build --timing \
            -Wno-fatal \
            --top-module tb_crypto_tee \
            "${RTL_FILES[@]}" "$TB_FILE" \
            --main --timing
        echo ""
        echo "Running simulation..."
        ./obj_dir/Vtb_crypto_tee
        ;;

    icarus)
        echo "Compiling with Icarus Verilog..."
        cd "$SCRIPT_DIR"
        iverilog -g2012 -o tb_crypto_tee.vvp \
            "${RTL_FILES[@]}" "$TB_FILE"
        echo ""
        echo "Running simulation..."
        vvp tb_crypto_tee.vvp
        ;;
esac

echo ""
echo "Simulation complete!"
echo "Waveform saved to: $SCRIPT_DIR/tb_crypto_tee.vcd"
