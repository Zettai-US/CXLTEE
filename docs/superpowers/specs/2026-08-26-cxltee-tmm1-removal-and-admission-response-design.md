# CXLTEE TMM1 Removal and Admission Response Design

## Goal

Keep the IA-780I CXLTEE endpoint limited to its CXL.mem and secure-session responsibilities. The driver bundle must not contain or expose TMM1 identity handling, CSR devices, command engines, or ioctls. Before a secure session is admitted, CXL reads must complete locally with zero data and an AXI `OKAY` response, while denied writes continue to return `DECERR`.

## Scope

This change applies only to `kernel_driver/ubuntu-7.0.0-30` and the CXLTEE AXI admission gate in this checkout. It does not modify `/root/ternary_matmul` or any separately maintained TMM1 driver.

The existing `cxl_type2_accel` module remains the CXLTEE Type-2 CXL.mem endpoint driver. Removing TMM1 does not mean deleting this module or disabling its explicitly requested CXL.mem setup.

## Driver Design

`src/drivers/cxl/cxl_type2_accel.c` already contains no TMM1 identity probe, CSR miscdevice, command engine, ioctl, or `pci_set_master()` call. The change therefore removes stale bundle residue rather than altering the working CXL.mem probe:

- Remove stale TMM1 source entries and TMM1-specific rationale from the source manifest.
- Replace TMM1-specific unsupported-option test data with a generic unsupported option so preload validation remains covered without implying TMM1 support.
- Keep `stage-7.0-safe.sh` migration of `/etc/modprobe.d/cxl-type2-tmatmul.conf`. Moving this obsolete host configuration out of the active modprobe path is removal hygiene, not TMM1 functionality; deleting that migration could make the TMM1-free module fail to load because of an unknown legacy parameter.
- Strengthen the source-bundle regression to prove the compiled driver source has no TMM1 identity, CSR-device, ioctl, miscdevice, or bus-master implementation.

The existing fail-closed probe boundary remains unchanged: VFs and non-PF0 functions return `-ENODEV`, and a probe with both `enable_memdev=0` and `enable_cache=0` returns before `pcim_enable_device()`.

## RTL Design

The admission gate continues to block every denied transaction from reaching downstream memory. For a denied read, it synthesizes the requested burst locally using the original AXI ID, zero data, correct beat count, and `RRESP=OKAY`. For a denied write, it consumes the burst locally and returns `BRESP=DECERR`.

Only the denied-read response code changes. Admitted reads and writes remain transparent pass-through transactions, and denied requests never assert downstream `m_arvalid` or `m_awvalid`.

## Error and Safety Behavior

- Pre-session reads are deterministic and non-fatal to the host: zero-filled `OKAY` bursts.
- Pre-session writes remain explicit errors: `DECERR`.
- Stale TMM1 modprobe options are archived during staging before the TMM1-free module is installed.
- No live module loading, device binding, PCI configuration, FPGA programming, or reboot is part of this source change.

## Verification

Verification proceeds regression-first:

1. Run a source-bundle test that fails on the current stale TMM1 manifest/test residue.
2. Remove the residue and rerun the focused source and preload-checker tests.
3. Reproduce the existing admission-gate failure for a denied pre-session read expecting zero-filled `OKAY`.
4. Change only the denied-read AXI response and rerun the focused RTL simulation.
5. Run the broader driver bundle test suite and CXLTEE RTL security tests that are available without live hardware.

Passing source/build/simulation tests prove the offline contracts only. They do not prove safe live hardware activation.
