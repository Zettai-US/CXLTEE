# P2 buffer-provider interface: code-only design

Status: design for user review; implementation and tests have not started.

## Scope and evidence

Build the source-buffer interface and its software tests before implementing
the device-DAX-to-NVIDIA mapping backend. This is one bounded component of P2,
not completion of P2 or proof of DIRECT placement.

The inspected project checkout is `cxltee` at
`431eafbe6bf4a74a4014393971272096e70f5833`. The NVIDIA source pin remains
`595.91.07`, commit `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`.

Current evidence establishes two separate results:

- P1's bounded confidential transfers passed on ordinary shared DMA memory.
  Its longer-running guest stability qualification failed and remains unresolved.
- The QEMU CXL test passed seven CPU mapping checks in an ordinary KVM guest.
  It used host-RAM-backed emulation and a test-only cache-invalidation bypass;
  it establishes neither TDX compatibility nor GPU DMA access.

The current P1 patch allocates its own source memory with
`uvm_mem_alloc_sysmem_dma()`. Its ioctl cannot accept an external allocation.
The new work must not silently relabel that allocation as CXL.

## Approach and alternatives

Selected approach: introduce a small driver-side provider contract, exercise
it using the existing ordinary-shared-memory backend, and test its lifecycle
using a fault-injecting hosted C backend. Preserve the original P1 patch and
put this change in a separate opt-in patch layered on top.

An immediate device-DAX importer would combine this refactoring with unresolved
Linux page-lifetime, TDX sharing, and NVIDIA GPU mapping questions. Defer that
backend to the next implementation slice. A standalone Python simulation would
be smaller, but would not exercise the same implementation used by the driver;
do not use it as the acceptance test for this component.

No new runtime ioctl or DAX selection flag is added in this slice. The kernel
caller selects the ordinary-memory backend. Unsupported backend selection in
the provider contract fails before allocation or native IV reservation.

## Component boundary

The provider owns the H2D source ciphertext and tag allocation references,
CPU mappings, GPU mappings, and their lifecycle. It never owns a key, plaintext,
native IV counter, GPU channel, protected destination, or application completion.

The P1 worker continues to own authorization, serialization, native reservation,
generation checks, encryption, CE submission, confidential readback, and the
existing failure quarantine. Return-path buffers remain unchanged.

The normal lifecycle is:

`acquire backing -> map CPU/GPU -> write ciphertext/tag -> synchronize -> submit -> prove completion -> release mappings/backing`

The provider operates under the existing sleepable P1 mutex. Callbacks may sleep;
none run while holding a spinlock or with interrupts disabled. This slice adds
neither concurrency nor multiple in-flight native records.

## Address and descriptor contract

Use distinct C wrapper structures for allocation-relative offsets, GPU DMA
addresses, and GPU virtual addresses. CPU mappings are pointers, not integers
interchangeable with either GPU address type. The provider's opaque allocation
and mapping cookies remain private to its backend.

An allocation descriptor records a trusted backend kind, capacity, owner token,
and monotonically increasing registration generation. A record view captures
that generation plus separate ciphertext and tag spans. Only the driver/backend
constructs descriptors; no shared-memory status word supplies their fields.

For the initial implementation, the ciphertext span is exactly 4096 bytes and
the tag span is exactly 16 bytes. Each has a 4096-byte backing allocation, as in
P1 today. They need not be contiguous or share a GPU virtual mapping. A later
CXL backend must support the specified separate-page 8192-byte output slot;
do not infer contiguity from the ordinary-memory backend.

Ciphertext and tag offsets must be 4096-byte aligned. Compare spans for overlap
only when they identify the same backing allocation; equal offsets in distinct
allocations are valid. Validate nonzero sizes, alignment, complete ranges, and
non-overlap before any backend acquisition. Check ranges using subtraction after validating
the offset, so integer overflow cannot make an out-of-bounds span appear valid.
Reject stale owner/generation, backend mismatch, and generation-counter wrap.
Reject unknown backend kinds. A successful CPU mapping alone never supplies a
GPU address or authorizes submission.

## Backend operations

Provide explicit operations for backing acquisition, CPU mapping, GPU mapping,
source write, synchronization for GPU reads, GPU unmapping, CPU unmapping, and
backing release. Retaining a driver-owned allocation is the ordinary-memory
backend's lifetime mechanism; it must not be reported as pinning DAX pages.

Use existing NVIDIA allocation/mapping APIs for the ordinary-memory backend.
Do not reconstruct a DMA address from a CPU pointer or physical-address integer.
The CE receives the native GPU virtual addresses returned by that backend.
Keep the current native memory-ordering requirement before submission; do not
claim that a generic barrier establishes CXL cache coherence for a future backend.

Each acquisition/mapping callback transfers ownership only on success and must
undo its own partial acquisition on failure. Successfully completed earlier
callbacks remain tracked by the provider. Write/synchronize failures may leave
modified bytes, but never release resources or declare READY. Every acquired resource is released at most once, in
reverse order, and only after the lifetime gate permits release. GPU/device and
module references must outlive the provider's resources.

## State, submission, and failure contract

States are EMPTY, ACQUIRED, MAPPED, READY, IN_FLIGHT, COMPLETE, QUARANTINED,
and RELEASED. Acquisition bookkeeping tracks ciphertext and tag independently,
including partial failures. New registrations use a new generation rather than
reviving an old handle.

- Only a fully mapped, fully written, synchronized pair can become READY.
- Mark IN_FLIGHT immediately before the first command that may expose the
  record to the GPU. If submission returns an uncertain result, treat it as
  potentially active; do not roll back to READY.
- COMPLETE is set only by the trusted P1 worker after its existing authenticated
  readback and comparison succeed, not by a caller-supplied completion flag.
- Pre-reservation failures unwind acquired resources and invalidate the view.
- Any failure once the P1 lease enters RESERVED preserves its existing rule:
  poison the lease, quarantine the source pair with the destination/return
  buffers/tracker, and retain GPU/module references until reboot. This applies
  even if the source provider has not yet reached IN_FLIGHT or IV reservation
  itself failed. Use the existing lease stage, not a nonzero reservation count,
  to select this conservative failure path.
- Timeout, process exit, descriptor close, fatal UVM status, and a requested
  reset are not evidence that DMA has stopped. None releases quarantine.
- RELEASED invalidates addresses and cookies. Repeated release is harmless and
  invokes no backend callback twice. Other operations on RELEASED or stale
  views fail. QUARANTINED has no ordinary release path in this slice.

Preserve one native IV reservation and one native submission for each new P1
record. Cached exact retries do not call the provider again. A same-sequence
request with different contents retains the existing lease-poisoning behavior.
The provider never implements native nonce generation or key rotation.

## File boundaries

All implementation files belong under
`kernel_driver/nvidia-595.91.07-cxlcc-p1/`:

- `patches/0002-cxlcc-p2-buffer-provider.patch`: provider contract/lifecycle,
  ordinary-memory backend, minimal P1 integration, and build registration.
  The driver source units are `uvm_cxlcc_buffer_provider.h`,
  `uvm_cxlcc_buffer_provider.c`, and `uvm_cxlcc_buffer_sysmem.c`.
- `prepare_provider_driver.py`: prepare a fresh pinned tree using the existing
  P1 preparation path, then check/apply the opt-in provider patch. Refuse an
  existing destination. Never install or load modules.
- `tests/test_buffer_provider.py` and hosted C fixtures: compile and execute
  the actual provider implementation with controlled backend outcomes.
- `README.md`: explain the opt-in experiment, exact software-test commands,
  limitations, and the still-missing device-DAX backend.
- A new uniquely named evidence record: commands, input hashes, red/green test
  results, compiler/kernel build identity when applicable, and untested items.

Do not modify the original P1 patch, old evidence, deployed modules, VM images,
firmware, RTL, or unrelated dirty-worktree files. Do not install software or
change device ownership as part of this component.

## Software acceptance

Write failing tests before implementation. Hosted tests must execute the driver
provider's C implementation, not a separate behavioral reimplementation.
Use strict compiler warnings and address/undefined-behavior sanitizers.

Required cases:

1. Both source spans retain their exact bytes through prepare/synchronize.
2. Bounds, overflow, alignment, overlap, unknown backend, owner, generation,
   and generation-wrap failures occur before backend side effects.
3. Failure at every acquire/map/write/synchronize point cleans only owned
   resources in reverse order when pre-reservation cleanup is permitted.
4. Tag failure never exposes a ciphertext-only record as READY.
5. Submission before READY, double submission, premature completion, stale
   completion, and reuse of retired handles are rejected.
6. Post-reservation failure, timeout, and uncertain submission retain both
   source spans and never invoke unmap/release callbacks.
7. Valid completion permits one cleanup; repeated cleanup is harmless.
8. Closing a modeled user handle does not release an active or quarantined
   provider resource. This tests the contract, not actual Linux DAX pinning.
9. Existing native snapshot, accounting, lease, cached-retry, and launcher
   regression tests still pass against the prepared opt-in driver tree.
10. The opt-in patch applies cleanly to the pinned P1 source. Compile matching
    kernel modules if the required build prerequisites are available; report
    build failures separately from hosted test results. Do not install them.

A passing result is labeled `P2_PROVIDER_SOFTWARE_ONLY`. It does not claim
DAX registration, GPU DMA access, TDX shared-memory integration, tamper rejection
on hardware, physical CXL routing, DIRECT placement, or repaired VM stability.

## Next slice and platform gates

The next slice selects and implements a supported device-DAX registration and
GPU mapping path. It must distinguish filesystem DAX from device DAX, verify
page lifetime and invalidation rules on the exact guest kernel, and prove TDX
shared-memory and IOMMU compatibility. Unsupported mappings fail closed; there
is no fallback copy labeled as DIRECT and no physical-address injection path.

Linux documents separate CPU and DMA address spaces and mapping lifetimes in
the [DMA mapping guide](https://docs.kernel.org/core-api/dma-api-howto.html).
Its [PCI peer-to-peer documentation](https://docs.kernel.org/driver-api/pci/p2pdma.html)
also describes routing constraints; that API is not automatic proof that CXL
memory can be consumed by this GPU. The inspected Ubuntu 6.8 source rejects
`FOLL_LONGTERM` on filesystem-DAX VMAs in `mm/gup.c:957`; this must not be
generalized into a blanket verdict about the device-DAX allocation.

No GPU passthrough, test VM launch, CC-mode change, host reboot, FPGA programming,
or live native transfer is authorized by this code-only design.

## Review checklist

- [x] Inspect the current P1 allocation, submission, and quarantine paths.
- [x] Identify scope, alternatives, and unchanged security requirements.
- [x] Specify address separation, backend ownership, lifecycle, and tests.
- [x] Review for placeholders, contradictory recovery rules, and claim scope.
- [ ] User reviews this written design.
- [ ] Write the implementation plan, then execute with test-first checks.
