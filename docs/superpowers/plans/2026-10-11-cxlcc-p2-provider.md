# CXLCC P2A Buffer Provider Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Implement and software-verify the approved P2A source-buffer contract without changing native crypto, live devices, or the original P1 patch.

**Architecture:** A portable C lifecycle owns two source spans through a trusted callback interface. A native UVM backend supplies ordinary shared DMA allocations and preserves the native unprotected GPU-address attribute. The existing P1 worker uses that lifecycle while retaining admission, IV accounting, generation checks, readback, and reboot-only quarantine.

**Tech Stack:** NVIDIA 595.91.07 at `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`, C, Python unittest, ASan/UBSan, kernel module compilation.

**Spec:** `docs/superpowers/specs/2026-10-10-cxlcc-p2-buffer-provider-design.md`.

## Global constraints

- Worktree: `/home/5iri/ia780i_type2_vortex/.worktrees/cxlcc-p2-provider`.
- Original P1 package was snapshotted without edits in commit `5e780a4`.
- Native development tree: `/tmp/cxlcc-p2a-20261011.wDXReU/driver` prepared with the unchanged P1 script.
- Never install/load modules, query or change GPU mode, launch VMs, reset devices, or modify firmware/RTL.
- Keep original P1 patch and all historical evidence byte-identical.
- The durable distribution artifact is `patches/0002-cxlcc-p2-buffer-provider.patch` layered over P1. Its native diff includes the new C sources, not an unrelated model.
- Preserve P1's RESERVED-stage quarantine even when actual IV reservation fails.
- Keep source-only result labels explicit; no DAX backend or new userspace ioctl.
- New logs use the client date 2026-10-11; captured UTC timestamps may still be 2026-10-10.

## Interface contracts shared by tasks

The provider header uses native portable `NvU64`, `NvU32`, `NvBool`, and `NV_STATUS` types.
It defines distinct offset, DMA-address, and GPU-VA wrappers. GPU VA contains the
native `is_unprotected` attribute; the backend reconstructs only virtual addresses.

`cxlcc_buffer_scope_t` contains a nonzero owner, last issued registration generation,
and active provider pointer. `cxlcc_buffer_view_t` is the captured owner/generation.
`cxlcc_buffer_desc_t` contains backend, owner, expected next generation, and two
spans (backing ID, capacity, offset, length). The provider is embedded in the P1
allocation container; its cookies/addresses/state are private to the trusted driver.

Public lifecycle operations are `cxlcc_buffer_open`, `cxlcc_buffer_reserve`,
`cxlcc_buffer_produce`, `cxlcc_buffer_submit`, `cxlcc_buffer_complete`,
`cxlcc_buffer_abort`, and `cxlcc_buffer_release`. All accept the provider and
captured view except open, which creates the view after validating the descriptor.
Only open acquires mappings. Only produce writes/synchronizes. Submit returns
typed source addresses and enters IN_FLIGHT before the CE call. Complete is
called after successful authenticated readback. Abort poisons/quarantines if
reserved; otherwise it unwinds. Release cannot retire live reserved work.

Callback order is acquire ciphertext, acquire tag, map CPU/GPU ciphertext,
map CPU/GPU tag, write ciphertext/tag, sync ciphertext/tag. Rollback reverses
owned mappings and then backing references. Failed acquisition/mapping callbacks
undo their own partial acquisition; preceding successes remain provider-owned.

## Task 1: Provider lifecycle and hosted fault tests

**Files:** native `kernel-open/nvidia-uvm/uvm_cxlcc_buffer_provider.h` and `.c`;
package `tests/test_buffer_provider.py`, `tests/buffer_provider_cases.c`.

- [ ] Write a runner which asserts the actual provider files exist before compiling them; run it against P1-only source and observe a named missing-provider assertion.
- [ ] Write C behavioral cases before implementation. They use fixed independent byte patterns and an instrumented backend with allocation/map/write/sync failure points.

Required success-path assertions:

```c
assert(cxlcc_buffer_open(&provider, &scope, &desc, &ops, &backend, &view) == NV_OK);
assert(cxlcc_buffer_reserve(&provider, &view) == NV_OK);
assert(cxlcc_buffer_produce(&provider, &view, cipher, tag) == NV_OK);
assert(cxlcc_buffer_submit(&provider, &view, addresses) == NV_OK);
assert(cxlcc_buffer_release(&provider, &view) == NV_ERR_INVALID_STATE);
assert(cxlcc_buffer_complete(&provider, &view) == NV_OK);
assert(cxlcc_buffer_release(&provider, &view) == NV_OK);
assert(cxlcc_buffer_release(&provider, &view) == NV_OK);
```

- [ ] Add table-driven invalid descriptors: zero/wrong lengths, offset/capacity overflow, alignment, overlap, wrong owner/generation/backend, generation wrap, incomplete callback tables, and concurrent open. No backend callback may run for these rejects.
- [ ] Test failure at each acquire/map/write/sync boundary; exact reverse cleanup before reserve, no cleanup after reserve. Invalid tag write/sync never yields READY.
- [ ] Test invalid transitions, stale views after reopen, double submit, premature/stale completion, release during IN_FLIGHT, and abort/close of uncertain work. Quarantine has no normal release path.
- [ ] Implement only the specified lifecycle and run the hosted suite under `-Wall -Wextra -Werror -fsanitize=address,undefined`.

The release guard must enforce the reserved boundary, not just IN_FLIGHT:

```c
if (provider->state == CXLCC_BUFFER_QUARANTINED ||
    (provider->reserved && provider->state != CXLCC_BUFFER_COMPLETE))
    return NV_ERR_INVALID_STATE;
```

- [ ] Generate the additive patch from the P1 source baseline and checkpoint the tested lifecycle plus tests.

Run: `python3 tests/test_buffer_provider.py /tmp/cxlcc-p2a-20261011.wDXReU/driver`.
Expected: missing-provider assertion before implementation; all behavioral cases green afterward.

## Task 2: Native backend and P1 integration

**Files:** native `uvm_cxlcc_buffer_sysmem.h`, `.c`, `uvm_cxlcc_p1.c`,
`nvidia-uvm-sources.Kbuild`; package backend and worker hosted C fixtures.

- [ ] Add failing tests for native backend allocation/map errors, correct unmap/free order, exact ciphertext/tag bytes, and preservation of GPU address protection attributes.
- [ ] Adapt the existing UVM sysmem calls into explicit callbacks. Keep DMA lifetime with `uvm_mem_t`; never synthesize an IOVA from a pointer. The address adapter is:

```c
uvm_gpu_address_t cxlcc_buffer_sysmem_address(cxlcc_gpu_va_t source)
{
    uvm_gpu_address_t address = uvm_gpu_address_virtual(source.value);
    address.is_unprotected = source.is_unprotected;
    return address;
}
```

- [ ] Execute the actual backend with native-boundary shims, not a replacement backend implementation. Derive fixtures from the inspected UVM ownership contracts.
- [ ] Add a hosted worker integration test that exercises the actual `p1_transfer` function with instrumented native/crypto boundaries. Catch premature source release, changed reservation/submission counts, and loss of quarantine on IV failure.
- [ ] Replace only H2D source allocation/write/address access in P1. Keep return buffers and crypto code unchanged. Insert reserve immediately after the existing lease RESERVED transition, submit before CE decrypt, complete after readback comparison, and abort before existing quarantine.
- [ ] Register the provider/backend C files in Kbuild. Regenerate patch 0002 and run provider, backend, worker, and all old native/launcher tests.
- [ ] Commit the integration only after the combined suite is green.

Run: provider runner, existing `tests/test_native_snapshot.py DRIVER`, and
`python3 -m unittest discover -s tests -p test_probe.py -v`.
Expected: all hosted checks pass with no GPU calls; original P1 patch hash unchanged.

## Task 3: Reproducible preparation, compilation, and evidence

**Files:** package `prepare_provider_driver.py`, `tests/test_prepare_provider.py`,
README addition, new evidence record and logs; final patch 0002.

- [ ] Write preparation tests before the script: existing destination rejected without mutation; missing patches rejected before clone; pinned original preparation followed by checked second patch; patch failure propagated with no installation.
- [ ] Implement a fail-closed wrapper which runs the existing P1 preparation script, then `git apply --check` and `git apply` for patch 0002. Check fixed patch paths relative to the script, not cwd. No automatic rollback/deletion of failed evidence.
- [ ] Run preparation in a fresh nonexistent destination and rerun the complete package suite there, proving the distributed patch rather than only the development checkout.
- [ ] Compile `nvidia` and `nvidia-uvm` against available matching installed host headers, recording actual target/compiler. A host build is not deployment or guest compatibility proof. If target guest headers are absent, explicitly record guest build NOT_RUN.
- [ ] Record input/output hashes, red/green results, warning details, package scope, and all untested hardware items. Add README commands without changing old evidence or the original patch.
- [ ] Run fresh-context final code review and fix Important/Critical findings with red-green regressions, then rerun the whole suite and affected build.
- [ ] Leave the reviewed branch/worktree available; no merge/push/device changes without a separate request.

Preparation command after implementation:

```bash
p2_check_parent=$(mktemp -d /tmp/cxlcc-p2-check.XXXXXX)
python3 prepare_provider_driver.py "$p2_check_parent/driver"
python3 tests/test_buffer_provider.py "$p2_check_parent/driver"
python3 tests/test_native_snapshot.py "$p2_check_parent/driver"
python3 -m unittest discover -s tests -p 'test_p*.py' -v
```

Expected: both patches apply at the pinned base, hosted suites green, no runtime
installation. Result label remains `P2_PROVIDER_SOFTWARE_ONLY`.

## Review focus

Check generation/owner ABA, callback partial failures, stale/forged trusted views,
all source/tag lifetime paths, and preservation of `is_unprotected`. Review the
actual UVM allocation semantics: DMA ownership is established at allocation,
so a failed GPU virtual map does not authorize freeing live DMA backing.
Check worker sequencing against the original RESERVED-stage quarantine, unchanged
native IV/accounting, cached retry behavior, and the live module/GPU references.
Hosted boundaries do not prove hardware cache coherence, DMA quiescence, TDX,
GPU CC operation, native tamper rejection, or CXL routing.
