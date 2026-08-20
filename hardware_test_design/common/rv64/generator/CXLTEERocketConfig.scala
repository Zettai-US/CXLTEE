package chipyard

import org.chipsalliance.cde.config.Config
import freechips.rocketchip.subsystem.{
  ExtBus,
  InSubsystem,
  MasterPortParams,
  RocketTileAttachParams,
  TilesLocated
}

/** Enable the privilege modes and PMP entries required by Stage 1. */
class WithCXLTEETEECore extends Config((site, here, up) => {
  case TilesLocated(InSubsystem) => up(TilesLocated(InSubsystem), site) map {
    case tp: RocketTileAttachParams => tp.copy(
      tileParams = tp.tileParams.copy(
        core = tp.tileParams.core.copy(
          useUser = true,
          useSupervisor = true,
          nPMPs = 16)))
    case other => other
  }
})

/**
  * Uncached control-plane aperture consumed locally by rv64_cxl_top.
  *
  * The AFU memory port is 64-byte/cache-line granular.  Using it for the
  * trust CSRs made address bits [5:0] constant and rendered command registers
  * such as 0x19c and 0x334 unreachable.  Keep the final 256 KiB out of the
  * cacheable memory window and export it as an 8-byte AXI4 MMIO port instead.
  */
class WithCXLTEEControlMMIOPort extends Config((site, here, up) => {
  case ExtBus => Some(MasterPortParams(
    base = BigInt("47ffc0000", 16),
    size = BigInt("40000", 16),
    beatBytes = 8,
    idBits = 4,
    maxXferBytes = 8,
    executable = false))
})

/** IA-780i near-CXL security manager with split memory/control AXI ports. */
class IA780iCXLTEERocketConfig extends Config(
  new WithCXLTEETEECore ++
  new WithCXLTEEControlMMIOPort ++
  new freechips.rocketchip.rocket.WithNHugeCores(1) ++
  new freechips.rocketchip.rocket.WithNBreakpoints(4) ++
  new freechips.rocketchip.rocket.WithoutFPU ++
  new chipyard.config.WithSystemBusWidth(128) ++
  // 0x8000_0000 .. 0x4_7ffb_ffff; the following 256 KiB is MMIO.
  new freechips.rocketchip.subsystem.WithAFUMemPort(
    BigInt("3fffc0000", 16)) ++
  new chipyard.config.AbstractConfig)
