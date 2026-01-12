#!/bin/bash
# enable_tee_config.sh
# Adds TEE (Trusted Execution Environment) support to RocketChip configuration
# This enables User mode, Supervisor mode, and increases PMP entries for enclave isolation

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
CHIPYARD_DIR="$REPO_ROOT/external/chipyard"

# File paths
TILE_FRAGMENTS="$CHIPYARD_DIR/generators/chipyard/src/main/scala/config/fragments/TileFragments.scala"
ROCKET_CONFIGS="$CHIPYARD_DIR/generators/chipyard/src/main/scala/config/RocketConfigs.scala"

echo "=============================================="
echo "TEE Configuration Enabler for FireSim QTS"
echo "=============================================="
echo ""
echo "This script will:"
echo "  1. Add WithTEECore config fragment (enables U-mode, S-mode, 16 PMPs)"
echo "  2. Add IA780iTEERocketConfig to RocketConfigs.scala"
echo ""

# Check if files exist
if [ ! -f "$TILE_FRAGMENTS" ]; then
    echo "ERROR: TileFragments.scala not found at $TILE_FRAGMENTS"
    echo "Make sure you have run ./scripts/fetch_and_patch_sources.sh first"
    exit 1
fi

if [ ! -f "$ROCKET_CONFIGS" ]; then
    echo "ERROR: RocketConfigs.scala not found at $ROCKET_CONFIGS"
    exit 1
fi

# Check if already applied
if grep -q "WithTEECore" "$TILE_FRAGMENTS" 2>/dev/null; then
    echo "INFO: WithTEECore already exists in TileFragments.scala"
    TILE_DONE=1
else
    TILE_DONE=0
fi

if grep -q "IA780iTEERocketConfig" "$ROCKET_CONFIGS" 2>/dev/null; then
    echo "INFO: IA780iTEERocketConfig already exists in RocketConfigs.scala"
    CONFIG_DONE=1
else
    CONFIG_DONE=0
fi

if [ "$TILE_DONE" -eq 1 ] && [ "$CONFIG_DONE" -eq 1 ]; then
    echo ""
    echo "TEE configuration already applied. Nothing to do."
    exit 0
fi

# Backup original files
echo "Creating backups..."
[ "$TILE_DONE" -eq 0 ] && cp "$TILE_FRAGMENTS" "$TILE_FRAGMENTS.bak"
[ "$CONFIG_DONE" -eq 0 ] && cp "$ROCKET_CONFIGS" "$ROCKET_CONFIGS.bak"

# =============================================================================
# Step 1: Add WithTEECore to TileFragments.scala
# =============================================================================
if [ "$TILE_DONE" -eq 0 ]; then
    echo "Adding WithTEECore config fragment..."

    # Append the TEE config fragment at the end of the file
    cat >> "$TILE_FRAGMENTS" << 'EOF'

// =============================================================================
// TEE (Trusted Execution Environment) Configuration Fragments
// For Keystone-compatible enclave support and confidential computing
// =============================================================================

/**
 * WithTEECore - Enables TEE prerequisites on Rocket cores
 *
 * This config fragment enables:
 *   - useUser = true      : U-mode for user applications and enclaves
 *   - useSupervisor = true: S-mode for OS/hypervisor
 *   - nPMPs = 16          : 16 PMP entries for fine-grained memory isolation
 *
 * These are the minimum requirements for running Keystone TEE or similar
 * RISC-V enclave frameworks.
 *
 * Memory isolation model:
 *   M-mode: Security Monitor (SM) - manages enclaves, configures PMP
 *   S-mode: OS/Hypervisor - cannot access enclave memory (blocked by PMP)
 *   U-mode: Applications + Enclaves - enclaves isolated via PMP
 */
class WithTEECore extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => up(TilesLocated(InSubsystem), site) map {
    case tp: RocketTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(
        useUser = true,        // Enable User mode (U-mode)
        useSupervisor = true,  // Enable Supervisor mode (S-mode)
        nPMPs = 16             // 16 PMP entries for enclave isolation
      )))
    case tp: boom.v3.common.BoomTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(
        useUser = true,
        useSupervisor = true,
        nPMPs = 16
      )))
    case tp: boom.v4.common.BoomTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(
        useUser = true,
        useSupervisor = true,
        nPMPs = 16
      )))
    case other => other
  }
})

/**
 * WithExtendedPMPs - Increases PMP entries without enabling U/S modes
 * Useful for memory protection in M-mode only systems
 */
class WithExtendedPMPs(n: Int = 16) extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => up(TilesLocated(InSubsystem), site) map {
    case tp: RocketTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(nPMPs = n)))
    case other => other
  }
})

/**
 * WithUserMode - Enables only User mode (no Supervisor)
 * For simple embedded systems with user/machine separation
 */
class WithUserMode extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => up(TilesLocated(InSubsystem), site) map {
    case tp: RocketTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(useUser = true)))
    case other => other
  }
})

/**
 * WithSupervisorMode - Enables Supervisor mode (implies User mode)
 * For running a full OS like Linux
 */
class WithSupervisorMode extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => up(TilesLocated(InSubsystem), site) map {
    case tp: RocketTileAttachParams => tp.copy(tileParams = tp.tileParams.copy(
      core = tp.tileParams.core.copy(
        useUser = true,
        useSupervisor = true
      )))
    case other => other
  }
})
EOF

    echo "  Added WithTEECore to TileFragments.scala"
fi

# =============================================================================
# Step 2: Add TEE configs to RocketConfigs.scala
# =============================================================================
if [ "$CONFIG_DONE" -eq 0 ]; then
    echo "Adding TEE-enabled Rocket configurations..."

    # Append the TEE configs at the end of the file
    cat >> "$ROCKET_CONFIGS" << 'EOF'

// =============================================================================
// TEE-Enabled Configurations for Confidential Computing Research
// Branch: cxl-tee
// =============================================================================

/**
 * IA780iTEERocketConfig - TEE-enabled Rocket for CXL confidential computing
 *
 * This configuration enables:
 *   - Full privilege hierarchy (M/S/U modes)
 *   - 16 PMP entries for enclave memory isolation
 *   - Compatible with Keystone TEE framework
 *
 * Use this config for:
 *   - Running Keystone Security Monitor + enclaves
 *   - Secure CPU-GPU data transfer research (bounce buffer optimization)
 *   - CXL TEE integration experiments
 *
 * Build command:
 *   cd external/chipyard && ./scripts/build-toolchains.sh riscv-tools
 *   make CONFIG=IA780iTEERocketConfig -C sims/verilator
 */
class IA780iTEERocketConfig extends Config(
  new chipyard.config.WithTEECore ++                    // Enable TEE: U-mode, S-mode, 16 PMPs
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++  // 1 high-performance Rocket core
  new chipyard.config.AbstractConfig)

/**
 * IA780iTEEDualCoreConfig - Dual-core TEE configuration
 * For SMP experiments with enclave support
 */
class IA780iTEEDualCoreConfig extends Config(
  new chipyard.config.WithTEECore ++
  new freechips.rocketchip.rocket.WithNHugeCores(2) ++
  new chipyard.config.AbstractConfig)

/**
 * IA780iTEEMinimalConfig - Smaller TEE config for faster simulation
 * Uses BigCore instead of HugeCore for reduced simulation time
 */
class IA780iTEEMinimalConfig extends Config(
  new chipyard.config.WithTEECore ++
  new freechips.rocketchip.rocket.WithNBigCores(1) ++
  new chipyard.config.AbstractConfig)
EOF

    echo "  Added IA780iTEERocketConfig to RocketConfigs.scala"
fi

echo ""
echo "=============================================="
echo "TEE Configuration Complete!"
echo "=============================================="
echo ""
echo "New configurations available:"
echo "  - IA780iTEERocketConfig     : Single TEE-enabled Rocket core"
echo "  - IA780iTEEDualCoreConfig   : Dual-core TEE configuration"
echo "  - IA780iTEEMinimalConfig    : Smaller config for faster simulation"
echo ""
echo "Features enabled:"
echo "  - User mode (U-mode)        : For applications and enclaves"
echo "  - Supervisor mode (S-mode)  : For OS/hypervisor"
echo "  - 16 PMP entries            : For memory isolation"
echo ""
echo "Next steps:"
echo "  1. Build the TEE-enabled RTL:"
echo "     ./scripts/build_chipyard_rtl.sh IA780iTEERocketConfig"
echo ""
echo "  2. (Optional) Set up Keystone TEE:"
echo "     git clone https://github.com/keystone-enclave/keystone.git"
echo "     # Follow Keystone build instructions"
echo ""
echo "  3. Link the generated RTL:"
echo "     ./scripts/link_rtl.sh"
echo ""
echo "Backups saved to:"
[ "$TILE_DONE" -eq 0 ] && echo "  $TILE_FRAGMENTS.bak"
[ "$CONFIG_DONE" -eq 0 ] && echo "  $ROCKET_CONFIGS.bak"
echo ""
