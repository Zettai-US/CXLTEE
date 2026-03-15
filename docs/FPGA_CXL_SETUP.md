# FPGA CXL Type-3 Setup Guide

This guide walks through setting up the Intel Agilex FPGA with CXL IP for testing before adding PMP security.

## Hardware Requirements

- **FPGA Board**: Intel Agilex 7 I-Series with R-Tile
  - Device: `AGIB027R29A1E2VR3`
- **Host System**: CXL 2.0+ capable server (Intel Sapphire Rapids, AMD Genoa, etc.)
- **DDR4**: On-board DDR4 DIMM slots (design supports 2 channels)
- **Quartus**: Version 24.1+ Pro Edition

## Project Structure

```
external/intel_rtile_cxl_top_0_ed/
├── hardware_test_design/
│   ├── cxltyp2_ed.sv          # Top-level design
│   ├── cxltyp2_ed.qpf         # Quartus project
│   ├── cxltyp2_ed.qsf         # Quartus settings
│   ├── constraints/           # Pin assignments, timing
│   └── common/
│       ├── mc_top/            # Memory controller
│       │   ├── mc_top.sv
│       │   ├── mc_emif.sv
│       │   └── emif_ip/       # DDR4 EMIF IP
│       └── cxl_pio/           # CXL PIO logic
└── intel_rtile_cxl_top_cxltyp2_ed.ip  # CXL IP core
```

## Step 1: Open the Project

```bash
# Set Quartus environment (adjust path as needed)
export QUARTUS_ROOTDIR=/opt/intelFPGA_pro/24.1/quartus

# Open project
$QUARTUS_ROOTDIR/bin/quartus external/intel_rtile_cxl_top_0_ed/hardware_test_design/cxltyp2_ed.qpf
```

## Step 2: Verify IP Configuration

1. Open **Platform Designer** (Tools → Platform Designer)
2. Load the CXL IP: `intel_rtile_cxl_top_cxltyp2_ed.ip`
3. Verify settings:
   - **Device Type**: Type-2 Accelerator (has HDM support)
   - **CXL Protocol**: CXL 2.0
   - **Link Width**: x16
   - **HDM Size**: Configure based on your DDR4 capacity

## Step 3: Configure DDR4/EMIF

The design uses Intel EMIF for DDR4. Check:

1. Open `common/mc_top/emif_ip/emif.ip` in Platform Designer
2. Verify DDR4 parameters match your board:
   - Speed: DDR4-3200 typical
   - Width: 72-bit with ECC
   - Channels: 2

## Step 4: Pin Assignments

Pin assignments are in `constraints/qsf_device_pinout.tcl`. These should match your board's:
- CXL R-Tile pins (PCIe x16)
- DDR4 interface pins
- Reference clocks

## Step 5: Compile the Design

```bash
cd external/intel_rtile_cxl_top_0_ed/hardware_test_design

# Full compilation
quartus_sh --flow compile cxltyp2_ed

# Or step-by-step:
quartus_syn --read_settings_files=on cxltyp2_ed
quartus_fit --read_settings_files=on cxltyp2_ed
quartus_asm cxltyp2_ed
quartus_sta cxltyp2_ed
```

**Expected time**: 2-4 hours depending on machine

## Step 6: Program the FPGA

```bash
# Generate programming file
quartus_cpf -c cxltyp2_ed.sof cxltyp2_ed.pof

# Program via JTAG
quartus_pgm -m jtag -o "p;cxltyp2_ed.sof"
```

## Step 7: Test on Host

### Verify CXL Device Detection

```bash
# Check PCIe enumeration
lspci -vvv | grep -i cxl

# Check CXL device
ls /sys/bus/cxl/devices/

# Check memory regions
cat /proc/iomem | grep -i cxl
```

### Test Memory Access

```bash
# If using cxl-cli (from ndctl)
cxl list -M

# Direct memory test (if HDM is mapped)
# Address depends on your system configuration
```

## Key Interfaces for PMP Integration

The PMP checker will be inserted at these interfaces in `cxltyp2_ed.sv`:

### HDM Read Path (Host → DDR)
```systemverilog
// CXL IP outputs (to be intercepted)
ip2hdm_avmm0_read          // Read request
ip2hdm_avmm0_address       // Target address  ← CHECK THIS
ip2hdm_avmm0_byteenable    // Byte enables

// Memory controller responses
hdm2ip_avmm0_readdata      // Read data
hdm2ip_avmm0_readdatavalid // Data valid
```

### HDM Write Path (Host → DDR)
```systemverilog
// CXL IP outputs (to be intercepted)
ip2hdm_avmm0_write         // Write request
ip2hdm_avmm0_address       // Target address  ← CHECK THIS
ip2hdm_avmm0_writedata     // Write data
ip2hdm_avmm0_byteenable    // Byte enables

// Memory controller responses
hdm2ip_avmm0_ready         // Ready for next request
```

### PMP Check Point
```
CXL IP → [PMP Checker] → mc_top → EMIF → DDR4
              │
              ▼
         RISC-V Core
         (PMP config)
```

## Next Steps

After basic CXL functionality is verified:

1. **Add PMP Checker Module**: Insert between CXL IP and mc_top
2. **Add Tiny RISC-V Core**: For PMP configuration
3. **Connect via AXI-Lite**: RISC-V ↔ PMP Checker CSRs
4. **Write Security Monitor**: Firmware for PMP management

## Troubleshooting

### CXL Link Not Training
- Check reference clocks (100MHz typical)
- Verify R-Tile pin assignments
- Check PCIe reset signal

### DDR4 Initialization Failed
- Verify EMIF calibration
- Check DDR4 timing parameters
- Verify power sequencing

### No CXL Device in Linux
- Ensure kernel has CXL support (`CONFIG_CXL_BUS=y`)
- Check BIOS settings for CXL enable
- Verify link training completed (check LEDs or SignalTap)

## Related Files

- `relelase/qsys/rv64_cxl_top.sv` - Our custom top with RISC-V
- `scripts/setup_cxl_tee.sh` - TEE configuration setup
- `scripts/build_chipyard_rtl.sh` - RISC-V RTL generation
