# P1 native software-producer experiment

This directory implements the first software-producer experiment from the
TDX/CXL/GPU handoff. It contains a patch against NVIDIA 595.91.07, a fail-closed
test launcher, and source-level regression tests. **The bounded positive live
experiment passed on October 10:** one verified 4096-byte H2D record, one IV
reservation/submission, an identical cached retry, and clean runner exit in a
TDX guest with GPU CC on. See [the positive result](evidence/2026-10-10-single-gpu-positive-pass.md).
This proves native-format compatibility on ordinary shared DMA memory, not
tamper rejection, FPGA/CXL integration, or production delegation.

**Latest stability qualification: FAILED.** The recovered P1 guest stalled
again, and a fresh ordinary-CUDA control also developed an RCU stall without
invoking the P1 ioctl. Its ten 4096-byte roundtrips passed, followed by 50 clean
health samples; SSH failed at the probe starting 3111 seconds into the planned
3600-second observation. This is not a one-hour pass. Tamper tests were not run.
The control used the same installed patched driver, so it does not exonerate
the whole patch or establish a root cause. Testing is stopped; the host was
observed to have rebooted independently of this run, and no test TD remained.
See [the stability evidence](evidence/2026-10-10-stability-baseline-failure.json).

**Historical recovery at 13:14 UTC: ten fresh positive transfers and twenty cached retries
passed in a fresh TD.** Driver identity and GPU admission were reverified;
post-test health was clean and CC remained ON/Ready. Only the stalled test TD
was stopped; the host was not rebooted, and its old disk/logs were preserved.
This restores testing but does not fix or qualify the earlier long-running
stall. See [the repeat-test evidence](evidence/2026-10-10-recovery-repeat-pass.json).

**Historical follow-up at 13:08 UTC: further live testing was blocked.** The same TD
timed out during SSH banner exchange while QEMU remained running. Its serial
log recorded repeated CPU lockups and RCU stalls, beginning about 42 minutes
after boot. The cause is not established. No new P1 transfer, tamper test, or
reset was issued at that checkpoint; the earlier positive result was preserved,
but guest health and GPU readiness could not be reconfirmed. See the
[follow-up evidence](evidence/2026-10-10-followup-guest-stall.json).

The original live attempt
failed at an unsupported rotation prerequisite. The Blackwell correction below
has passed source tests and a matching guest build; its live result is recorded
in [the October 10 evidence](evidence/2026-10-10-blackwell-accounting.md):
**UNQUALIFIED_FAILURE**, one data-IV reservation, no CE data submission.
The original handoff ZIP and its byte-level protocol/52 tests were not available;
this directory does not recreate or claim to validate that package.

The previous fresh-TD retry loaded the diagnostic driver and
passed GPU admission. P1 returned **UNQUALIFIED_FAILURE**, one IV
reservation and zero CE data submissions, now with `wrapper:stack`. The native
build does not use an alternate RM stack, so NULL is valid; our unconditional
stack check incorrectly rejects it. Hosted tests encoded that same assumption.
That failure is preserved in the
[live diagnostic result](/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC/retry1/result.json).
The capability-aware correction is now implemented, regression-tested, reviewed,
and installed as signed modules in a fresh TD. The initial October 10 recovery
was blocked by CC being off; that historical result remains in
[the alternate-stack recovery checkpoint](evidence/2026-10-10-altstack-recovery.md).
Authorized CC restoration and a fresh TD subsequently passed GPU admission.
The subsequent P1 attempt returned **UNQUALIFIED_FAILURE**, one IV reservation and
zero CE data submissions, with `rm:platform`. On Blackwell, NVIDIA sets an
internal NVLE flag even for a single CC-enabled GPU; the old project predicate
rejected that flag unconditionally, unlike the native count-aware capability
report. The count-aware correction now passes 207 hosted C case executions and
five launcher tests, including a new regression that fails against the old
helper. Signed deployment and a fresh live retry now passed. The failed lease
was never reused; the successful transfer's exact retry used its cached result.
See [the historical platform-rejection checkpoint](evidence/2026-10-10-cc-restored-platform-rejection.md).
The earlier VFIO launch failure remains preserved in
[the diagnostic checkpoint](evidence/2026-10-10-snapshot-diagnostics.md).
Earlier evidence is recorded in [evidence/verification.md](evidence/verification.md).

The source is pinned to NVIDIA's annotated `595.91.07` tag, which resolves to
commit `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`. The handoff's CXLTEE base
`9cbdb2c0d7b68014b9808c7dee638f3e86c8250f` exists on remote branch `cxl-tee`.
The surrounding working checkout uses the distinct `cxltee` branch; no existing
firmware, RTL, driver bundle, or generated hardware output is changed here.

## P2A source-buffer provider (software-only)

The optional second patch introduces a typed, single-registration source-buffer
provider and an ordinary shared-DMA UVM backend. P1 now uses it for ciphertext
and tag ownership, CPU/GPU mappings, write ordering, completion, and quarantine.
It preserves native GPU virtual-address protection attributes and keeps both
allocations alive after any uncertain reserved operation. This does not add a
DAX/CXL backend, change the native crypto/key schedule, or expose a new ioctl.

Prepare in a **new, nonexistent destination** (the original P1 preparer and
patch remain unchanged):

```bash
python3 prepare_provider_driver.py /path/to/new-p2-driver
python3 tests/test_buffer_provider.py /path/to/new-p2-driver
python3 tests/test_native_snapshot.py /path/to/new-p2-driver
python3 -m unittest discover -s tests -p 'test_p*.py' -v
```

The provider suite compiles the actual production lifecycle/backend and P1
worker with instrumented native boundaries, using ASan/UBSan. It is not a GPU
emulator. See [P2A evidence](evidence/2026-10-11-p2-provider.md) for build identity,
test counts, preserved failed attempts, and outstanding hardware gates. The
result label is `P2_PROVIDER_SOFTWARE_ONLY`; prior P1 live passes do not qualify
this new patch. Do not deploy it as a production confidential-computing service.

## Implemented P1 path

1. The opt-in, privileged UVM test accepts one GPU UUID, a monotonic nonzero
   request ID, and an optional explicit fault type. It requires built-in tests,
   `uvm_cxlcc_p1_enable=1`, a TDX guest, and native confidential computing.
   RM additionally requires exactly one attached HCC-capable GPU, excludes
   APM, DevTools, and protected PCIe, and requires CC enabled.
2. It allocates a private random 4096-byte test payload, private Linux AES-GCM
   state, a protected GPU destination, and ordinary shared DMA ciphertext/tag
   buffers. No plaintext or key is placed in a shared allocation.
3. UVM reserves its normal CPU-to-GPU channel. The native reservation semaphore
   and push ownership exclude concurrent channel use/rekey; no pool spinlock
   remains held while software encryption runs.
4. `nvUvmInterfaceCslIncrementIv` reserves exactly one native H2D data IV. The
   new RM primitive consumes that IV's freshness flag, charges
   `ccslLogEncryption` once **when native pool key rotation is enabled**, and snapshots **only** `keyOut` and the effective
   nonce (`reserved_iv XOR native_mask`) into TD-private kernel buffers. It
   accepts only the latest channel IV and a 4096-byte record. UVM's non-notifier
   rotation byte count is also updated once when applicable.
5. A separate Linux `gcm(aes)` producer uses that snapshot and **empty AAD**, as
   used by this pinned release's `nvGpuOpsCcslEncryptWithIv` UVM path. The record
   is copied to shared DMA allocations only after encryption finishes and its
   captured key generation still matches. The existing CE decrypt operation
   consumes those allocations.
6. A native GPU-side tracker dependency orders an ordinary confidential D2H
   readback. The TD verifies its native authentication tag and compares all
   4096 bytes with the private random expectation. The test returns status and
   accounting only; it does not publish a GPU buffer to an application.
7. An exact request retry returns the private cached result without generating
   another IV or GPU operation. Conflicting reuse poisons this test scope.

This is an experimental driver extension, not an upstream API or the complete
`cxlcc_*` service API. No GPU handshake, GPU key schedule, storage format, or
CXL physical-address translation is introduced.

### Blackwell bounded compatibility profile

This P1 profile has exactly one statically assigned GPU and permits no GPU
hotplug or reconfiguration during the run. The RM check uses the attached
count, not an initialized-GPU traversal; it takes no global RM locks under
CSL. It does not serialize topology changes and is not general dynamic-topology
admission. Blackwell's internal NVLE flag is not itself evidence of multiple
GPUs. Any topology change invalidates the experiment.

NVIDIA 595.91.07 explicitly disables kernel-key rotation for its Blackwell
path, including GB202. Its ordinary UVM CPU encryption remains usable and
conditions rotation accounting on the live pool capability. The P1 helper now
uses the same capability-derived behavior; it does not force-enable rotation.
Native IV increment, freshness, channel ownership, generation checks, CC
admission, and quarantine are unchanged. The internal accounting flag is not a
userspace option. With rotation disabled, the native rotation counters remain
unchanged while the P1 lease still records its one reservation/submission.

A successful result on this profile establishes only bounded external-producer
ciphertext compatibility. Automatic kernel rekey is not qualified. The original
handoff's production accounting/rekey release gates remain open.

## Failure lifetime

After reservation, an uncertain or failed operation poisons the test scope and
sets UVM's global fatal state. Shared ciphertext/tag mappings, the GPU
destination, native tracker, a GPU reference, and a module reference remain in
quarantine. Private payloads, snapshot keys/nonces, and software crypto state
are cleared/freed. The experiment deliberately requires **reboot** to release
that quarantine; it does not assume a status error stopped DMA or attempt
automatic device reset/recovery. A negative test can therefore make the GPU
unusable until reboot.

The dedicated ioctl route allows a cached result to be retrieved on the same
initialized UVM FD even after native fatal status. It clears caller-supplied
output fields and applies the native fatal gate before any new GPU work. A
failed `copy_to_user` does not erase the private result. The runner stops after
an uncertain result and issues no additional CUDA cleanup commands.

The explicit completion polling phase has a 10-second bound. Native channel
reservation and indirect submission still use NVIDIA's existing internal wait
behavior; this patch does not claim end-to-end bounded firmware recovery.

## Reproduce source tests and compilation

Run from this directory. Use a **new, nonexistent** destination:

```bash
python3 prepare_driver.py /tmp/cxlcc-p1-driver
python3 tests/test_native_snapshot.py /tmp/cxlcc-p1-driver
python3 -m unittest discover -s tests -p test_probe.py -v
make -C /tmp/cxlcc-p1-driver -j8 modules \
    NV_KERNEL_MODULES='nvidia nvidia-uvm' KERNEL_UNAME=7.0.0-30-generic \
    OUTPUTDIR=_out/Linux_x86_64_rethunk \
    EXTRA_CFLAGS=-mfunction-return=thunk-extern
```

Build against the actual intended TD guest kernel before deployment; a host
module build is only compilation evidence. Verify `modinfo -F vermagic` and
release compatibility with that guest. Do not force-load a mismatched module.
The preparation script checks the exact upstream commit before applying the
patch and refuses to overwrite an existing directory. It never installs or
loads anything. No extra distribution compatibility patch is required for the
source checks; any actual kernel build result is recorded in `evidence/`.

The displayed build command is specific to the observed x86-64 GCC/kernel-7
configuration with `CONFIG_MITIGATION_RETHUNK=y`. Upstream's OS-agnostic RM
makefile does not add the return-thunk flag. A default build linked but emitted
11,096 objtool diagnostics; rebuilding the RM in a **fresh output directory**
with the extra flag removed all objtool diagnostics. That incremental rebuild
emitted six upstream DisplayPort C++ warnings; the original full compile also
emitted 13 warnings in unchanged `nv-imp.c` and `nv-vm.c`. This is compilation
evidence, not mitigation or deployment qualification. Changing only
`EXTRA_CFLAGS` in an already-built
RM directory is insufficient: its make rules do not track command changes.

Both `nvidia.ko` and `nvidia-uvm.ko` are needed because this patch adds an RM/UVM
interface; a stock RM module cannot supply it. The original October 8 checks
did not install modules; subsequent development deployment is separately logged.
The separate default-kernel build produced `6.18.0-rc5+` vermagic, which differs
from the running `6.18.0-rc5`; those artifacts must not be loaded there.

The hosted C suites run with ASan/UBSan:

- 20 native-snapshot cases use the pinned release's actual CSL context layout,
  IV increment/freshness, message-pool, and accounting functions. The real
  platform predicate runs against synthetic manager inputs and the native
  capability structure. An OpenSSL adapter substitutes for libspdm's
  AES-GCM call, so the comparison checks native nonce/key/AAD semantics, not two
  independent AES implementations or GPU interoperability.
- 8 single-lease cases execute the same ledger header compiled into UVM.
- 18 UVM reservation cases execute the actual helper together with the real
  CSL and RM snapshot functions, using synthetic kernel/platform boundaries.
  They cover nonrotating and both rotating accounting modes, admission failures,
  IV exhaustion, RM failures, and post-reservation accounting failure.
- 4 ioctl cases execute the actual dedicated router with synthetic user-copy,
  FD, and handler boundaries, including fatal-state result retrieval and
  clearing a forged success flag on rejection.
- 72 real-platform RM/UVM case executions cover singleton Blackwell NVLE on/off,
  zero/multiple attached GPUs, forbidden capabilities, output clearing,
  freshness, and post-reservation failures in rotating/nonrotating profiles.
- 24/25/18/18 diagnostic case executions cover TDX on/off and native alternate
  stacks on/off, including optional-NULL success and required-NULL rejection.
  Together with the other C suites these total 207 case executions, not 207
  distinct behaviors. The old wrapper fails the optional-NULL regression.
- 5 Python tests check launcher admission and its 48-byte test-ioctl ABI.

The complete kernel worker, private-memory placement, live nonce/accounting
effects, reset behavior, and GPU tamper rejection still need hardware tests.

## Read-only inventory and later live invocation

```bash
python3 p1_probe.py
```

Default invocation queries the existing stack and reports `BLOCKED` (exit 2)
or `READY_TO_ATTEMPT`, always with `hardware_test: NOT_RUN`. In the historical
October 8 inventory, on the observed
host, CC is OFF, the process is outside a TD, built-in UVM tests are disabled,
and the patched module is not loaded. The running `6.18.0-rc5` kernel has TDX
host support disabled. An installed `7.0.0-30-generic` image has both
`CONFIG_INTEL_TDX_HOST=y` and `CONFIG_KVM_INTEL_TDX=y`; that does not establish
BIOS/SEAM readiness or a functioning TD. No boot setting was changed during that
source-only check. This historical inventory does not describe the later TD
used for the live experiments.

Only after an operator has qualified a real TD, GPU attestation/admission,
exclusive GPU ownership, matching guest driver/GSP/user libraries, native CC
baseline copies, and the patched test driver should the following be run
**inside the TD**:

```bash
python3 p1_probe.py --run --request-id 1 --repeat 2
```

The intended test driver must have both `uvm_enable_builtin_tests=1` and
`uvm_cxlcc_p1_enable=1`. These test entry points are unsuitable for a production
driver. The launcher does not configure these parameters, enable CC, reset a
GPU, or relax the IOMMU. It establishes a CUDA primary context and a small
managed allocation solely to register the GPU with UVM; payload creation and
checking happen in the private kernel worker.

Each positive result must report `verified=1`, one data-IV reservation, and
one H2D data submission. Repeating the exact ID must return an identical
record. Counts concern the H2D **data** operation, not native command-launch,
semaphore, or readback cryptographic records. Request IDs must increase for
new experiments during a driver lifetime.

On a disposable qualified test system, `--fault ciphertext`, `--fault tag`, or
`--fault nonce` may be combined with `--run --allow-device-fault`. Run each
negative case from fresh native state. The launcher labels a failure
`UNQUALIFIED_FAILURE`: an error alone is not proof of tamper rejection. Inspect
native GPU error evidence and ensure no verified result was returned. Reboot
after quarantine; never guess a counter or retry through a baseline fallback.

## Remaining release gates

P1 remains open until live accepted/rejected CE transfers, native accounting,
ordering, key custody, and teardown have been independently qualified. This
test's authenticated D2H readback is an explicit P1 verification mechanism;
the handoff's P5 GPU-private HMAC receipt is **not implemented** here.

P2 CXL-backed DMA mapping and DIRECT evidence, FPGA enrollment/firewall/SPDM,
record authentication quarantine, storage catalog/grants, production leases,
reset/rekey recovery, and the complete 41-entry acceptance matrix remain open.
There is no FPGA OFFLOAD or DIRECT result from these software-producer checks.
