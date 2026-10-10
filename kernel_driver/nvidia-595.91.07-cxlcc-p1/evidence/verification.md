# Verification record — 2026-10-08 UTC

**P1 hardware acceptance: NOT_RUN.** The source experiment compiles and its
hosted regression cases pass. No TD, GPU confidential transfer, FPGA datapath,
CXL source mapping, OFFLOAD, or DIRECT result is established by this record.

## Source identity and isolation

- Parent checkout: branch `cxltee`, commit
  `431eafbe6bf4a74a4014393971272096e70f5833`.
- Handoff base: remote branch `cxl-tee`, commit
  `9cbdb2c0d7b68014b9808c7dee638f3e86c8250f` (a distinct branch).
- NVIDIA release: `595.91.07`, commit
  `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`.
- Patch SHA-256:
  `968aff343d5987920d3f936cbad30acc10917d694cc4715959bdcb82f7a2863c`.
- Existing parent-tree changes were preserved. Its tracked-change count stayed
  at 165; the new P1 directory is the sole additional untracked top-level entry
  reported by Git (79 to 80 entries). Nothing was committed or installed.
- `prepare_driver.py` successfully cloned the pinned release and applied the
  patch into a new checkout. A second invocation on an existing destination
  rejected it with exit 2, without overwriting it.
- `git diff --check` passed in both patched driver checkouts. A parent-wide
  check also exposed pre-existing whitespace in generated firmware/RTL outputs;
  those files were not changed to make a global check pass.

The original downloadable handoff package remains unavailable. Its 52 tests,
C-header smoke test, and 41-entry matrix were not rerun or reconstructed.

## Regression results

Run in this directory's parent:

```bash
python3 tests/test_native_snapshot.py /tmp/cxlcc-p1-reproduce.DGKQH2/driver
python3 -m unittest discover -s tests -p test_probe.py -v
python3 -m py_compile prepare_driver.py p1_probe.py
```

All returned 0. [regression.log](regression.log) contains the captured output:
16 native snapshot, 8 lease, and 4 ioctl C cases under ASan/UBSan, plus 5 Python
launcher tests. See the README for the substituted cryptography/platform/kernel
boundaries. The complete UVM worker is compiled, not executed by these suites.

An independent source review found a cached-result routing defect: the ordinary
UVM fatal-status gate bypassed replay and could leave caller-supplied output
fields unchanged. A dedicated route now clears outputs and permits gated cached
replay before rejecting new work on fatal status. Four regression cases were
added. Follow-up review independently reran the C suites and reported no further
concrete defect; this is not a hardware or security certification.

## Module build results

Both builds targeted `NV_KERNEL_MODULES='nvidia nvidia-uvm'` and exited 0.
Neither module pair was installed or loaded.

| Build | Outcome | Evidence |
| --- | --- | --- |
| Default kernel headers | Compiles; vermagic `6.18.0-rc5+` does **not** match the running `6.18.0-rc5` | [Final incremental log](build-kernel6-final.log) |
| Kernel `7.0.0-30-generic`, default flags | Links, but 11,096 objtool naked-return diagnostics; not a clean build | [Initial diagnostics](build-kernel7-default-diagnostics.log) |
| Kernel `7.0.0-30-generic`, fresh RM output with return-thunk flag | Links with matching vermagic and no objtool diagnostics | [Rebuild log](build-kernel7-rethunk.log) |

The successful kernel-7 rebuild used:

```bash
make -j8 modules NV_KERNEL_MODULES='nvidia nvidia-uvm' \
    KERNEL_UNAME=7.0.0-30-generic \
    OUTPUTDIR=_out/Linux_x86_64_rethunk \
    EXTRA_CFLAGS=-mfunction-return=thunk-extern
```

It rebuilt OS-agnostic objects into a new directory and relinked the kernel
module; unchanged kernel-interface objects came from the preceding full build.
Six unchanged DisplayPort C++ warnings appear in the rebuild. The initial full
build also had 13 warnings in unchanged `nv-imp.c`/`nv-vm.c`; they are included
in the diagnostic excerpt. There were no compiler errors. Disassembly confirms
the new RM primitive uses `__x86_return_thunk`; `Module.symvers` includes
`nvUvmInterfaceCxlccPrepareH2d`. Matching vermagic is not a successful module load
or proof that the intended TD guest uses this kernel.

Build artifacts remain in temporary source trees; their location is not durable
storage. The source patch, tests, and final logs are retained here for rebuilding.

| Artifact | SHA-256 |
| --- | --- |
| `/tmp/cxlcc-p1-595.91.07.gSD3Em/driver/kernel-open/nvidia.ko` | `19bc2bd75659f702d48469a32db5f539137a056ebf61d107df189c94e50017ab` |
| `/tmp/cxlcc-p1-595.91.07.gSD3Em/driver/kernel-open/nvidia-uvm.ko` | `6f0bf737d257f580ce767ef1fd981dba84f7dd76c29c9ab46dc48d38799f5b9a` |
| `/tmp/cxlcc-p1-reproduce.DGKQH2/driver/kernel-open/nvidia.ko` | `4ed63d3201e7e55fba16d8b174ff1f9ff75fce0b6630474898e1f213ba4718d8` |
| `/tmp/cxlcc-p1-reproduce.DGKQH2/driver/kernel-open/nvidia-uvm.ko` | `05a46b68f6c831bef31808eff4b0ef9799c9ccd65fc865eaedf6e995a74fe654` |

## Live admission remains blocked

The read-only launcher returned exit 2 and [platform.json](platform.json):

- NVIDIA RTX PRO 6000 Blackwell Server Edition, driver `595.91.07`;
  GPU UUID `GPU-f07ea2df-1b6f-9a02-b534-5090abf3c174`.
- GPU CC is **OFF**, readiness is **Not Ready**, and execution is outside a TD.
- UVM built-in tests are disabled; the P1 opt-in parameter is absent.
- Running kernel `6.18.0-rc5` has no `CONFIG_INTEL_TDX_HOST` support.
- An installed `7.0.0-30-generic` image has `CONFIG_INTEL_TDX_HOST=y` and
  `CONFIG_KVM_INTEL_TDX=y`. This does not establish BIOS/SEAM readiness or TD
  launch. Historical firmware failures were not treated as current evidence.

No `--run` invocation, GPU reset, CC transition, module replacement, VM launch,
bootloader change, reboot, FPGA programming, or key provisioning was performed.
Live continuation requires a qualified isolated TD/GPU-CC test environment and
an operator-approved maintenance window. Negative tests intentionally retain
uncertain DMA mappings and require reboot; see the README before any live run.
