#!/bin/bash
# add_cxl_type3_pmp_config.sh
# Adds CXL Type-3 PMP Security Controller configuration
# Uses a tiny RV32I core with PMP for memory access control

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
CHIPYARD_DIR="$REPO_ROOT/external/chipyard"

ROCKET_CONFIGS="$CHIPYARD_DIR/generators/chipyard/src/main/scala/config/RocketConfigs.scala"
TILE_FRAGMENTS="$CHIPYARD_DIR/generators/chipyard/src/main/scala/config/fragments/TileFragments.scala"

echo "=============================================="
echo "CXL Type-3 PMP Controller Configuration"
echo "=============================================="

# Check if already applied
if grep -q "CXLType3PMPConfig" "$ROCKET_CONFIGS" 2>/dev/null; then
    echo "INFO: CXL Type-3 PMP config already exists."
    exit 0
fi

# Backup
cp "$ROCKET_CONFIGS" "$ROCKET_CONFIGS.bak.type3"

echo "Adding WithTinyPMPCore fragment..."

# Add config fragment if not exists
if ! grep -q "WithTinyPMPCore" "$TILE_FRAGMENTS" 2>/dev/null; then
    cat >> "$TILE_FRAGMENTS" << 'EOF'

// =============================================================================
// CXL Type-3 PMP Security Controller Configuration
// =============================================================================

/**
 * WithTinyPMPCore - Tiny RV32I core optimized for PMP-based security control
 *
 * For CXL Type-3 devices where RISC-V acts as memory access gatekeeper:
 *   - Runs Security Monitor in M-mode
 *   - Configures PMP entries based on host requests
 *   - Checks CXL memory accesses against PMP rules
 *
 * Features:
 *   - RV32IM (32-bit with multiply/divide)
 *   - 16 PMP entries for fine-grained memory protection
 *   - No FPU, no VM (minimal footprint)
 *   - 16KB scratchpad for Security Monitor code/data
 */
class WithTinyPMPCore extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => {
    val tinyPMP = freechips.rocketchip.tile.RocketTileParams(
      core = freechips.rocketchip.rocket.RocketCoreParams(
        xLen = 32,                    // RV32
        pgLevels = 2,                 // Sv32 (not used, but required)
        useVM = false,                // No virtual memory
        useUser = false,              // M-mode only
        useSupervisor = false,        // M-mode only
        nPMPs = 16,                   // 16 PMP entries for security
        fpu = None,                   // No floating point
        mulDiv = Some(freechips.rocketchip.rocket.MulDivParams(mulUnroll = 8))
      ),
      btb = None,                     // No branch target buffer
      dcache = Some(freechips.rocketchip.rocket.DCacheParams(
        rowBits = site(freechips.rocketchip.subsystem.SystemBusKey).beatBits,
        nSets = 256,                  // 16KB scratchpad
        nWays = 1,
        nTLBSets = 1,
        nTLBWays = 4,
        nMSHRs = 0,
        blockBytes = site(freechips.rocketchip.subsystem.CacheBlockBytes),
        scratch = Some(0x80000000L)   // Scratchpad base address
      )),
      icache = Some(freechips.rocketchip.rocket.ICacheParams(
        rowBits = site(freechips.rocketchip.subsystem.SystemBusKey).beatBits,
        nSets = 64,
        nWays = 1,
        nTLBSets = 1,
        nTLBWays = 4,
        blockBytes = site(freechips.rocketchip.subsystem.CacheBlockBytes)
      ))
    )
    List(freechips.rocketchip.subsystem.RocketTileAttachParams(
      tinyPMP,
      freechips.rocketchip.subsystem.RocketCrossingParams(
        crossingType = freechips.rocketchip.prci.SynchronousCrossing(),
        master = freechips.rocketchip.subsystem.HierarchicalElementMasterPortParams()
      )
    ))
  }
  case freechips.rocketchip.subsystem.NumTiles => 1
  case freechips.rocketchip.subsystem.ClustersLocated(_) => Nil
})
EOF
    echo "  Added WithTinyPMPCore to TileFragments.scala"
fi

echo "Adding CXL Type-3 configs to RocketConfigs.scala..."

cat >> "$ROCKET_CONFIGS" << 'EOF'

// =============================================================================
// CXL Type-3 PMP Security Controller Configurations
// For memory access control in CXL memory expander devices
// =============================================================================

/**
 * CXLType3PMPConfig - Tiny RISC-V for CXL Type-3 PMP security
 *
 * Architecture:
 *   Host CPU ──► CXL.mem ──► [This Core: PMP Check] ──► DDR
 *
 * The core runs Security Monitor firmware that:
 *   1. Receives PMP configuration from host (via CXL MMIO)
 *   2. Checks incoming CXL memory requests against PMP rules
 *   3. Forwards valid requests to DDR, denies invalid ones
 *
 * Use case: Confidential computing memory isolation for CXL-attached memory
 */
class CXLType3PMPConfig extends Config(
  new chipyard.config.WithTinyPMPCore ++
  new testchipip.soc.WithNoScratchpads ++
  new freechips.rocketchip.subsystem.WithIncoherentBusTopology ++
  new freechips.rocketchip.subsystem.WithNBanks(0) ++
  new freechips.rocketchip.subsystem.WithNoMemPort ++
  new chipyard.config.AbstractConfig)

/**
 * CXLType3PMPWithMemConfig - Same as above but with external memory port
 * Use this if you want the RISC-V to also access DDR directly
 */
class CXLType3PMPWithMemConfig extends Config(
  new chipyard.config.WithTinyPMPCore ++
  new testchipip.soc.WithNoScratchpads ++
  new freechips.rocketchip.subsystem.WithIncoherentBusTopology ++
  new chipyard.config.AbstractConfig)
EOF

echo ""
echo "=============================================="
echo "CXL Type-3 PMP Configuration Added!"
echo "=============================================="
echo ""
echo "New configurations:"
echo "  - CXLType3PMPConfig        : Tiny RV32I + 16 PMPs (no mem port)"
echo "  - CXLType3PMPWithMemConfig : Tiny RV32I + 16 PMPs (with mem port)"
echo ""
echo "Core specs:"
echo "  - RV32IM (32-bit with mul/div)"
echo "  - 16 PMP entries"
echo "  - 16KB scratchpad"
echo "  - M-mode only (no OS needed)"
echo "  - ~15K gates estimated"
echo ""
echo "Build command:"
echo "  ./scripts/build_chipyard_rtl.sh CXLType3PMPConfig"
echo ""
