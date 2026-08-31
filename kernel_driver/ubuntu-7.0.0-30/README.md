# Ubuntu 7.0.0-30 CXL Type-2 driver bundle

This directory contains the exact-ABI gate and the Linux 7.0 source bundle
for the CXL Type-2 replacement module set. It is intentionally fail-closed:
the preflight accepts only the running Ubuntu ABI and its matching installed
headers, and the source tests reject provenance drift and unsafe fallbacks.

Run the preflight from the repository root or from this directory:

```sh
./kernel_driver/ubuntu-7.0.0-30/verify-kernel.sh
```

The required inputs are:

* `uname -r` = `7.0.0-30-generic`;
* `/proc/version_signature` = `Ubuntu 7.0.0-30.30-generic 7.0.12`;
* Kbuild tree `/usr/src/linux-headers-7.0.0-30-generic`;
* the actual Kbuild `kernelrelease` target = `7.0.12` (the upstream base
  version from the signature);
* Kbuild's generated `include/config/kernel.release` =
  `7.0.0-30-generic`, matching the running release; and
* `Module.symvers` in that same tree with SHA-256
  `88ec24bc876cce4c2d7947424f964e5b2a76011801288209bd96539647bee4ba`,
  exactly matching the digest recorded in `series.manifest`.

The Ubuntu headers intentionally expose two related values. The actual
Kbuild `kernelrelease` target reports the upstream base version (`7.0.12`),
while the generated `include/config/kernel.release` file reports the Ubuntu
ABI release (`7.0.0-30-generic`). `verify-kernel.sh` queries and reports both;
it does not replace the Kbuild query with an environment override.

The live/fixture boundary is explicit:

* Live mode is the default invocation with no arguments. It reads only
  `uname -r`, `/proc/version_signature`, and the fixed installed tree above.
  It rejects `KERNEL_DRIVER_UNAME_R`, `KERNEL_DRIVER_VERSION_SIGNATURE`, or
  `KERNEL_DRIVER_KBUILD_TREE` if supplied, so a caller cannot redirect live
  evidence or make execution to another tree. The Kbuild query also runs in
  a clean allowlisted environment, so inherited `KBUILD_OUTPUT`, `O`,
  `MAKEFILES`, `MAKEFLAGS`, and similar variables cannot redirect parsing or
  execute caller-controlled make expressions.
* Fixture mode must be explicitly requested as `--fixture-mode` and requires
  all three `KERNEL_DRIVER_*` inputs. It is used only by the focused tests;
  successful fixture runs print `FIXTURE PASS`, never the live `PASS` marker.
  Fixture trees are subject to the same manifest-recorded `Module.symvers`
  digest check as live mode; a merely nonempty fixture is rejected.

Focused tests use environment injection to exercise negative cases without
changing or depending on the live kernel for each case:

```sh
./kernel_driver/ubuntu-7.0.0-30/tests/verify_kernel_cases.sh
```

Run the source/provenance gate separately:

```sh
python3 ./kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
```

Build the persistent exact-ABI module bundle with:

```sh
./kernel_driver/ubuntu-7.0.0-30/build.sh
```

The build always runs the live kernel gate first, authenticates every source
listed in `source.sha256`, and invokes Kbuild through a clean allowlisted
environment with `/usr/bin/gcc-15` and reproducible build metadata. Compilation
uses a locked, cleaned, fixed bundle-local work path so trace/BTF content cannot
retain a randomized staging name. `build.sh` names every external executable by
absolute path and runs toolchain subprocesses in an allowlisted environment, so
an inherited `PATH` cannot substitute build or publication tools. Publication
remains atomic: after all checks pass, `renameat2(RENAME_EXCHANGE)` swaps a
bundle-local candidate with an existing `out/` in one filesystem operation (or
an initial same-filesystem rename creates `out/` when no prior artifact exists).
There is no interval in an update where the published `out/` path is absent.

The deliverables are exactly six `.ko` files under
`out/modules/7.0.0-30-generic/`, plus `out/SHA256SUMS`, `out/Module.symvers`,
the preserved build/check/depmod logs, a normalized `out/dependency/modules.dep`,
and `out/verification.txt`. The dependency checker recreates a disposable
bundle-local depmod tree from those six modules and read-only copies of the
matching installed `cxl_mem` and `cxl_pmem`, compares the fresh result with the
stored dependency manifest, resolves every dependency with an isolated empty
modprobe configuration, and deletes the disposable tree. It reads export CRCs,
export namespaces, import CRCs, and critical parameter defaults from the actual
ELF module bytes; `Module.symvers` is checked against that evidence rather than
trusted as a substitute for it. Recheck an
existing artifact set with:

```sh
./kernel_driver/ubuntu-7.0.0-30/check-modules.sh
```

Immediately before any install or load operation, add the live configuration
gate:

```sh
./kernel_driver/ubuntu-7.0.0-30/check-modules.sh --pre-load
```

That mode evaluates the effective `/etc/modprobe.d` configuration and rejects
options not supported by these exact replacement ELFs. Artifact builds do not
inherit host modprobe options; stale options therefore cannot silently alter
dependency resolution, and they fail explicitly at the pre-load boundary.

Checker mutation and build-contract tests are:

```sh
python3 ./kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py
python3 ./kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py
```

That gate validates the official Ubuntu baseline hashes, required sources and
Kbuild entries, Type-2 safety invariants, and absence of copied 6.18 binaries
or generated files. It also copies `src/drivers/cxl` into a temporary directory,
builds `cxl_core`, `cxl_port`, `cxl_acpi`, `cxl_cache`, `cxl_type2_accel`, and
`dax_cxl` against the exact installed headers, verifies their vermagic,
checks that every stock replacement-module export is unchanged, permits only
the deliberate internal `CXL`-namespace export of `cxl_rwsem`, and compares the
installed `cxl_mem` and `cxl_pmem` modules' imported modversion CRCs against
those replacement exports. Temporary build output is deleted when the test
exits; it is not a Task 3 deliverable.

The default-enabled CXL.mem activation path owns its safety dependencies for
the full active lifetime. It can still be disabled explicitly with
`enable_memdev=0`. It rejects pre-enabled CXL.mem, requires every DVSEC range
inactive immediately before its first component-HDM write, pins the endpoint CXL port,
root, exact synthetic root decoder, and root host, and adds a managed consumer
link to the root-host supplier. HPA topology is revalidated under the existing
CXL region serialization before programming and again immediately before
CXL.mem enable. Programming and rollback hold `cxl_rwsem.region` for write
continuously across topology revalidation and every component-HDM write and
readback. The HDM capability-derived decoder count is fully enumerated;
decoder 0 must match the requested x1 mapping and every decoder above 0 must be
entirely reset (`ctrl`, `base`, `size`, and `skip` all zero) before enable. The
explicit debug fallback is also rejected unless decoder 0 and the HDM global
enable are fully reset, so a failed decoder-0 readback cannot activate a stale
committed range.

The topology and hardware cleanup actions live in one explicit activation
devres group. Every post-pin probe failure releases that group before probe
returns, and the PCI `.remove` callback releases it before the driver core can
drop the managed supplier link. Actions run in reverse activation order: clear
CXL.mem, wait for every DVSEC `MEM_ACTIVE` bit to clear, restore and read back
owned HDM/global state under the region write lock, then release the pinned
topology references. If protocol quiescence or HDM restoration cannot be
proven, the final action reports a critical error and refuses to drop those
explicit references. Because a PCI remove callback cannot reject unbind, this
is a fail-stop reference-retention response rather than a claim that hardware
removal can be vetoed. The source regressions inject the former early reference
drop, generic-only devres unwind, read-lock HDM mutation, decoder-0-only scan,
committed-only extra-decoder check, and unsafe fallback behaviors and require
each mutant to fail.

The six-module replacement set deliberately uses the matching installed
`cxl_mem` and `cxl_pmem` modules as external ABI dependencies. `cxl_mem`
provides the class-memory/topology attachment path, while `cxl_pmem` provides
the optional persistent-memory bridge selected by that path. The source gate
checks every imported symbol shared with the replacement modules against both
installed modules' recorded modversion CRCs. `CXL_TYPE2_ACCEL` therefore has an
explicit `depends on CXL_MEM` Kconfig constraint. The replacement `dax_cxl`
selects device-dax only for volatile regions tagged by `cxl_type2_accel` before
endpoint attach; untagged CXL regions retain Ubuntu's stock KMEM policy.

Environment variables beginning with `KERNEL_DRIVER_` are test seams and are
not needed for normal use. With no overrides, the script reads the live
kernel, `/proc/version_signature`, and the exact installed header tree.

No module from this bundle has been installed, inserted, removed, or reloaded;
the pre-existing boot-safe `cxl_type2_accel` installation was left untouched.
The temporary source check is compile evidence only; it is not evidence of
module insertion, device probe, region creation, or hardware runtime support.

## Clean staging

`stage-7.0-safe.sh` is the root-only deployment boundary. It first validates
the six published module inputs, then creates a unique backup under
`/var/backups`. The backup receives the target initramfs, known legacy
modprobe configurations, any prior `updates/cxltee` installation, the complete
`updates/cxl-tmatmul-devdax-*` generation, and known loose IA-780I/TMM1
modules. Existing backups are never overwritten.

After installing the six CXLTEE modules and the strict configuration, staging
first runs `depmod` so kmod no longer retains paths into the archived legacy
directory. It then runs the artifact checker's `--pre-load` gate against the
resulting effective modprobe configuration and rebuilds only the
`7.0.0-30-generic` initramfs. Staging fails unless all six replacement names
resolve to `updates/cxltee`, both `ia780i_eth` and `type2_common` are
unresolvable, and the rebuilt initramfs has no legacy bundle path or
legacy-only module. The final line prints the unique recovery backup path.

Staging changes the target kernel's module files, modprobe configuration, and
initramfs. It does not load or unload modules, bind a device, program the FPGA,
or reboot. Run it only immediately before the controlled blacklisted isolation
boot described in the bring-up procedure.
