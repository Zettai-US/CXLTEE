# RV64 CXL Type2 Device Simulation Guide

This directory contains simulation infrastructure for the RISC-V CXL Type2 device integration, including the TileLink-to-CXL bridge and full system wrapper.

## Quick Start

```bash
# Run bridge simulation with Verilator (recommended)
./run_sim.sh

# Run with Questa/ModelSim
SIM=questa ./run_sim.sh

# Run wrapper simulation
TEST=wrapper ./run_sim.sh

# View help
./run_sim.sh --help
```

## Files Overview

### Core Implementation Files

| File | Description | Lines | Status |
|------|-------------|-------|--------|
| `tilelink_cxl_pkg.sv` | Protocol definitions package | 270 | ✅ Complete |
| `tilelink_cxl_bridge.sv` | Main TileLink-CXL bridge | 5,308 | ✅ Complete |
| `rv64_cxl_wrapper.sv` | Qsys integration wrapper | 394 | ✅ Complete |

### Simulation Files

| File | Description | Lines | Status |
|------|-------------|-------|--------|
| `tilelink_bfm.sv` | TileLink Bus Functional Model | 351 | ✅ Complete |
| `tb_rv64_cxl_bridge_with_bfm.sv` | Comprehensive bridge testbench | 631 | ✅ Complete |
| `tb_rv64_cxl_wrapper.sv` | Full wrapper testbench | 683 | ✅ Complete |

### Build Infrastructure

| File | Description |
|------|-------------|
| `Makefile.sim` | Simulation build targets |
| `run_sim.sh` | Automated simulation runner |
| `SIM_README.md` | This file |

## Simulation Tests

### Test 1: Bridge Simulation (Recommended)

Tests the TileLink-CXL bridge in isolation with a Bus Functional Model.

**Features:**
- TileLink BFM generates realistic transaction patterns
- CXL host memory model
- Protocol conversion verification
- Address translation checks
- Multiple outstanding transaction testing

**Test Cases:**
1. **Acquire NtoB (Read Shared)**: Verifies `TL_GROW_N_TO_B` → `CXL_RD_SHARED`
2. **Acquire NtoT (Read for Ownership)**: Verifies `TL_GROW_N_TO_T` → `CXL_RD_OWN`
3. **Get (Uncached Read)**: Tests simple read operations
4. **Put (Uncached Write)**: Tests write operations with data verification
5. **Address Translation**: Verifies `base_start_address` offset is applied
6. **Multiple Outstanding**: Tests 8 concurrent transactions

**Run:**
```bash
./run_sim.sh
# or
SIM=verilator TEST=bridge ./run_sim.sh
```

### Test 2: Wrapper Simulation

Tests the complete system including CSR configuration interface.

**Features:**
- CSR register programming (base address, coherence enable)
- Full AXI4 protocol verification
- DDR4 memory model
- CXL interface model

**Run:**
```bash
TEST=wrapper ./run_sim.sh
```

## Build Systems

### Verilator (Open Source, Recommended)

**Pros:**
- Free and open source
- Very fast compilation and execution
- Good SystemVerilog support
- Excellent for regression testing

**Cons:**
- Limited GUI debugging
- No direct UVM support

**Install:**
```bash
# Ubuntu/Debian
sudo apt-get install verilator gtkwave

# macOS
brew install verilator gtkwave
```

**Run:**
```bash
make -f Makefile.sim verilator
# or
./run_sim.sh
```

**View Waveforms:**
```bash
gtkwave results/rv64_cxl_bridge.vcd
```

### Questa/ModelSim (Commercial)

**Pros:**
- Industry-standard simulator
- Full UVM support
- Advanced GUI debugging
- Code coverage analysis

**Cons:**
- Requires license
- Slower than Verilator

**Run:**
```bash
make -f Makefile.sim questa
# or
SIM=questa ./run_sim.sh
```

**View Waveforms:**
```bash
vsim -view results/tb_rv64_cxl_bridge_with_bfm.wlf
```

## Makefile Targets

```bash
# Run simulation (auto-selects based on SIM variable)
make -f Makefile.sim sim

# Run with Verilator
make -f Makefile.sim verilator

# Run with Questa
make -f Makefile.sim questa

# View waveforms
make -f Makefile.sim waves

# Run linting only
make -f Makefile.sim lint

# Generate code coverage (Verilator)
make -f Makefile.sim coverage

# Clean build artifacts
make -f Makefile.sim clean

# Show source file status
make -f Makefile.sim info

# Help
make -f Makefile.sim help
```

## TileLink BFM API

The `tilelink_bfm` module provides tasks for generating TileLink transactions:

### Send Acquire (Coherent Read)

```systemverilog
bfm.send_acquire(
    .address(52'h400010000),      // Target address
    .grow_param(TL_GROW_N_TO_B),  // N_TO_B, N_TO_T, B_TO_T
    .block_acquire(1'b1)          // True for ACQUIRE_BLOCK
);
```

### Send Get (Uncached Read)

```systemverilog
bfm.send_get(
    .address(52'h400020000),  // Target address
    .size(3'h3)               // 0=1B, 1=2B, 2=4B, 3=8B, 6=64B
);
```

### Send Put (Uncached Write)

```systemverilog
bfm.send_put(
    .address(52'h400030000),         // Target address
    .size(3'h6),                     // Transfer size
    .data(512'hDEADBEEF_CAFEBABE),   // Write data
    .partial(1'b0)                   // False = full, True = partial
);
```

### Check Statistics

```systemverilog
bfm.print_stats();  // Print transaction counts

if (bfm.is_idle()) begin
    $display("BFM is idle");
end
```

## Expected Output

### Successful Simulation

```
==========================================
TileLink-CXL Bridge Comprehensive Test
==========================================

--- Test 1: Acquire NtoB (Read Shared) ---
[250] BFM: Enqueued Acquire addr=0x400010000 param=N_TO_B source=0
[260] BFM: Sending A-channel opcode=ACQUIRE_BLOCK addr=0x400010000 source=0
[270] CXL Read: addr=0x2004010000 id=0 opcode=RD_SHARED
[290] BFM: Received D-channel opcode=GRANT_DATA source=0 sink=1 denied=0
✓ Test 1 PASSED: Correct CXL opcode (RD_SHARED)

--- Test 2: Acquire NtoT (Read for Ownership) ---
[300] BFM: Enqueued Acquire addr=0x400020000 param=N_TO_T source=1
[310] BFM: Sending A-channel opcode=ACQUIRE_BLOCK addr=0x400020000 source=1
[320] CXL Read: addr=0x2004020000 id=1 opcode=RD_OWN
[340] BFM: Received D-channel opcode=GRANT_DATA source=1 sink=2 denied=0
✓ Test 2 PASSED: Correct CXL opcode (RD_OWN)

...

==================================================
Test Summary
==================================================
Tests Passed: 6
Tests Failed: 0

✓✓✓ ALL TESTS PASSED ✓✓✓

=== TileLink BFM Statistics ===
  Acquires sent: 10
  Gets sent:     1
  Puts sent:     1
  Grants rcvd:   10
  Probes rcvd:   0
  Pending queue: 0
===============================
```

## Protocol Verification

The testbenches include SystemVerilog assertions to verify protocol compliance:

### AXI Protocol Checks

```systemverilog
// Read response must match request ID
assert property (@(posedge clk)
    axi_arvalid && axi_arready |-> ##[1:100] axi_rvalid && axi_rid == $past(axi_arid))
    else $error("Read response missing or ID mismatch");

// Write data must accompany write address
assert property (@(posedge clk)
    axi_awvalid && axi_awready |-> axi_wvalid)
    else $error("Write data must be valid with write address");
```

### Cache Line Alignment

```systemverilog
// CXL addresses must be 64-byte aligned
assert property (@(posedge clk)
    axi_arvalid |-> axi_araddr[5:0] == 6'h0)
    else $warning("CXL address not cache-line aligned");
```

## Debugging Tips

### Verilator

1. **Enable Trace**: Already enabled in `Makefile.sim` with `--trace`
2. **View Signals**: Open VCD in GTKWave and add signals of interest
3. **Check Logs**: Look for `$display` output in terminal
4. **Add Assertions**: SystemVerilog assertions compile to runtime checks

### Questa/ModelSim

1. **GUI Mode**: Run `vsim -gui` instead of `-c` for interactive debugging
2. **Breakpoints**: Set breakpoints on specific signal changes
3. **Data Flow**: Use "Wave - Dataflow" window to trace signal paths
4. **Coverage**: Add `-coverage` to `VLOG_FLAGS` for code coverage

### Common Issues

**Issue**: TileLink transactions don't appear
- **Fix**: Check that BFM tasks are actually called in testbench
- **Debug**: Add `$display` in BFM `send_*` tasks

**Issue**: AXI transactions timeout
- **Fix**: Verify CXL memory model is responding (check `axi_arready`, `axi_rvalid`)
- **Debug**: Increase timeout or add more debug output

**Issue**: Address mismatch
- **Fix**: Verify `base_start_address` is configured correctly
- **Debug**: Print both TileLink and AXI addresses to compare

**Issue**: Compilation errors
- **Fix**: Ensure all source files are present (run `make info`)
- **Debug**: Check SystemVerilog version compatibility

## Performance Metrics

Expected simulation performance (approximate):

| Simulator | Compile Time | Run Time (1000 cycles) | Memory Usage |
|-----------|--------------|------------------------|--------------|
| Verilator | ~30s | ~1s | ~200 MB |
| Questa    | ~15s | ~10s | ~500 MB |

## Next Steps

After simulation passes:

1. **Integrate with RocketChip**: Replace BFM with actual Chipyard-generated Verilog
   - Wait for `chipyard_build.log` to complete
   - Run `scripts/link_rtl.sh` to symlink generated RTL
   - Update `rv64_cxl_wrapper.sv` to instantiate real RocketChip module

2. **Implement Full Coherence**: Add Channel B/C probe handling
   - Implement CXL snoop → TileLink probe conversion
   - Add cache model to BFM for ProbeAck generation
   - Test bidirectional coherence operations

3. **Add DDR4 Routing**: Connect local device memory path
   - Implement address decode (local DDR4 vs host CXL)
   - Add DDR4 controller interface
   - Test non-coherent memory access

4. **Synthesize for FPGA**: Generate Quartus project
   - Import into Qsys system
   - Run synthesis and place-and-route
   - Program Agilex FPGA

5. **Hardware Testing**: Run on actual CXL host
   - Load FPGA bitstream
   - Configure CSRs via CXL.io
   - Test coherent memory operations with host software
   - Measure latency and bandwidth

## References

- **TileLink Specification**: https://static.dev.sifive.com/docs/tilelink/tilelink-spec-1.8.1.pdf
- **CXL Specification**: https://www.computeexpresslink.org/specifications
- **Verilator Manual**: https://verilator.org/guide/latest/
- **Questa User Guide**: Included with Mentor Graphics installation

## Support

For issues or questions:
1. Check `IMPLEMENTATION_GUIDE.md` in project root
2. Review waveforms for protocol violations
3. Enable verbose logging with `+define+DEBUG` in Makefile

---

**Status**: Simulation infrastructure complete ✅
**Next Milestone**: Integration with RocketChip Verilog
**Target Platform**: Intel Agilex AG027 with R-Tile CXL
