# CXLTEE TDX VFIO Bring-Up Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build and run a fail-closed launcher that assigns both IA-780I functions to one Intel TDX VM and proves TDX plus guest PCI enumeration.

**Architecture:** A single Bash entry point owns preflight, reversible VFIO binding, disposable-overlay creation, QEMU launch, guest proof, status, and stop. A Python source/fixture regression runs first and injects a temporary sysfs/dev/proc model only through an explicit fixture mode; live mode always uses the real host paths and exact BDFs.

**Tech Stack:** Bash 5, Python 3 `unittest`, sysfs PCI/VFIO, IOMMUFD, QEMU 10 TDX, TDVF, qcow2, SSH

**Spec:** `docs/superpowers/specs/2026-08-30-cxltee-tdx-vfio-bringup-design.md`

## Global Constraints

- Live endpoint functions are exactly `0000:15:00.0` and `0000:15:00.1`, each identifying as `8086:0ddb`.
- Each function must be the only member of its own live IOMMU group; remembered group numbers are never trusted.
- Use `/usr/local/bin/qemu-system-x86_64`, `/usr/local/bin/qemu-img`, `/usr/share/ovmf/OVMF.fd`, and `/root/tdx/guest-tools/image/tdx-guest-ubuntu-24.04-generic.qcow2` after verifying them.
- Default guest resources are 8 vCPUs, 16 GiB RAM, and host SSH port 10022.
- Never modify the base qcow2 image; launch a `/tmp` overlay.
- Do not bind until every read-only preflight check passes.
- On any failed start/proof, stop only the launcher-owned QEMU process, clear both exact `driver_override` values, reprobe both BDFs, and retain the overlay and log.
- Do not unbind the upstream bridge, remove shared modules, or claim IDE, TDISP, TDX Connect, or confidential I/O.

---

### Task 1: Encode the launcher and rollback contract

**Files:**
- Create: `scripts/test_launch_cxl_secured_td.py`
- Test: `scripts/test_launch_cxl_secured_td.py`

**Interfaces:**
- Consumes: the approved design and existing `scripts/bind_cxl_secured_vfio.sh`.
- Produces: regression requirements for `scripts/launch_cxl_secured_td.sh`; fixture mode accepts `CXLTEE_FIXTURE_ROOT` and `CXLTEE_COMMAND_LOG` only when invoked with `--fixture-mode`.

- [ ] **Step 1: Write the failing source-contract test**

Create a `unittest.TestCase` that reads the launcher and requires:

```python
class LauncherSourceTests(unittest.TestCase):
    def test_live_contract_is_exact_and_reversible(self) -> None:
        source = LAUNCHER.read_text()
        for token in (
            "0000:15:00.0", "0000:15:00.1", "0x8086", "0x0ddb",
            "/usr/local/bin/qemu-system-x86_64",
            "/usr/local/bin/qemu-img",
            "/usr/share/ovmf/OVMF.fd",
            "/root/tdx/guest-tools/image/tdx-guest-ubuntu-24.04-generic.qcow2",
            "confidential-guest-support=tdx",
            "iommufd,id=iommufd0",
            "vfio-pci,host=${PF0}",
            "vfio-pci,host=${PF1}",
            "driver_override",
            "/sys/bus/pci/drivers_probe",
        ):
            self.assertIn(token, source)
        self.assertIn("CXLTEE_FIXTURE_ROOT", source)
        self.assertIn("--fixture-mode", source)
        self.assertRegex(source, r"trap\s+['\"]rollback_start")
```

- [ ] **Step 2: Add fixture construction and negative cases**

Build a temporary tree containing `sys/bus/pci/devices/<BDF>`, distinct
`sys/kernel/iommu_groups/<N>/devices` links, fake `vendor`/`device` files,
`proc/cmdline`, and command stubs. Add cases proving that `preflight
--fixture-mode` rejects:

```python
def test_rejects_wrong_endpoint_identity(self):
    self.write_identity(PF1, "0x1234", "0x5678")
    result = self.run_launcher("preflight", "--fixture-mode")
    self.assert_rejected_without_mutation(result, "expected 0x8086:0x0ddb")

def test_rejects_multi_device_iommu_group(self):
    self.add_group_member(PF0, "0000:14:08.0")
    result = self.run_launcher("preflight", "--fixture-mode")
    self.assert_rejected_without_mutation(result, "unexpected IOMMU group member")

def test_rejects_same_iommu_group(self):
    self.move_to_group(PF1, self.group_of(PF0))
    result = self.run_launcher("preflight", "--fixture-mode")
    self.assert_rejected_without_mutation(result, "must use distinct IOMMU groups")

def test_live_mode_rejects_fixture_environment(self):
    result = self.run_launcher("preflight", fixture_environment=True)
    self.assert_rejected_without_mutation(result, "requires --fixture-mode")

def test_stop_refuses_pid_owned_by_another_process(self):
    self.write_foreign_pid()
    result = self.run_launcher("stop", "--fixture-mode")
    self.assert_rejected_without_mutation(result, "PID is not owned by this launcher")
```

Each case must assert the exact diagnostic and a command log with no `modprobe`,
unbind, bind, probe, QEMU, or kill operation.

- [ ] **Step 3: Add the fixture happy-path and rollback case**

The happy-path fixture must assert that commands appear in this order:

```text
modprobe vfio-pci
bind 0000:15:00.0
bind 0000:15:00.1
qemu-img create -f qcow2 -F qcow2 -b BASE_IMAGE OVERLAY
qemu-system-x86_64 -object tdx-guest,id=tdx
ssh root@127.0.0.1 systemd-detect-virt --vm
ssh root@127.0.0.1 lspci -Dnn -d 8086:0ddb
```

The failed-QEMU fixture must assert that both overrides are cleared and both
BDFs are reprobed after the simulated QEMU failure.

- [ ] **Step 4: Run the new test and verify RED**

Run:

```bash
python3 scripts/test_launch_cxl_secured_td.py
```

Expected: `FAIL` because `scripts/launch_cxl_secured_td.sh` does not exist.

- [ ] **Step 5: Commit the failing regression**

```bash
git add scripts/test_launch_cxl_secured_td.py
git commit -m "test: define TDX VFIO launch contract"
```

### Task 2: Implement the fail-closed launcher

**Files:**
- Create: `scripts/launch_cxl_secured_td.sh`
- Modify: `scripts/bind_cxl_secured_vfio.sh`
- Test: `scripts/test_launch_cxl_secured_td.py`

**Interfaces:**
- Consumes: `scripts/bind_cxl_secured_vfio.sh 0000:15:00.0 0000:15:00.1` and Task 1 fixture variables.
- Produces: `scripts/launch_cxl_secured_td.sh {preflight|start|status|stop} [--fixture-mode]`, state directory `/tmp/cxltee-tdx-vfio`, PID file `qemu.pid`, overlay `guest-overlay.qcow2`, and log `qemu.log`.

- [ ] **Step 1: Correct the binding helper defaults and add preflight-before-mutation**

Change the helper defaults and usage text to:

```bash
Default BDFs: 0000:15:00.0 0000:15:00.1
bdfs=(0000:15:00.0 0000:15:00.1)
```

Split validation from mutation: first validate existence, exact identity, a
present IOMMU group, and that every group contains only its requested BDF for
all arguments; only after the full loop succeeds may it load `vfio-pci` or
write `driver_override`.

- [ ] **Step 2: Implement live/fixture path selection**

At launcher start, reject `CXLTEE_FIXTURE_ROOT` or `CXLTEE_COMMAND_LOG` unless
`--fixture-mode` is present. Live mode fixes roots to `/sys`, `/dev`, and
`/proc`; fixture mode derives them from `CXLTEE_FIXTURE_ROOT`. Define exact,
read-only constants:

```bash
PF0=0000:15:00.0
PF1=0000:15:00.1
QEMU=/usr/local/bin/qemu-system-x86_64
QEMU_IMG=/usr/local/bin/qemu-img
TDVF=/usr/share/ovmf/OVMF.fd
BASE_IMAGE=/root/tdx/guest-tools/image/tdx-guest-ubuntu-24.04-generic.qcow2
STATE_DIR=/tmp/cxltee-tdx-vfio
SSH_PORT=${CXLTEE_TD_SSH_PORT:-10022}
VCPUS=${CXLTEE_TD_VCPUS:-8}
MEMORY=${CXLTEE_TD_MEMORY:-16G}
```

- [ ] **Step 3: Implement complete preflight**

`preflight` must verify root, exact endpoint identities, two distinct
single-device groups, `kvm_intel.tdx=1`, TDX initialization in the current
boot log, QEMU `tdx-guest` support, readable TDVF/base image, `/dev/kvm`,
available memory of at least requested RAM plus 4 GiB, free SSH port, and no
valid launcher-owned PID. It prints the resolved BDFs, groups, binaries,
image, memory, and port and ends with:

```text
CXLTEE TDX VFIO preflight: PASS
```

- [ ] **Step 4: Implement overlay, QEMU command, and start rollback**

Create the overlay with:

```bash
"$QEMU_IMG" create -f qcow2 -F qcow2 -b "$BASE_IMAGE" "$OVERLAY"
```

Launch QEMU with the tested TDX baseline plus:

```bash
-object iommufd,id=iommufd0
-device pcie-root-port,id=cxlrp,bus=pcie.0,addr=0x6,multifunction=on
-device vfio-pci,host=${PF0},bus=cxlrp,addr=0x0,multifunction=on,iommufd=iommufd0
-device vfio-pci,host=${PF1},bus=cxlrp,addr=0x0.1,iommufd=iommufd0
```

Install `trap 'rollback_start $?' ERR INT TERM` only after preflight passes.
Rollback validates the recorded PID command line contains the exact QEMU
binary and overlay before signaling it, then clears both overrides and writes
both exact BDFs to `drivers_probe`.

- [ ] **Step 5: Implement conditional guest proof**

Poll QEMU liveness and TCP SSH readiness for at most 180 seconds. Use the
prepared image credentials only through the local command invocation:

```bash
sshpass -p 123456 ssh -p "$SSH_PORT" \
  -o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null \
  -o ConnectTimeout=5 root@127.0.0.1 \
  'systemd-detect-virt --vm; cat /sys/firmware/tdx/tdx_guest 2>/dev/null || true; lspci -Dnn -d 8086:0ddb'
```

Require `systemd-detect-virt --vm` to print `kvm`, require a TDX guest marker
from guest sysfs or guest `dmesg`, and require exactly two `8086:0ddb` lines.
Never print the password in launcher output.

- [ ] **Step 6: Implement safe status and stop**

`status` reports PID ownership, QEMU liveness, overlay/log paths, both host
drivers, both current group IDs, and the SSH port without mutation. `stop`
requires the PID ownership check, sends `TERM`, waits up to 30 seconds, refuses
to use `KILL` automatically, clears only the two overrides, reprobes, and
prints the final host driver state.

- [ ] **Step 7: Run focused tests and verify GREEN**

Run:

```bash
bash -n scripts/bind_cxl_secured_vfio.sh
bash -n scripts/launch_cxl_secured_td.sh
python3 scripts/test_launch_cxl_secured_td.py
```

Expected: syntax checks exit 0 and the Python suite reports `OK`.

- [ ] **Step 8: Commit the implementation**

```bash
git add scripts/bind_cxl_secured_vfio.sh \
        scripts/launch_cxl_secured_td.sh \
        scripts/test_launch_cxl_secured_td.py
git commit -m "feat: launch IA-780I in a TDX VFIO guest"
```

### Task 3: Verify offline and perform the controlled live bring-up

**Files:**
- Verify: `scripts/launch_cxl_secured_td.sh`
- Verify: `scripts/bind_cxl_secured_vfio.sh`
- Produce outside Git: `/tmp/cxltee-tdx-vfio/{guest-overlay.qcow2,qemu.pid,qemu.log,proof.txt}`

**Interfaces:**
- Consumes: Task 2 launcher and the live host/device/image contract.
- Produces: one running TD with both functions assigned, or a rolled-back host plus retained diagnostic artifacts.

- [ ] **Step 1: Run offline verification and patch hygiene**

```bash
bash -n scripts/bind_cxl_secured_vfio.sh
bash -n scripts/launch_cxl_secured_td.sh
python3 scripts/test_launch_cxl_secured_td.py
git diff --check HEAD~1..HEAD
```

Expected: every command exits 0.

- [ ] **Step 2: Run the live read-only preflight**

```bash
scripts/launch_cxl_secured_td.sh preflight
```

Expected: no sysfs writes, no module changes, and final marker `CXLTEE TDX
VFIO preflight: PASS`.

- [ ] **Step 3: Start the TD and bind both functions**

```bash
scripts/launch_cxl_secured_td.sh start
```

Expected: both host BDFs bind to `vfio-pci`, QEMU remains alive, SSH becomes
ready, and the launcher records a successful guest proof.

- [ ] **Step 4: Independently verify host and guest state**

```bash
scripts/launch_cxl_secured_td.sh status
readlink -f /sys/bus/pci/devices/0000:15:00.0/driver
readlink -f /sys/bus/pci/devices/0000:15:00.1/driver
sshpass -p 123456 ssh -p 10022 \
  -o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null \
  root@127.0.0.1 'systemd-detect-virt --vm; dmesg | grep -i tdx; lspci -Dnn -d 8086:0ddb'
```

Expected: both host drivers resolve to `vfio-pci`, guest virtualization is
`kvm` with TDX evidence, and exactly two IA-780I functions enumerate.

- [ ] **Step 5: Check current-boot errors and preserve proof**

```bash
journalctl -k -b --no-pager | grep -iE 'vfio|iommufd|kvm|tdx|15:00.[01]' | tail -300
sed -n '1,260p' /tmp/cxltee-tdx-vfio/qemu.log
sed -n '1,200p' /tmp/cxltee-tdx-vfio/proof.txt
```

If any fatal VFIO/IOMMUFD/KVM/QEMU error appears, run `stop`, report the exact
error, and retain the overlay/log. Otherwise leave the TD running and report
the PID, SSH endpoint, host binding, guest PCI identities, and bounded security
claim.
