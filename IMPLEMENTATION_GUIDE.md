# RISC-V as CXL Type2 Device with Cache Coherence - Implementation Guide

## Executive Summary

This document describes the integration architecture for using a RISC-V SoC (generated from Chipyard/RocketChip) as a **CXL Type2 accelerator device** with full cache coherence capabilities, allowing the RISC-V cores to participate in host cache coherency protocols and manipulate host cachelines.

---

## Architecture Overview

```
┌─────────────────────────────────────────────────────────────┐
│                    Host CPU (x86/ARM)                        │
│              ┌──────────────────────────────┐                │
│              │    CPU Caches (L1/L2/L3)    │                │
│              └──────────────┬───────────────┘                │
│                             │                                 │
│                   ┌─────────▼────────────┐                   │
│                   │   Memory Controller   │                   │
│                   │   (Host-side CXL.cache)│                  │
│                   └─────────┬─────────────┘                  │
└──────────────────────────────┼────────────────────────────────┘
                               │ CXL 2.0/3.0 Link
                               │ (68B Flit, 64 GT/s)
┌──────────────────────────────┼────────────────────────────────┐
│  CXL Type2 Device (FPGA with Intel RTile)                     │
│                   ┌─────────▼─────────────┐                   │
│                   │   Intel CXL IP Core   │                   │
│                   │  (CXL.cache + CXL.mem)│                   │
│                   └─────────┬─────────────┘                   │
│                             │ AXI4 (512-bit)                   │
│              ┌──────────────▼──────────────┐                  │
│              │  TileLink-to-CXL Bridge     │ ← NEW COMPONENT  │
│              │  (Coherence Protocol Xlate) │                  │
│              └──────────────┬──────────────┘                  │
│                             │ TileLink (C + D + E)            │
│              ┌──────────────▼──────────────┐                  │
│              │  RISC-V SoC (Chipyard Gen) │                  │
│              │  - Rocket/BOOM Cores       │                  │
│              │  - L1/L2 Caches            │                  │
│              │  - TileLink Interconnect   │                  │
│              └──────────────┬──────────────┘                  │
│                             │                                 │
│              ┌──────────────▼──────────────┐                  │
│              │  Device DDR4 Memory (16GB)  │                  │
│              └─────────────────────────────┘                  │
└────────────────────────────────────────────────────────────────┘
```

---

## Key Design Principles

### 1. **Dual Memory Space Model**

The RISC-V device operates with two distinct memory spaces:

- **Device Memory (HDM - Host-managed Device Memory)**
  - Local DDR4 attached to RISC-V
  - 16GB capacity
  - Non-coherent, private to device
  - Base address: `0x0000_0000_0000` (device-local)

- **Host Memory (Coherent)**
  - Host DRAM accessed via CXL.cache
  - Fully cache-coherent with host CPU
  - Address range: Configured via HDM decoder
  - Base address offset: Configurable via `base_start_address` CSR

### 2. **Cache Coherence Protocol Mapping**

| **TileLink** | **CXL.cache** | **Operation** | **Description** |
|--------------|---------------|---------------|-----------------|
| **AcquireBlock(NtoT)** | **RdOwn** | Exclusive read | Get cacheline with exclusive permission |
| **AcquireBlock(NtoB)** | **RdShared** | Shared read | Get cacheline with read-only permission |
| **AcquireBlock(BtoT)** | **RdOwnNoData** | Upgrade | Upgrade from Shared to Exclusive (no data) |
| **Release(TtoN)** | **WrInv** | Writeback+Invalidate | Write dirty line back and invalidate |
| **Release(TtoB)** | **CleanEvict** | Evict clean | Downgrade to Shared without writeback |
| **ProbeAck(TtoN)** | **RspIFwdM** | Fwd & Invalidate | Forward data to host, invalidate local |
| **ProbeAck(TtoB)** | **RspSFwdM** | Fwd & Downgrade | Forward data to host, downgrade to Shared |
| **Probe** | **SnpInv/SnpData** | Snoop request | Host requests invalidation or data |

---

## Component Design

### **Component 1: TileLink-to-CXL Bridge Module**

**File**: `/home/shu/src/firesim_qts_24_1_cxl_release/qsys/rv64/tilelink_cxl_bridge.sv`

#### **Purpose**
- Convert TileLink cache coherence protocol to CXL.cache semantics
- Map TileLink permissions (T/B/N) to CXL cache states (M/E/S/I)
- Handle bidirectional coherence (snoops from host)

#### **Interface Definition**

```systemverilog
module tilelink_cxl_bridge #(
    parameter ADDR_WIDTH = 52,
    parameter DATA_WIDTH = 512,  // 64 bytes
    parameter ID_WIDTH = 12,
    parameter TL_SOURCE_WIDTH = 8
)(
    input  logic clk,
    input  logic rstn,

    // TileLink Master Interface (from RocketChip)
    // Channel A: Master requests
    input  logic                     tl_a_valid,
    output logic                     tl_a_ready,
    input  logic [2:0]               tl_a_opcode,   // Acquire, Get, Put
    input  logic [2:0]               tl_a_param,    // Grow permissions
    input  logic [2:0]               tl_a_size,     // 2^size bytes
    input  logic [TL_SOURCE_WIDTH-1:0] tl_a_source,
    input  logic [ADDR_WIDTH-1:0]    tl_a_address,
    input  logic [DATA_WIDTH/8-1:0]  tl_a_mask,
    input  logic [DATA_WIDTH-1:0]    tl_a_data,

    // Channel B: Slave requests (Probes from CXL)
    output logic                     tl_b_valid,
    input  logic                     tl_b_ready,
    output logic [2:0]               tl_b_opcode,   // Probe
    output logic [2:0]               tl_b_param,    // Cap permissions
    output logic [2:0]               tl_b_size,
    output logic [TL_SOURCE_WIDTH-1:0] tl_b_source,
    output logic [ADDR_WIDTH-1:0]    tl_b_address,

    // Channel C: Master responses to probes
    input  logic                     tl_c_valid,
    output logic                     tl_c_ready,
    input  logic [2:0]               tl_c_opcode,   // ProbeAck, Release
    input  logic [2:0]               tl_c_param,    // Report/Shrink
    input  logic [2:0]               tl_c_size,
    input  logic [TL_SOURCE_WIDTH-1:0] tl_c_source,
    input  logic [ADDR_WIDTH-1:0]    tl_c_address,
    input  logic [DATA_WIDTH-1:0]    tl_c_data,

    // Channel D: Slave responses
    output logic                     tl_d_valid,
    input  logic                     tl_d_ready,
    output logic [2:0]               tl_d_opcode,   // Grant, AccessAck
    output logic [2:0]               tl_d_param,    // Cap permissions
    output logic [2:0]               tl_d_size,
    output logic [TL_SOURCE_WIDTH-1:0] tl_d_source,
    output logic [ID_WIDTH-1:0]      tl_d_sink,
    output logic [DATA_WIDTH-1:0]    tl_d_data,
    output logic                     tl_d_denied,
    output logic                     tl_d_corrupt,

    // Channel E: Grant acknowledgments
    input  logic                     tl_e_valid,
    output logic                     tl_e_ready,
    input  logic [ID_WIDTH-1:0]      tl_e_sink,

    // AXI4 Interface to CXL IP (with CXL.cache extensions)
    // Write Address Channel
    output logic                     axi_awvalid,
    input  logic                     axi_awready,
    output logic [ID_WIDTH-1:0]      axi_awid,
    output logic [ADDR_WIDTH-1:0]    axi_awaddr,
    output logic [7:0]               axi_awlen,     // Always 0 (single)
    output logic [2:0]               axi_awsize,    // Always 6 (64B)
    output logic [1:0]               axi_awburst,   // Always 0 (FIXED)
    output t_axi4_awuser             axi_awuser,    // CXL.cache opcode

    // Write Data Channel
    output logic                     axi_wvalid,
    input  logic                     axi_wready,
    output logic [DATA_WIDTH-1:0]    axi_wdata,
    output logic [DATA_WIDTH/8-1:0]  axi_wstrb,
    output logic                     axi_wlast,
    output t_axi4_wuser              axi_wuser,     // Poison bit

    // Write Response Channel
    input  logic                     axi_bvalid,
    output logic                     axi_bready,
    input  logic [ID_WIDTH-1:0]      axi_bid,
    input  logic [1:0]               axi_bresp,

    // Read Address Channel
    output logic                     axi_arvalid,
    input  logic                     axi_arready,
    output logic [ID_WIDTH-1:0]      axi_arid,
    output logic [ADDR_WIDTH-1:0]    axi_araddr,
    output logic [7:0]               axi_arlen,
    output logic [2:0]               axi_arsize,
    output logic [1:0]               axi_arburst,
    output t_axi4_aruser             axi_aruser,    // CXL.cache opcode

    // Read Data Channel
    input  logic                     axi_rvalid,
    output logic                     axi_rready,
    input  logic [ID_WIDTH-1:0]      axi_rid,
    input  logic [DATA_WIDTH-1:0]    axi_rdata,
    input  logic                     axi_rlast,
    input  logic [1:0]               axi_rresp,
    input  t_axi4_ruser              axi_ruser,     // Poison bit

    // Configuration
    input  logic [ADDR_WIDTH-1:0]    base_start_address,  // Host memory base
    input  logic                     enable_coherence      // Enable CXL.cache
);
```

#### **Key State Machines**

**1. Acquire Tracker FSM**
```
States: IDLE → WAIT_AR → WAIT_R → SEND_GRANT → WAIT_GRANT_ACK → IDLE
        IDLE → WAIT_AW → WAIT_W → WAIT_B → SEND_GRANT → WAIT_GRANT_ACK → IDLE

Logic:
- On AcquireBlock(NtoT): Send AR with opcode=RdOwn (eRD_EM)
- On AcquireBlock(NtoB): Send AR with opcode=RdShared (eRD_S)
- On AcquireBlock(BtoT): Send AR with opcode=RdOwnNoData (upgrade path)
- On Put: Send AW+W with opcode=WrInv or WrPartM
- Track source ID to match grants
```

**2. Release Handler FSM**
```
States: IDLE → WAIT_AW → WAIT_W → WAIT_B → SEND_RELEASEACK → IDLE

Logic:
- On Release(TtoN) with data: Send AW+W with opcode=WrInv
- On Release(TtoB) with data: Send AW+W with opcode=WrPartM
- On Release(TtoN) without data: Send instant ReleaseAck
```

**3. Probe Generator FSM** (Host-initiated)
```
States: IDLE → SEND_PROBE → WAIT_PROBEACK → FORWARD_DATA → IDLE

Logic:
- CXL IP sends snoop via special sideband
- Convert SnpInv → Probe(toN)
- Convert SnpData → Probe(toB)
- Forward ProbeAck data back to host via AXI write
```

---

### **Component 2: Qsys Integration Wrapper**

**File**: `/home/shu/src/firesim_qts_24_1_cxl_release/qsys/rv64/rv64_cxl_top.sv`

```systemverilog
module rv64_cxl_top (
    // Clock and Reset
    input  logic        slow_clk,        // 100 MHz reference
    input  logic        slow_rstn,
    input  logic        hip_clk,         // 250 MHz CXL clock
    input  logic        hip_rstn,

    // CSR AVMM Interface (from CXL IP)
    input  logic        csr_clk,
    input  logic        csr_rstn,
    output logic        csr_mm_m0_waitrequest,
    output logic [63:0] csr_mm_m0_readdata,
    output logic        csr_mm_m0_readdatavalid,
    input  logic [63:0] csr_mm_m0_writedata,
    input  logic [22:0] csr_mm_m0_address,
    input  logic        csr_mm_m0_write,
    input  logic        csr_mm_m0_read,
    input  logic [7:0]  csr_mm_m0_byteenable,

    // DDR4 Memory Interface (AXI4)
    output logic [11:0] ddr4_mm_awid,
    output logic [63:0] ddr4_mm_awaddr,
    output logic        ddr4_mm_awvalid,
    input  logic        ddr4_mm_awready,
    output logic [511:0] ddr4_mm_wdata,
    output logic [63:0] ddr4_mm_wstrb,
    output logic        ddr4_mm_wlast,
    output logic        ddr4_mm_wvalid,
    input  logic        ddr4_mm_wready,
    input  logic [11:0] ddr4_mm_bid,
    input  logic [1:0]  ddr4_mm_bresp,
    input  logic        ddr4_mm_bvalid,
    output logic        ddr4_mm_bready,
    output logic [11:0] ddr4_mm_arid,
    output logic [63:0] ddr4_mm_araddr,
    output logic        ddr4_mm_arvalid,
    input  logic        ddr4_mm_arready,
    input  logic [11:0] ddr4_mm_rid,
    input  logic [511:0] ddr4_mm_rdata,
    input  logic [1:0]  ddr4_mm_rresp,
    input  logic        ddr4_mm_rlast,
    input  logic        ddr4_mm_rvalid,
    output logic        ddr4_mm_rready,

    // CXL Coherent Memory Interface (AXI4 with extensions)
    // This connects to the TileLink bridge
    input  logic                    cxl_awvalid,
    output logic                    cxl_awready,
    input  logic [11:0]             cxl_awid,
    input  logic [51:0]             cxl_awaddr,
    input  t_axi4_awuser            cxl_awuser,
    input  logic                    cxl_wvalid,
    output logic                    cxl_wready,
    input  logic [511:0]            cxl_wdata,
    input  logic [63:0]             cxl_wstrb,
    input  t_axi4_wuser             cxl_wuser,
    output logic                    cxl_bvalid,
    input  logic                    cxl_bready,
    output logic [11:0]             cxl_bid,
    output logic [1:0]              cxl_bresp,
    input  logic                    cxl_arvalid,
    output logic                    cxl_arready,
    input  logic [11:0]             cxl_arid,
    input  logic [51:0]             cxl_araddr,
    input  t_axi4_aruser            cxl_aruser,
    output logic                    cxl_rvalid,
    input  logic                    cxl_rready,
    output logic [11:0]             cxl_rid,
    output logic [511:0]            cxl_rdata,
    output logic [1:0]              cxl_rresp,
    output logic                    cxl_rlast,
    output t_axi4_ruser             cxl_ruser
);

// Instantiate RocketChip Verilog
rv64 rv64_inst (
    .clock(hip_clk),
    .reset(!hip_rstn),

    // Memory port (TileLink serialized)
    // ... TileLink signals ...
);

// Instantiate TileLink-to-CXL Bridge
tilelink_cxl_bridge bridge_inst (
    .clk(hip_clk),
    .rstn(hip_rstn),

    // TileLink side connects to rv64
    // AXI side connects to cxl_* ports
);

endmodule
```

---

### **Component 3: Scala Configuration**

**File**: `/home/shu/src/firesim_qts_24_1_cxl_release/external/chipyard/generators/chipyard/src/main/scala/config/IA780iConfigs.scala`

```scala
package chipyard

import org.chipsalliance.cde.config.{Config}

// CXL Type2 Configuration with Cache Coherence
class IA780iRocketConfig extends Config(
  new gemmini.DefaultGemminiConfig ++                     // Gemmini accelerator
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++    // 1 big Rocket core
  new chipyard.config.WithSystemBusWidth(128) ++          // 1024-bit system bus
  new freechips.rocketchip.subsystem.WithAFUMemPort((1 << 30) * 16L) ++ // 16GB DRAM
  new freechips.rocketchip.subsystem.WithCoherentBusTopology ++  // Enable coherence
  new freechips.rocketchip.subsystem.WithInclusiveCache(   // L2 cache config
    nWays = 16,
    nSets = 2048,
    nMSHRs = 32,
    innerBytes = 64,  // Match CXL cache line
    outerBytes = 64
  ) ++
  new chipyard.config.AbstractConfig
)
```

**Key Configuration Points:**
- `WithAFUMemPort(16GB)`: Creates 512-bit memory port with 12-bit IDs
- `WithCoherentBusTopology`: Enables TileLink-C probes
- `WithInclusiveCache`: L2 acts as coherence point, tracks all caches
- `innerBytes=64, outerBytes=64`: Match 64-byte CXL flit size

---

## Address Space Layout

```
RISC-V Device Physical Address Space:
┌──────────────────────────────────────────────────────┐
│ 0x0000_0000_0000 - 0x0000_0003_FFFF_FFFF (16GB)      │ Device DDR4
│   - Non-coherent, local memory                        │
│   - Fast access, no snoops                            │
├──────────────────────────────────────────────────────┤
│ 0x0000_0004_0000_0000 - 0x0000_0007_FFFF_FFFF (16GB) │ Host Memory (Coherent)
│   - Mapped to host DRAM via CXL.cache                 │
│   - Base = base_start_address CSR                     │
│   - Fully cache-coherent with host CPU                │
│   - HDM decoder routes based on address               │
└──────────────────────────────────────────────────────┘

Host CPU Physical Address Space:
┌──────────────────────────────────────────────────────┐
│ 0x0000_0000_0000_0000 - ...                          │ Host DRAM
├──────────────────────────────────────────────────────┤
│ 0x0000_0002_0000_0000 - 0x0000_0005_FFFF_FFFF (16GB) │ CXL Type2 Device Memory
│   - HDM exposed by device                             │
│   - Interleaved or direct-mapped                      │
│   - Appears as normal DRAM to host                    │
│   - Accessed via CXL.mem protocol                     │
└──────────────────────────────────────────────────────┘
```

**Address Translation Example:**
- RISC-V write to `0x0000_0004_1000_0000`
- Bridge adds `base_start_address` = `0x0000_0002_0000_0000`
- CXL transaction targets host address `0x0000_0006_1000_0000`
- Host CPU sees RISC-V accessing its memory space

---

## Cache Coherence Operations

### **Example 1: RISC-V Reads Shared Data**

```
1. RISC-V: lw x1, 0x400010000  # Load from host memory
2. L1 Cache: Miss
3. L2 Cache: Miss
4. TileLink: AcquireBlock(NtoB, addr=0x400010000)  # Request shared
5. Bridge: Convert to AXI AR(opcode=RdShared, addr=0x200010000 + base)
6. CXL.cache: D2H RdShared request
7. Host: Checks CPU caches, may downgrade from Modified to Shared
8. Host: Returns data with Shared permission
9. Bridge: Receives AXI R response
10. Bridge: Sends TileLink GrantData(toB)  # Grant shared permission
11. L2: Allocate in Shared state
12. L1: Allocate in Shared state
13. RISC-V: Instruction completes
```

### **Example 2: RISC-V Modifies Host Cacheline**

```
1. RISC-V: sw x1, 0x400010000  # Store to host memory
2. L1 Cache: Has line in Shared state, needs upgrade
3. TileLink: AcquireBlock(BtoT, addr=0x400010000)  # Upgrade to exclusive
4. Bridge: Convert to AXI AR(opcode=RdOwnNoData)  # Request ownership, no data
5. CXL.cache: D2H RdOwnNoData
6. Host: Invalidates all copies in host CPU caches
7. Host: Grants exclusive permission (no data transfer needed)
8. Bridge: Sends TileLink Grant(toT)  # Grant exclusive permission
9. L1: Upgrade to Modified state
10. RISC-V: Performs write
```

### **Example 3: Host Invalidates RISC-V Cache**

```
1. Host CPU: Wants to modify addr=0x200010000 (maps to RISC-V 0x400010000)
2. Host: Sends CXL.cache SnpInv (Invalidate snoop)
3. Bridge: Receives snoop notification via CXL IP sideband
4. Bridge: Generates TileLink Probe(toN, addr=0x400010000)
5. L2: Lookup, finds in Modified state
6. L2: Sends TileLink ProbeAck(TtoN) with data
7. L1: Also invalidates
8. Bridge: Converts to AXI W (writeback to host)
9. CXL.cache: Sends RspIFwdM (Forward Modified data, Invalidate)
10. Host: Receives data, allocates in Modified state
11. Bridge: Completes probe transaction
```

---

## Implementation Steps

### **Phase 1: Infrastructure Setup** ✓ COMPLETED
- [x] Clone and patch Chipyard
- [x] Clone and patch OpenOCD
- [x] Copy Intel CXL design to external/
- [x] Apply ed.patch for AFU extensions
- [x] Build OpenOCD with XVC JTAG support

### **Phase 2: RocketChip RTL Generation** ✅ COMPLETED
- [x] Fix Chipyard Scala build issues
- [x] Configure IA780iRocketConfig with coherence
- [x] Generate Verilog with `make verilog`
- [x] Run `./scripts/link_rtl.sh` to create symlink to relelase/qsys/rv64/rv64.v

### **Phase 3: TileLink-to-CXL Bridge Development**
- [ ] Implement `tilelink_cxl_bridge.sv`
  - [ ] AXI4 user field packers/unpackers
  - [ ] TileLink channel A handler (Acquire/Get/Put)
  - [ ] TileLink channel C handler (ProbeAck/Release)
  - [ ] AXI to TileLink channel D (Grant/AccessAck)
  - [ ] Probe generator from CXL snoops
  - [ ] Transaction ID management
- [ ] Write testbench for bridge
  - [ ] Test acquire sequences
  - [ ] Test probe handling
  - [ ] Test permission transitions

### **Phase 4: Qsys Integration**
- [ ] Update `rv64_qsys.qsys` system
  - [ ] Add TileLink-CXL bridge component
  - [ ] Connect RocketChip TileLink port
  - [ ] Connect CXL coherent interface
  - [ ] Add clock domain crossings
- [ ] Configure Intel CXL IP
  - [ ] Enable CXL.cache protocol
  - [ ] Set HDM decoder parameters
  - [ ] Configure base_start_address CSR

### **Phase 5: Top-Level Integration**
- [ ] Modify `ed_top_wrapper_typ2.sv`
  - [ ] Instantiate rv64_cxl_top
  - [ ] Connect to CXL IP coherent path
  - [ ] Wire up CSR access for configuration
- [ ] Update `cxltyp2_ed.qsf` constraints
  - [ ] Add timing constraints for TileLink
  - [ ] Pin assignments for debug signals

### **Phase 6: Verification**
- [ ] Unit tests
  - [ ] Bridge protocol conversion
  - [ ] Coherence state transitions
- [ ] Integration tests
  - [ ] RISC-V software accessing host memory
  - [ ] Host software accessing device memory
  - [ ] Cache coherence validation
- [ ] Hardware bring-up
  - [ ] JTAG connection via OpenOCD
  - [ ] Load RISC-V software
  - [ ] Monitor CXL transactions

---

## Software Stack

### **RISC-V Bare-Metal Application**

```c
// test_cxl_coherence.c
#include <stdint.h>

// Memory regions
#define DEVICE_MEM_BASE 0x00000000UL  // Local DDR4
#define HOST_MEM_BASE   0x400000000UL // Coherent host memory

volatile uint64_t *device_ptr = (uint64_t*)DEVICE_MEM_BASE;
volatile uint64_t *host_ptr   = (uint64_t*)HOST_MEM_BASE;

void test_cacheline_manipulation() {
    // Test 1: Read from host (should trigger RdShared)
    uint64_t value = *host_ptr;

    // Test 2: Write to host (should trigger RdOwn)
    *host_ptr = 0xDEADBEEF;

    // Test 3: Writeback (Release when evicted)
    for (int i = 0; i < 10000; i++) {
        host_ptr[i] = i;  // Force cache pressure, evictions
    }

    // Test 4: Atomic operation on host cacheline
    __sync_fetch_and_add(host_ptr, 1);
}

int main() {
    test_cacheline_manipulation();
    return 0;
}
```

### **Host Validation Tool**

```c
// host_coherence_test.c
#include <stdio.h>
#include <sys/mman.h>
#include <fcntl.h>

#define CXL_DEVICE_MEM 0x200000000UL  // CXL device HDM
#define TEST_SIZE 4096

int main() {
    // Map CXL device memory
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    void *cxl_mem = mmap(NULL, TEST_SIZE, PROT_READ | PROT_WRITE,
                         MAP_SHARED, fd, CXL_DEVICE_MEM);

    volatile uint64_t *data = (uint64_t*)cxl_mem;

    // Write from host side
    data[0] = 0xCAFEBABE;

    // RISC-V should see this via coherence
    // Read back (may trigger snoop to RISC-V if cached)
    printf("Value: 0x%lx\n", data[0]);

    // Verify RISC-V wrote back correctly
    printf("RISC-V wrote: 0x%lx\n", data[100]);

    munmap(cxl_mem, TEST_SIZE);
    close(fd);
    return 0;
}
```

---

## Debugging and Verification Tools

### **1. Signal Tap Logic Analyzer**
Configure in Quartus to capture:
- TileLink A/B/C/D/E channel transactions
- AXI4 AR/AW/R/W/B channels
- CXL.cache opcodes (awuser.opcode, aruser.opcode)
- Coherence state transitions

### **2. OpenOCD JTAG Debugging**
```bash
# Connect to RISC-V via Xilinx XVC
openocd -f external/openocd/board/xvc_rv.cfg

# GDB remote debugging
riscv64-unknown-elf-gdb test_cxl_coherence.elf
(gdb) target remote localhost:3333
(gdb) load
(gdb) break test_cacheline_manipulation
(gdb) continue
```

### **3. CXL Protocol Analyzer**
Use Teledyne LeCroy or similar to capture:
- D2H request types (RdOwn, RdShared, etc.)
- H2D snoop types (SnpInv, SnpData)
- Response timings
- Cache state transitions

---

## Performance Considerations

### **Latency Budget**
- **Local DDR4 access**: ~80ns
- **Host memory via CXL.cache**:
  - Hit in host L3: ~150ns (25ns link + 50ns CXL IP + 75ns host)
  - Miss to host DRAM: ~250ns
- **Coherence probe**: ~200ns (roundtrip)

### **Bandwidth**
- **CXL 3.0 x16**: 64 GT/s × 2 bytes × 16 lanes = 2048 GB/s (theoretical)
- **Practical (68B flit, encoding)**: ~128 GB/s per direction
- **Device DDR4**: 38.4 GB/s (DDR4-2400 dual-channel)

### **Optimization Strategies**
1. **Prefetching**: Use TileLink Hint messages for read-ahead
2. **Write combining**: Batch writes to same cacheline
3. **Victim cache**: Reduce eviction traffic
4. **NUMA awareness**: Pin host threads to RISC-V CXL memory

---

## Known Limitations

1. **No Directory Protocol**: Intel CXL IP uses snoop filter, not full directory
2. **64B Cacheline Only**: Cannot mix with 128B host cachelines
3. **Limited Probe Concurrency**: ~32 outstanding probes
4. **No Atomic Forwarding**: AMOs complete locally, then propagate
5. **PCIe BAR Size**: Max 256GB addressable via HDM decoder

---

## Future Enhancements

1. **CXL 3.0 Features**
   - Multiple logical devices
   - Dynamic capacity
   - Memory pooling

2. **Multi-Socket**
   - Multiple RISC-V devices coherent with each other
   - Cache-to-cache transfers

3. **Accelerator Integration**
   - Gemmini coherent DMA to host
   - Vector unit accessing host memory

---

## References

- CXL 3.0 Specification (cache coherence protocol)
- Intel Agilex CXL IP User Guide
- TileLink 1.8 Specification
- RocketChip Generator Documentation
- Chipyard Documentation

---

## Support

For questions or issues, please check:
- GitHub Issues: https://github.com/ucb-bar/chipyard/issues
- Intel FPGA Forums: https://community.intel.com/
- CXL Consortium: https://www.computeexpresslink.org/

---

**Document Version**: 1.1
**Last Updated**: 2025-11-03
**Author**: Claude Code Integration Team

---

## Appendix: RTL Generation Status (Updated 2025-11-03)

### Chipyard Build Completion ✅

The IA780iRocketConfig has been successfully generated:

**Build Command Used**:
```bash
cd external/chipyard/sims/verilator
make CONFIG=IA780iRocketConfig verilog
```

**Generated Output Location**:
```
external/chipyard/sims/verilator/generated-src/chipyard.harness.TestHarness.IA780iRocketConfig/
```

**Next Steps**:
1. Identify TileLink memory port signals in TestHarness
2. Connect to tilelink_cxl_bridge.sv
3. Integrate into rv64_cxl_wrapper.sv
4. Begin system-level testing
