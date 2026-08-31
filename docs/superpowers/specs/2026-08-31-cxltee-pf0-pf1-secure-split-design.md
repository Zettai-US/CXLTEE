# CXLTEE PF0/PF1 Secure Split Design

**Date:** 2026-08-31  
**Status:** Approved design, pending implementation plan

## Objective

Expose the FPGA's bulk CXL memory through a host-owned PF0 while assigning a
separate PF1 security/control function to a TDX guest. PF0 must retain the full
CXL Type-2 CXL.mem data path and its bandwidth. PF1 must carry only low-rate
authenticated control traffic. Bulk payload must never be copied through PF1
or host DRAM.

The resulting ownership split is:

| Function/resource | Owner | Purpose |
|---|---|---|
| PF0 | Host `cxl_type2_accel` driver | CXL Type-2 discovery, HDM decoder, region, and devdax |
| PF0 HDM devdax range | Mapped into the TD as shared memory | Bulk ciphertext storage and GPU DMA source |
| PF1 | TD through `vfio-pci` | Attestation, session establishment, key control, admission, and doorbells |
| FPGA fabric | Device TCB | Apply PF1-established security state to the PF0 CXL.mem datapath |

PF0 is not passed through to the TD. PF1 passthrough and PF0 memory mapping are
two independent attachments to the same physical FPGA.

## Hardware Advertisement and Ownership

The production image shall enable `CXL_SECURED_BOOTSTRAP` but shall not enable
`CXL_SECURED_VFIO_ONLY`. PF0 shall advertise the valid Type-2 CXL.mem and HDM
capabilities required by host firmware and Linux enumeration. CXL.cache is not
required.

PF0 shall remain bound to `cxl_type2_accel` for the entire VM lifetime. Its
driver shall program the component HDM decoder, create the CXL region, and
expose that region as devdax. The region must not be automatically converted to
System RAM or handled by `dax_kmem`, because pre-session memory initialization
would conflict with fail-closed HDM admission.

PF1 shall expose the existing 2 MiB PF1 user BAR. The implementation initially
decodes only three 4 KiB pages and returns a fail-closed response for the rest:

| PF1 BAR offset | Function |
|---|---|
| `0x0000-0x0fff` | Authenticated session and write-only key-install mailbox |
| `0x1000-0x1fff` | GPU descriptors, doorbells, and completion status |
| `0x2000-0x2fff` | Attestation mailbox |
| `0x3000-0x1fffff` | Reserved; no side effects and defined error/zero response |

The obsolete `ex_default_csr`/Vortex placeholder on PF1 shall be removed from
the active path. The PF1 user BAR must terminate only in the CXLTEE security and
control blocks.

## Internal RTL Split

The R-Tile already provides distinct Avalon-MM endpoints:

- `ip2cafu_avmm_*`: PF0 CAFU/control path.
- `ip2csr_avmm_*`: PF1 user BAR path.

The secure key-install, GPU-control, and attestation page decoders currently
attached to `ip2cafu_avmm_*` shall move to `ip2csr_avmm_*`. Their clocks,
resets, byte enables, read-valid signaling, wait-request behavior, and CDC
logic shall be updated consistently.

PF0's CAFU path shall remain dedicated to standard CXL/DVSEC functionality and
the existing CXL.mem machinery. No sensitive session, key, admission, or
zeroize command shall remain reachable through PF0.

PF1 commands update shared on-chip session state, key slots, and admission
registers. Those signals gate the PF0 CXL.mem datapath internally. PF1 does not
DMA through PF0 and does not relay bulk data.

## Host and TD Flow

1. Program the FPGA and reboot/rescan the host as required for CXL enumeration.
2. Host firmware and Linux enumerate PF0 as a CXL Type-2 memory device.
3. `cxl_type2_accel` binds PF0, commits the HDM decoder, creates the CXL region,
   and exposes `/dev/daxN.M` in devdax mode.
4. The launch preflight verifies that PF0 remains driver-bound and that the
   expected devdax range matches the committed HDM base and size.
5. Bind only PF1 to `vfio-pci`; refuse to unbind or override PF0.
6. Start the TDX VM with PF1 assigned through VFIO and the PF0 devdax range
   mapped as TDX-shared guest memory.
7. The TD uses PF1 to attest the FPGA, establish a fresh authenticated session,
   provision or derive keys into write-only fabric slots, authorize a bounded
   PF0 HDM range, and arm the datapath.
8. The producer places ciphertext directly in PF0 HDM. The GPU performs one
   DMA read from that same physical HDM range into HBM.
9. Completion is reported through PF1. Session teardown revokes the range and
   zeroizes the associated key slots before PF1 is detached.

The QEMU/TDX mapping must be demonstrated to use the same physical devdax pages
without an intermediate copy. If that cannot be proved, the zero-copy claim is
not satisfied even if the VM can read and write an apparently equivalent guest
memory range.

## Security Model

The host remains outside the TCB and controls enumeration, routing, QEMU, and
availability. It may observe, corrupt, replay, remap, or deny accesses to the
shared HDM. Therefore:

- Payload in PF0 HDM is always ciphertext while off die.
- AES-GCM authentication rejects modification.
- Session-bound nonces/counters reject replay and cross-session reuse.
- PF1 commands are authenticated and freshness-protected before affecting
  admission or key state.
- Key slots are write-only from software and inaccessible from PF0 CXL.mem.
- Admission binds a session to an explicit HDM base, length, direction, and
  lifecycle state.
- Reset, VFIO detach, malformed commands, authentication failure, counter
  exhaustion, and timeout all fail closed and zeroize or revoke state.

This design does not prevent host denial of service. TDX-private memory cannot
serve as device-accessible bulk storage; the mapped HDM is TDX-shared and is
protected by application-layer authenticated encryption.

## Performance Invariant

For an `N`-byte payload, the normal path contains one bulk transfer from PF0 HDM
to GPU HBM. The following paths are forbidden:

- PF0 HDM to PF1 BAR.
- PF1 BAR to host DRAM.
- Host DRAM staging to GPU.
- QEMU copying the devdax contents into anonymous guest RAM.

PF1 traffic is limited to fixed-size attestation records, session messages,
descriptors, doorbells, and status. Consequently the PF split does not consume
PF0 bulk bandwidth or reintroduce the confidential-computing bounce buffer.

## Software Changes

The host driver bundle shall make devdax the explicit default for the PF0
volatile Type-2 region and prevent automatic `dax_kmem` conversion. Removal of
PF0 remains a teardown operation and is not part of TD launch.

`scripts/bind_cxl_secured_vfio.sh` shall be changed from a two-function binder
to a PF1-only transactional operation. It shall fail before mutation unless:

- the supplied device identity and PF number are correct;
- PF0 is bound to `cxl_type2_accel`;
- the PF0 CXL region and devdax device exist and match the expected size;
- PF1 has an isolated and usable IOMMU group; and
- PF1 is not already owned by another VM or process.

Rollback restores PF1's prior driver override and binding. It never unbinds,
reprobes, or removes PF0.

The existing VFIO-only bring-up document and checks shall be superseded where
they require both functions to bind to VFIO or require
`CXL_SECURED_VFIO_ONLY` for the production image.

## Verification

### Static and RTL verification

- A structural check proves the three secure pages decode from
  `ip2csr_avmm_*`, not `ip2cafu_avmm_*`.
- A structural check proves `ex_default_csr` is absent from the active PF1 path.
- A structural check proves the production QSF enables
  `CXL_SECURED_BOOTSTRAP` and omits `CXL_SECURED_VFIO_ONLY` and
  `DIAG_MASK_DVSEC_HDM`.
- Simulation exercises PF1 page reads/writes, reserved offsets, malformed
  commands, reset, CDC handshakes, and fail-closed responses.
- Existing CXL.mem and mailbox tests continue to pass after port migration.

### Quartus acceptance

The deliverable SOF requires:

- analysis, synthesis, fitter, timing analyzer, and assembler complete with no
  errors;
- timing requirements met;
- a fresh SOF under the dedicated PF-split revision output directory;
- the exact QSF, compile log, timestamp, byte size, and SHA-256 recorded with
  the artifact; and
- critical warnings reviewed against the known IA-780i signoff boundary.

### Board acceptance

After flashing and rebooting:

1. PF0 and PF1 enumerate with their intended identities and BARs.
2. PF0 advertises valid Type-2 CXL.mem/HDM capabilities.
3. PF0 produces `mem0`, a committed region, and a devdax device without
   becoming System RAM.
4. PF1 alone binds to `vfio-pci`; PF0 and devdax remain healthy.
5. Before authentication, protected HDM payload access fails closed.
6. After an authenticated PF1 session arms a bounded range, a bounded
   write/readback/restore test succeeds only within that range.
7. PF1 reset/detach revokes the range and zeroizes the session.

### Zero-copy acceptance

The TD mapping and GPU measurement are a subsequent integration gate, separate
from SOF generation. Acceptance requires proof that the TD mapping and GPU DMA
resolve to the same physical PF0 HDM range, word-exact transfer in both required
directions, no host-DRAM staging allocation, and bandwidth consistent with the
previous 23-24 GB/s CXL-homed-memory mechanism result.

## Deliverables and Scope Boundary

The one-shot SOF milestone includes the RTL PF split, updated structural and
simulation checks, production build revision, successful full Quartus compile,
and hashed SOF artifact. It does not claim that QEMU/TDX devdax mapping or the
end-to-end GPU zero-copy path has already passed on the board.

The existing host-CXL image remains useful for PF0 enumeration, driver/devdax,
PF1 isolation, and QEMU mapping experiments while the split image is built, but
it is not evidence of the final security boundary because its secure pages are
still attached to PF0 and PF1 still terminates in the legacy CSR block.
