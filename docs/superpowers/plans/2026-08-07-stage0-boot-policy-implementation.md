# Stage 0 and Hardware Boot Policy Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Replace the silently truncated monolithic boot stub with a strictly bounded 4 KiB Stage 0 and add a reset-default, fail-closed RTL boot-policy controller that remains the sole authority for control- and bulk-data admission.

**Architecture:** Stage 0 becomes a static, relocation-free reset shim that checks the reset security state and performs one fixed jump to bitstream-bound Stage 1. A standalone RTL control plane combines frozen boot-policy CSRs with a state machine whose bulk-data grant is combinationally dependent on verified runtime state, locked IOPMP policy, attestation, keys, and session readiness. This plan deliberately stops before Stage 1 manifest verification; that is the next independent implementation plan.

**Tech Stack:** RV64IMAC freestanding C/assembly, GNU RISC-V binutils, Python 3 build validation, SystemVerilog, Verilator 5.028, Bash, Git.

---

## Scope and proof boundary

This plan proves four things:

1. an oversized or dynamically linked Stage 0 cannot produce a ROM image;
2. Stage 0 contains only reset, fail-stop, policy-state validation, and fixed Stage 1 handoff;
3. invalid boot-policy transitions fail closed and `bulk_data_enable` cannot assert without every required hardware input;
4. the Rocket MMIO contract exposes read-only state/status and write-only commands at frozen offsets.

It does not prove Runtime Firmware authenticity, real Agilex SDM authentication,
PMP/IOPMP policy correctness, CXL HDM routing, or NVIDIA GPU interoperability.

## Frozen files and responsibilities

| File | Responsibility |
| --- | --- |
| `firmware/stage0/start.S` | stackless reset vector and trap-to-fail-stop |
| `firmware/stage0/main.c` | reset-policy check and fixed Stage 1 handoff |
| `firmware/stage0/platform.h` | frozen Stage 1 and boot-policy MMIO constants |
| `firmware/stage0/link.ld` | 4 KiB ROM-only layout and linker assertion |
| `firmware/tools/check_stage0_elf.py` | reject forbidden sections, relocations, writable load segments, executable stack, and overflow |
| `hardware_test_design/common/rv64/secure_boot_policy.sv` | fail-closed security-state machine and admission outputs |
| `hardware_test_design/common/rv64/secure_boot_mmio.sv` | frozen CSR decoder and command pulse generation |
| `hardware_test_design/common/rv64/secure_boot_control.sv` | composition of MMIO and policy modules |
| `hardware_test_design/common/rv64/tb/tb_secure_boot_control.sv` | end-to-end CSR/state/admission regression |

### Task 1: Add a Stage 0 ELF policy checker

**Files:**
- Create: `firmware/tools/check_stage0_elf.py`
- Create: `firmware/tests/test_stage0_layout.sh`
- Test: `firmware/boot_stub.elf`

- [ ] **Step 1: Write the failing regression**

Create `firmware/tests/test_stage0_layout.sh`:

```bash
#!/usr/bin/env bash
set -euo pipefail

firmware_dir="$(cd "$(dirname "$0")/.." && pwd)"
checker="$firmware_dir/tools/check_stage0_elf.py"

if "$checker" "$firmware_dir/boot_stub.elf" 0x80000000 0x80001000; then
    echo "FAIL: legacy boot_stub.elf unexpectedly satisfied Stage 0 policy" >&2
    exit 1
fi

echo "PASS: legacy dynamically linked/truncated image is rejected"
```

- [ ] **Step 2: Run it and confirm the checker is missing**

Run:

```bash
bash firmware/tests/test_stage0_layout.sh
```

Expected: non-zero exit with `check_stage0_elf.py: No such file or directory`.

- [ ] **Step 3: Implement the checker**

Create executable `firmware/tools/check_stage0_elf.py`:

```python
#!/usr/bin/env python3
import re
import subprocess
import sys

FORBIDDEN = {
    ".interp", ".dynamic", ".dynsym", ".dynstr", ".gnu.hash",
    ".got", ".got.plt", ".plt", ".plt.got",
}


def tool(*args: str) -> str:
    return subprocess.run(args, check=True, text=True,
                          stdout=subprocess.PIPE).stdout


def fail(errors: list[str]) -> int:
    for error in errors:
        print(f"stage0-policy: {error}", file=sys.stderr)
    return 1


def main() -> int:
    if len(sys.argv) != 4:
        print("usage: check_stage0_elf.py ELF ORIGIN LIMIT", file=sys.stderr)
        return 2

    elf = sys.argv[1]
    origin = int(sys.argv[2], 0)
    limit = int(sys.argv[3], 0)
    errors: list[str] = []

    sections = tool("riscv64-linux-gnu-readelf", "-SW", elf)
    allocated_end = origin
    section_re = re.compile(
        r"\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-fA-F]+)\s+"
        r"[0-9a-fA-F]+\s+([0-9a-fA-F]+)\s+\S+\s+([A-Z]*)"
    )
    for line in sections.splitlines():
        match = section_re.search(line)
        if not match:
            continue
        name, addr_text, size_text, flags = match.groups()
        addr = int(addr_text, 16)
        size = int(size_text, 16)
        if name in FORBIDDEN or name.startswith((".rel.", ".rela.")):
            errors.append(f"forbidden section {name}")
        if "A" in flags and size:
            if addr < origin or addr + size > limit:
                errors.append(
                    f"allocated section {name} spans 0x{addr:x}..0x{addr + size:x}"
                )
            if "W" in flags:
                errors.append(f"writable allocated section {name}")
            allocated_end = max(allocated_end, addr + size)

    relocations = tool("riscv64-linux-gnu-readelf", "-rW", elf)
    if "There are no relocations in this file" not in relocations:
        errors.append("ELF contains relocations")

    program = tool("riscv64-linux-gnu-readelf", "-lW", elf)
    if re.search(r"GNU_STACK\s+\S+\s+\S+\s+\S+\s+\S+\s+\S+\s+RWE", program):
        errors.append("ELF requests an executable stack")
    if allocated_end > limit:
        errors.append(f"ROM end 0x{allocated_end:x} exceeds 0x{limit:x}")

    if errors:
        return fail(errors)
    print(f"stage0-policy: PASS ({allocated_end - origin} bytes allocated)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
```

Run `chmod +x firmware/tools/check_stage0_elf.py firmware/tests/test_stage0_layout.sh`.

- [ ] **Step 4: Verify the legacy image is rejected for the intended reasons**

Run:

```bash
bash firmware/tests/test_stage0_layout.sh
```

Expected: PASS from the wrapper and checker diagnostics naming `.interp`,
`.dynamic`, `.got`, relocations, or an allocated section beyond `0x80001000`.

- [ ] **Step 5: Commit the checker regression**

```bash
git add firmware/tools/check_stage0_elf.py firmware/tests/test_stage0_layout.sh
git commit -m "test: reject unsafe stage0 ELF layouts"
```

### Task 2: Build the minimal, strictly bounded Stage 0

**Files:**
- Create: `firmware/stage0/start.S`
- Create: `firmware/stage0/main.c`
- Create: `firmware/stage0/platform.h`
- Create: `firmware/stage0/link.ld`
- Modify: `firmware/Makefile`
- Modify: `firmware/tests/test_stage0_layout.sh`

- [ ] **Step 1: Extend the test to require a valid image and exact ROM size**

Append before the final PASS in `test_stage0_layout.sh`:

```bash
make -C "$firmware_dir" stage0
"$checker" "$firmware_dir/stage0.elf" 0x80000000 0x80001000

test "$(wc -c < "$firmware_dir/stage0.bin")" -eq 4096
if riscv64-linux-gnu-nm "$firmware_dir/stage0.elf" |
   grep -Eq 'hmac|sha256|INSTALL_KEY|malloc|printf'; then
    echo "FAIL: Stage 0 contains a forbidden runtime dependency" >&2
    exit 1
fi
if riscv64-linux-gnu-objdump -d "$firmware_dir/stage0.elf" |
   grep -Eq '(^|[[:space:],])sp([[:space:],]|$)'; then
    echo "FAIL: Stage 0 unexpectedly uses a stack" >&2
    exit 1
fi
```

- [ ] **Step 2: Run it and confirm `make stage0` is missing**

Run `bash firmware/tests/test_stage0_layout.sh`.

Expected: failure containing `No rule to make target 'stage0'`.

- [ ] **Step 3: Add the frozen Stage 0 platform contract**

Create `firmware/stage0/platform.h`:

```c
#ifndef CXLTEE_STAGE0_PLATFORM_H
#define CXLTEE_STAGE0_PLATFORM_H

#include <stdint.h>

#define CXLTEE_STAGE1_BASE       UINT64_C(0x80001000)
#define CXLTEE_STAGE1_LIMIT      UINT64_C(0x80021000)
#define CXLTEE_STAGE1_ENTRY      CXLTEE_STAGE1_BASE

#define CXLTEE_BOOT_CSR_BASE     UINT64_C(0x47FFF0080)
#define CXLTEE_BOOT_STATE        (*(volatile uint32_t *)(CXLTEE_BOOT_CSR_BASE + 0x00))
#define CXLTEE_BOOT_COMMAND      (*(volatile uint32_t *)(CXLTEE_BOOT_CSR_BASE + 0x04))
#define CXLTEE_BOOT_STATUS       (*(volatile uint32_t *)(CXLTEE_BOOT_CSR_BASE + 0x08))

#define CXLTEE_BOOT_RESET_LOCKED 0u
#define CXLTEE_BOOT_CMD_ENTER_STAGE1 1u
#define CXLTEE_BOOT_STATUS_ZEROIZED (1u << 0)

#endif
```

- [ ] **Step 4: Add reset and fail-stop assembly**

Create `firmware/stage0/start.S`:

```asm
.section .text.start
.global _start
.global stage0_fail_stop

_start:
    csrw    mie, zero
    la      t0, stage0_fail_stop
    csrw    mtvec, t0
    call    stage0_main

stage0_fail_stop:
    csrw    mie, zero
1:
    wfi
    j       1b
```

- [ ] **Step 5: Add the minimal C handoff**

Create `firmware/stage0/main.c`:

```c
#include <stdint.h>
#include "platform.h"

extern void stage0_fail_stop(void) __attribute__((noreturn));

typedef void (*stage1_entry_fn)(void) __attribute__((noreturn));

_Static_assert(CXLTEE_STAGE1_ENTRY >= CXLTEE_STAGE1_BASE,
               "Stage 1 entry below Stage 1 memory");
_Static_assert(CXLTEE_STAGE1_ENTRY < CXLTEE_STAGE1_LIMIT,
               "Stage 1 entry outside Stage 1 memory");

void stage0_main(void)
{
    if (CXLTEE_BOOT_STATE != CXLTEE_BOOT_RESET_LOCKED)
        stage0_fail_stop();
    if ((CXLTEE_BOOT_STATUS & CXLTEE_BOOT_STATUS_ZEROIZED) == 0)
        stage0_fail_stop();

    CXLTEE_BOOT_COMMAND = CXLTEE_BOOT_CMD_ENTER_STAGE1;
    __asm__ volatile("fence iorw, iorw" ::: "memory");

    ((stage1_entry_fn)(uintptr_t)CXLTEE_STAGE1_ENTRY)();
    stage0_fail_stop();
}
```

- [ ] **Step 6: Add the ROM-only linker script**

Create `firmware/stage0/link.ld`:

```ld
ENTRY(_start)

MEMORY {
    ROM (rx) : ORIGIN = 0x80000000, LENGTH = 4K
}

SECTIONS {
    .text : ALIGN(8) {
        KEEP(*(.text.start))
        *(.text*)
        *(.rodata*)
    } > ROM

    __rom_end = .;

    /DISCARD/ : {
        *(.comment*)
        *(.note*)
        *(.eh_frame*)
        *(.riscv.attributes)
    }
}

ASSERT(__rom_end <= ORIGIN(ROM) + LENGTH(ROM), "Stage 0 exceeds 4 KiB ROM")
```

- [ ] **Step 7: Replace the production ROM build in `firmware/Makefile`**

Define these flags and targets while retaining the legacy sources under an
explicit `legacy-boot-stub` target:

```make
CC      := riscv64-linux-gnu-gcc
OBJCOPY := riscv64-linux-gnu-objcopy
OBJDUMP := riscv64-linux-gnu-objdump

ARCH_FLAGS := -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany
FREESTANDING_FLAGS := -nostdlib -nostartfiles -ffreestanding -fno-pie \
                      -fno-stack-protector -fno-asynchronous-unwind-tables \
                      -fno-unwind-tables -Os -Wall -Wextra -Werror
STAGE0_LDFLAGS := -T stage0/link.ld -nostdlib -static -no-pie \
                  -Wl,--build-id=none -Wl,--gc-sections
ROM_SIZE := 4096

.PHONY: all stage0 test-stage0 legacy-boot-stub clean

all: stage0

stage0: stage0.elf stage0.bin stage0.hex stage0.dump

stage0.elf: stage0/start.S stage0/main.c stage0/platform.h stage0/link.ld
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -ffunction-sections \
		-fdata-sections $(STAGE0_LDFLAGS) -Istage0 \
		stage0/start.S stage0/main.c -o $@
	./tools/check_stage0_elf.py $@ 0x80000000 0x80001000

stage0.bin: stage0.elf
	$(OBJCOPY) -O binary $< $@.unpadded
	test $$(wc -c < $@.unpadded) -le $(ROM_SIZE)
	cp $@.unpadded $@
	truncate -s $(ROM_SIZE) $@
	rm -f $@.unpadded

stage0.hex: stage0.bin
	$(OBJCOPY) -I binary -O verilog --verilog-data-width=8 \
		--reverse-bytes=8 $< $@

stage0.dump: stage0.elf
	$(OBJDUMP) -d $< > $@

test-stage0: stage0
	bash tests/test_stage0_layout.sh
```

- [ ] **Step 8: Verify the Stage 0 artifact**

Run:

```bash
make -C firmware clean stage0
bash firmware/tests/test_stage0_layout.sh
riscv64-linux-gnu-size firmware/stage0.elf
```

Expected: checker PASS, exact 4096-byte `stage0.bin`, and no forbidden symbol.

- [ ] **Step 9: Commit the minimal Stage 0**

```bash
git add firmware/Makefile firmware/stage0 firmware/tests/test_stage0_layout.sh
git commit -m "feat: add strict minimal stage0 boot ROM"
```

### Task 3: Implement the fail-closed hardware boot-policy FSM

**Files:**
- Create: `hardware_test_design/common/rv64/secure_boot_policy.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_secure_boot_policy.sv`

- [ ] **Step 1: Write the policy-state testbench**

The testbench must drive this sequence:

```systemverilog
reset_dut();
expect_state(RESET_LOCKED);
expect_no_admission();

command(ENTER_STAGE1);
expect_state(STAGE1_RUNNING);
command(BEGIN_VERIFY);
expect_state(RUNTIME_VERIFY);

runtime_measurement_valid = 1'b1;
iopmp_locked = 1'b1;
debug_policy_ok = 1'b1;
command(RUNTIME_VERIFIED);
expect_state(POLICY_LOCKED);

attestation_authorized = 1'b1;
keys_valid = 1'b1;
session_ready = 1'b1;
tick();
expect_state(RUN);
if (!bulk_data_enable) $fatal(1, "RUN did not enable bulk data");

keys_valid = 1'b0;
#1;
if (bulk_data_enable) $fatal(1, "key loss did not remove admission immediately");
tick();
expect_state(POLICY_LOCKED);

command(8'hff);
expect_state(FAIL_STOP);
command(ENTER_STAGE1);
expect_state(FAIL_STOP);
```

Also repeat from reset with `fatal_security_error=1` and with
`session_revoke=1`; both must assert `zeroize`, and fatal error must enter the
sticky `FAIL_STOP` state.

- [ ] **Step 2: Run the test and observe the missing module failure**

```bash
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_secure_boot_policy \
  hardware_test_design/common/rv64/secure_boot_policy.sv \
  hardware_test_design/common/rv64/tb/tb_secure_boot_policy.sv
```

Expected: failure because `secure_boot_policy.sv` is absent or has no module.

- [ ] **Step 3: Implement `secure_boot_policy.sv`**

Use this public interface and state/command encoding:

```systemverilog
module secure_boot_policy (
    input  logic       clk,
    input  logic       rst_n,
    input  logic       cmd_valid,
    input  logic [7:0] cmd,
    input  logic       runtime_measurement_valid,
    input  logic       iopmp_locked,
    input  logic       debug_policy_ok,
    input  logic       attestation_authorized,
    input  logic       keys_valid,
    input  logic       session_ready,
    input  logic       session_revoke,
    input  logic       fatal_security_error,
    output logic [2:0] state,
    output logic [7:0] error_code,
    output logic       control_plane_enable,
    output logic       bulk_data_enable,
    output logic       runtime_exec_enable,
    output logic       zeroize
);
    localparam logic [2:0] RESET_LOCKED   = 3'd0;
    localparam logic [2:0] STAGE1_RUNNING = 3'd1;
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED  = 3'd3;
    localparam logic [2:0] RUN            = 3'd4;
    localparam logic [2:0] FAIL_STOP      = 3'd5;

    localparam logic [7:0] ENTER_STAGE1     = 8'h01;
    localparam logic [7:0] BEGIN_VERIFY     = 8'h02;
    localparam logic [7:0] RUNTIME_VERIFIED = 8'h03;
    localparam logic [7:0] FORCE_FAIL       = 8'h7f;

    localparam logic [7:0] ERR_NONE       = 8'h00;
    localparam logic [7:0] ERR_TRANSITION = 8'h01;
    localparam logic [7:0] ERR_PRECONDITION = 8'h02;
    localparam logic [7:0] ERR_FATAL      = 8'h03;

    logic run_preconditions;
    assign run_preconditions = runtime_measurement_valid && iopmp_locked &&
                               debug_policy_ok && attestation_authorized &&
                               keys_valid && session_ready;
    assign runtime_exec_enable = state == POLICY_LOCKED || state == RUN;
    assign control_plane_enable = state == POLICY_LOCKED || state == RUN;
    assign bulk_data_enable = state == RUN && run_preconditions;
    assign zeroize = state == RESET_LOCKED || state == FAIL_STOP ||
                     session_revoke || fatal_security_error;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= RESET_LOCKED;
            error_code <= ERR_NONE;
        end else if (fatal_security_error) begin
            state <= FAIL_STOP;
            error_code <= ERR_FATAL;
        end else begin
            case (state)
                RESET_LOCKED:
                    if (cmd_valid)
                        if (cmd == ENTER_STAGE1) state <= STAGE1_RUNNING;
                        else begin state <= FAIL_STOP; error_code <= ERR_TRANSITION; end
                STAGE1_RUNNING:
                    if (cmd_valid)
                        if (cmd == BEGIN_VERIFY) state <= RUNTIME_VERIFY;
                        else begin state <= FAIL_STOP; error_code <= ERR_TRANSITION; end
                RUNTIME_VERIFY:
                    if (cmd_valid) begin
                        if (cmd == FORCE_FAIL) begin
                            state <= FAIL_STOP;
                            error_code <= ERR_FATAL;
                        end else if (cmd != RUNTIME_VERIFIED) begin
                            state <= FAIL_STOP;
                            error_code <= ERR_TRANSITION;
                        end else if (!(runtime_measurement_valid && iopmp_locked &&
                                     debug_policy_ok)) begin
                            state <= FAIL_STOP;
                            error_code <= ERR_PRECONDITION;
                        end else begin
                            state <= POLICY_LOCKED;
                        end
                    end
                POLICY_LOCKED:
                    if (!runtime_measurement_valid || !iopmp_locked ||
                        !debug_policy_ok) begin
                        state <= FAIL_STOP;
                        error_code <= ERR_PRECONDITION;
                    end else if (cmd_valid) begin
                        state <= FAIL_STOP;
                        error_code <= (cmd == FORCE_FAIL) ? ERR_FATAL : ERR_TRANSITION;
                    end else if (run_preconditions) begin
                        state <= RUN;
                    end
                RUN:
                    if (!runtime_measurement_valid || !iopmp_locked ||
                        !debug_policy_ok) begin
                        state <= FAIL_STOP;
                        error_code <= ERR_PRECONDITION;
                    end else if (cmd_valid) begin
                        state <= FAIL_STOP;
                        error_code <= (cmd == FORCE_FAIL) ? ERR_FATAL : ERR_TRANSITION;
                    end else if (session_revoke || !keys_valid || !session_ready ||
                                 !attestation_authorized) begin
                        state <= POLICY_LOCKED;
                    end
                default: begin
                    state <= FAIL_STOP;
                    error_code <= ERR_FATAL;
                end
            endcase
        end
    end
endmodule
```

- [ ] **Step 4: Run the policy regression**

Run the Verilator command from Step 2 and then `./obj_dir/Vtb_secure_boot_policy`.

Expected: `ALL secure_boot_policy TESTS PASSED`.

- [ ] **Step 5: Commit the policy FSM**

```bash
git add hardware_test_design/common/rv64/secure_boot_policy.sv \
        hardware_test_design/common/rv64/tb/tb_secure_boot_policy.sv
git commit -m "feat: add fail-closed secure boot policy"
```

### Task 4: Freeze and test the boot-policy MMIO contract

**Files:**
- Create: `hardware_test_design/common/rv64/secure_boot_mmio.sv`
- Create: `hardware_test_design/common/rv64/secure_boot_control.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_secure_boot_control.sv`

- [ ] **Step 1: Write the end-to-end MMIO test**

The testbench drives 32-bit accesses at these byte offsets:

```systemverilog
localparam logic [7:0] BOOT_STATE   = 8'h80;
localparam logic [7:0] BOOT_COMMAND = 8'h84;
localparam logic [7:0] BOOT_STATUS  = 8'h88;
localparam logic [7:0] BOOT_ERROR   = 8'h8c;
```

It must prove:

```systemverilog
mmio_read(BOOT_STATE, value);
if (value[2:0] != RESET_LOCKED) $fatal(1, "bad reset state");

mmio_write(BOOT_STATE, 32'hffff_ffff);
mmio_read(BOOT_STATE, value);
if (value[2:0] != RESET_LOCKED) $fatal(1, "state register was writable");

mmio_write(BOOT_COMMAND, 32'h1);
mmio_read(BOOT_STATE, value);
if (value[2:0] != STAGE1_RUNNING) $fatal(1, "ENTER_STAGE1 lost");

mmio_read(BOOT_STATUS, value);
if (value[0] != zeroize) $fatal(1, "status zeroize mismatch");
```

It then completes the verified path, proves admission, removes `keys_valid`,
and checks that the read-only status reflects immediate admission removal.

- [ ] **Step 2: Run the test and observe the missing-module failure**

```bash
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_secure_boot_control \
  hardware_test_design/common/rv64/secure_boot_policy.sv \
  hardware_test_design/common/rv64/secure_boot_mmio.sv \
  hardware_test_design/common/rv64/secure_boot_control.sv \
  hardware_test_design/common/rv64/tb/tb_secure_boot_control.sv
```

Expected: failure because the MMIO/control modules do not exist.

- [ ] **Step 3: Implement `secure_boot_mmio.sv`**

```systemverilog
module secure_boot_mmio (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        wr_en,
    input  logic [7:0]  addr,
    input  logic [31:0] wdata,
    output logic [31:0] rdata,
    output logic        cmd_valid,
    output logic [7:0]  cmd,
    input  logic [2:0]  policy_state,
    input  logic [7:0]  error_code,
    input  logic        zeroize,
    input  logic        control_plane_enable,
    input  logic        bulk_data_enable,
    input  logic        runtime_exec_enable
);
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            cmd_valid <= 1'b0;
            cmd <= 8'h00;
        end else begin
            cmd_valid <= 1'b0;
            if (wr_en && addr == 8'h84) begin
                cmd <= wdata[7:0];
                cmd_valid <= 1'b1;
            end
        end
    end

    always_comb begin
        case (addr)
            8'h80: rdata = {29'h0, policy_state};
            8'h88: rdata = {27'h0, runtime_exec_enable,
                            bulk_data_enable, control_plane_enable,
                            1'b0, zeroize};
            8'h8c: rdata = {24'h0, error_code};
            default: rdata = 32'h0;
        endcase
    end
endmodule
```

- [ ] **Step 4: Implement `secure_boot_control.sv`**

Create the wrapper with the exact composition below:

```systemverilog
module secure_boot_control (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        mmio_wr_en,
    input  logic [7:0]  mmio_addr,
    input  logic [31:0] mmio_wdata,
    output logic [31:0] mmio_rdata,
    input  logic        runtime_measurement_valid,
    input  logic        iopmp_locked,
    input  logic        debug_policy_ok,
    input  logic        attestation_authorized,
    input  logic        keys_valid,
    input  logic        session_ready,
    input  logic        session_revoke,
    input  logic        fatal_security_error,
    output logic [2:0]  policy_state,
    output logic [7:0]  error_code,
    output logic        control_plane_enable,
    output logic        bulk_data_enable,
    output logic        runtime_exec_enable,
    output logic        zeroize
);
    logic       cmd_valid;
    logic [7:0] cmd;

    secure_boot_mmio u_mmio (
        .clk(clk),
        .rst_n(rst_n),
        .wr_en(mmio_wr_en),
        .addr(mmio_addr),
        .wdata(mmio_wdata),
        .rdata(mmio_rdata),
        .cmd_valid(cmd_valid),
        .cmd(cmd),
        .policy_state(policy_state),
        .error_code(error_code),
        .zeroize(zeroize),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable)
    );

    secure_boot_policy u_policy (
        .clk(clk),
        .rst_n(rst_n),
        .cmd_valid(cmd_valid),
        .cmd(cmd),
        .runtime_measurement_valid(runtime_measurement_valid),
        .iopmp_locked(iopmp_locked),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .keys_valid(keys_valid),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .fatal_security_error(fatal_security_error),
        .state(policy_state),
        .error_code(error_code),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable),
        .zeroize(zeroize)
    );
endmodule
```

- [ ] **Step 5: Run the MMIO/control regression**

Run the Verilator command from Step 2 and `./obj_dir/Vtb_secure_boot_control`.

Expected: `ALL secure_boot_control TESTS PASSED`.

- [ ] **Step 6: Commit the frozen CSR control plane**

```bash
git add hardware_test_design/common/rv64/secure_boot_mmio.sv \
        hardware_test_design/common/rv64/secure_boot_control.sv \
        hardware_test_design/common/rv64/tb/tb_secure_boot_control.sv
git commit -m "feat: add secure boot control CSRs"
```

### Task 5: Integrate the Stage 0 image name and boot-control sources

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_top.sv`
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`
- Modify: `hardware_test_design/cxltyp2_ed.qsf`
- Create: `scripts/check_secure_boot_wiring.py`

- [ ] **Step 1: Write a failing structural integration check**

Create a Python script that fails unless all of these exact conditions hold:

```python
#!/usr/bin/env python3
from pathlib import Path

requirements = {
    "hardware_test_design/common/rv64/rv64_cxl_top.sv": [
        '$readmemh("rv64/stage0.hex", boot_rom)',
        "secure_boot_control u_secure_boot_control",
        "output logic        bulk_data_enable",
        "output logic        control_plane_enable",
        "output logic        security_zeroize",
        "secure_boot_control u_secure_boot_control",
    ],
    "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv": [
        ".bulk_data_enable        (secure_bulk_data_enable)",
        ".control_plane_enable    (secure_control_plane_enable)",
        ".security_zeroize        (secure_zeroize)",
    ],
    "hardware_test_design/cxltyp2_ed.qsf": [
        "secure_boot_policy.sv",
        "secure_boot_mmio.sv",
        "secure_boot_control.sv",
    ],
}

missing = []
for filename, needles in requirements.items():
    text = Path(filename).read_text(encoding="utf-8")
    for needle in needles:
        if needle not in text:
            missing.append(f"{filename}: missing {needle!r}")

if missing:
    raise SystemExit("\n".join(missing))

print("secure-boot-wiring: PASS")
```

For each file/string pair, print the missing string and exit non-zero.

- [ ] **Step 2: Run the checker and confirm all new wiring is missing**

Run `python3 scripts/check_secure_boot_wiring.py`.

Expected: failures for the Stage 0 hex name, control instance, ports, and QSF
assignments.

- [ ] **Step 3: Integrate the control plane into `rv64_cxl_top.sv`**

Make these bounded changes. In the `rv64_cxl_top` module port list, add:

```systemverilog
    output logic        control_plane_enable,
    output logic        bulk_data_enable,
    output logic        security_zeroize,
```

Replace the ROM initializer with:

```systemverilog
    initial $readmemh("rv64/stage0.hex", boot_rom);
```

Declare and instantiate the control plane beside the other local TEE CSRs:

```systemverilog
    logic [31:0] secure_boot_rdata;
    logic [2:0]  secure_boot_state;
    logic [7:0]  secure_boot_error;
    logic        secure_runtime_exec_enable;
    wire         secure_boot_csr_hit = (mmio_region == 2'b11) &&
                                        (mmio_reg_addr[7:4] == 4'h8);
    wire         secure_boot_wr_en = (mmio_state == MMIO_WRITE_DATA) &&
                                      rocket_w_valid && secure_boot_csr_hit;

    secure_boot_control u_secure_boot_control (
        .clk(sys_clk),
        .rst_n(sys_rst_n),
        .mmio_wr_en(secure_boot_wr_en),
        .mmio_addr(mmio_reg_addr[7:0]),
        .mmio_wdata(rocket_w_data[31:0]),
        .mmio_rdata(secure_boot_rdata),
        .runtime_measurement_valid(1'b0),
        .iopmp_locked(1'b0),
        .debug_policy_ok(1'b0),
        .attestation_authorized(1'b0),
        .keys_valid(keys_valid),
        .session_ready(secure_session_ready),
        .session_revoke(secure_session_revoke),
        .fatal_security_error(crypto_error),
        .policy_state(secure_boot_state),
        .error_code(secure_boot_error),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(secure_runtime_exec_enable),
        .zeroize(security_zeroize)
    );
```

In the TEE CSR write case, prevent boot-policy offsets from also updating
legacy CSRs:

```systemverilog
                            2'b11: begin
                                if (!secure_boot_csr_hit) begin
                                    case (mmio_reg_addr[6:2])
                                        5'd0:  mmio_key_reg[0] <= rocket_w_data[31:0];
                                        5'd1:  mmio_key_reg[1] <= rocket_w_data[31:0];
                                        5'd2:  mmio_key_reg[2] <= rocket_w_data[31:0];
                                        5'd3:  mmio_key_reg[3] <= rocket_w_data[31:0];
                                        5'd4:  mmio_key_reg[4] <= rocket_w_data[31:0];
                                        5'd5:  mmio_key_reg[5] <= rocket_w_data[31:0];
                                        5'd6:  mmio_key_reg[6] <= rocket_w_data[31:0];
                                        5'd7:  mmio_key_reg[7] <= rocket_w_data[31:0];
                                        5'd8:  tee_key_valid <= rocket_w_data[0];
                                        5'd10: mmio_salt_reg[0] <= rocket_w_data[31:0];
                                        5'd11: mmio_salt_reg[1] <= rocket_w_data[31:0];
                                        5'd12: begin
                                            mmio_salt_reg[2] <= rocket_w_data[31:0];
                                            debug_status_reg <= rocket_w_data[31:0];
                                        end
                                        5'd13: mmio_salt_reg[3] <= rocket_w_data[31:0];
                                        5'd14: mmio_salt_reg[4] <= rocket_w_data[31:0];
                                        5'd15: mmio_salt_reg[5] <= rocket_w_data[31:0];
                                        5'd16: mmio_salt_reg[6] <= rocket_w_data[31:0];
                                        5'd17: begin
                                            mmio_salt_reg[7] <= rocket_w_data[31:0];
                                            tee_salt_valid <= 1'b1;
                                        end
                                        5'd18: mem_fence_reg <= rocket_w_data[1:0];
                                        5'd20: kim_msg_consume <= rocket_w_data[0];
                                        5'd21: secure_session_id[31:0] <= rocket_w_data[31:0];
                                        5'd22: secure_session_id[63:32] <= rocket_w_data[31:0];
                                        5'd23: secure_session_epoch <= rocket_w_data[31:0];
                                        5'd24: begin
                                            secure_session_direction <= rocket_w_data[0];
                                            secure_session_stream_id <= rocket_w_data[16:1];
                                        end
                                        5'd25: secure_session_initial_sequence[31:0] <=
                                                 rocket_w_data[31:0];
                                        5'd26: secure_session_initial_sequence[63:32] <=
                                                 rocket_w_data[31:0];
                                        5'd27: begin
                                            if (secure_session_ready && rocket_w_data[1])
                                                secure_session_revoke <= 1'b1;
                                            else if (secure_session_ready && keys_valid &&
                                                     rocket_w_data[0])
                                                secure_session_commit <= 1'b1;
                                        end
                                        default: ;
                                    endcase
                                end
                            end
```

The implementation must retain every existing legacy case inside the shown
`case`; the code block describes the new guard, not permission to delete the
existing register behavior.

In the TEE CSR read response, select the boot-policy data before the existing
legacy register case:

```systemverilog
                    if (secure_boot_csr_hit) begin
                        rocket_r_data = {32'h0, secure_boot_rdata};
                    end else begin
                        case (mmio_reg_addr[6:2])
                            5'd0:  rocket_r_data = {32'h0, mmio_key_reg[0]};
                            5'd1:  rocket_r_data = {32'h0, mmio_key_reg[1]};
                            5'd2:  rocket_r_data = {32'h0, mmio_key_reg[2]};
                            5'd3:  rocket_r_data = {32'h0, mmio_key_reg[3]};
                            5'd4:  rocket_r_data = {32'h0, mmio_key_reg[4]};
                            5'd5:  rocket_r_data = {32'h0, mmio_key_reg[5]};
                            5'd6:  rocket_r_data = {32'h0, mmio_key_reg[6]};
                            5'd7:  rocket_r_data = {32'h0, mmio_key_reg[7]};
                            5'd9:  rocket_r_data = {62'h0, crypto_error, keys_valid};
                            5'd10: rocket_r_data = {32'h0, mmio_salt_reg[0]};
                            5'd11: rocket_r_data = {32'h0, mmio_salt_reg[1]};
                            5'd12: rocket_r_data = {32'h0, debug_status_reg};
                            5'd13: rocket_r_data = {32'h0, mmio_salt_reg[3]};
                            5'd14: rocket_r_data = {32'h0, mmio_salt_reg[4]};
                            5'd15: rocket_r_data = {32'h0, mmio_salt_reg[5]};
                            5'd16: rocket_r_data = {32'h0, mmio_salt_reg[6]};
                            5'd17: rocket_r_data = {32'h0, mmio_salt_reg[7]};
                            5'd18: rocket_r_data = {62'h0, mem_fence_reg};
                            5'd19: rocket_r_data = {63'h0, kim_msg_ready};
                            5'd21: rocket_r_data = {32'h0, secure_session_id[31:0]};
                            5'd22: rocket_r_data = {32'h0, secure_session_id[63:32]};
                            5'd23: rocket_r_data = {32'h0, secure_session_epoch};
                            5'd24: rocket_r_data = {47'h0, secure_session_stream_id,
                                                    secure_session_direction};
                            5'd25: rocket_r_data = {
                                     32'h0, secure_session_initial_sequence[31:0]};
                            5'd26: rocket_r_data = {
                                     32'h0, secure_session_initial_sequence[63:32]};
                            5'd27: rocket_r_data = 64'h0;
                            5'd28: rocket_r_data = {
                                     62'h0, keys_valid, secure_session_ready};
                            default: rocket_r_data = 64'h0;
                        endcase
                    end
```

The functional requirements for these edits are:

1. change the Boot ROM initialization file from `boot_stub.hex` to
   `stage0.hex`;
2. add the three output ports named by the checker;
3. route writes to `0x80..0x8c` through `secure_boot_control` rather than the
   legacy TEE CSR case;
4. return its read data through the same local MMIO response;
5. feed `keys_valid`, `secure_session_ready`, and `secure_session_revoke` into
   the policy;
6. hold `runtime_measurement_valid`, `iopmp_locked`,
   `attestation_authorized`, and production `debug_policy_ok` low until their
   later modules are integrated.

The last rule intentionally prevents `RUN`; this slice must not fabricate
later security evidence.

- [ ] **Step 4: Export the security outputs through `rv64_cxl_fpga_top.sv`**

Declare:

```systemverilog
    logic secure_bulk_data_enable;
    logic secure_control_plane_enable;
    logic secure_zeroize;
```

Then add these exact named connections to `u_rocket_tee`:

```systemverilog
        .bulk_data_enable        (secure_bulk_data_enable),
        .control_plane_enable    (secure_control_plane_enable),
        .security_zeroize        (secure_zeroize),
```

Do not yet gate the direct HDM AXI path with them; a correct transactional
admission gate belongs to the IOPMP/data-path plan and cannot be replaced by
dropping AXI `valid` signals mid-transaction.

- [ ] **Step 5: Add the source files to the active QSF**

Add before `rv64_cxl_top.sv`:

```tcl
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/secure_boot_policy.sv
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/secure_boot_mmio.sv
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/secure_boot_control.sv
```

- [ ] **Step 6: Run all slice-level proof gates**

```bash
make -C firmware clean stage0
bash firmware/tests/test_stage0_layout.sh
python3 scripts/check_secure_boot_wiring.py
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_secure_boot_policy \
  hardware_test_design/common/rv64/secure_boot_policy.sv \
  hardware_test_design/common/rv64/tb/tb_secure_boot_policy.sv
./obj_dir/Vtb_secure_boot_policy
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_secure_boot_control \
  hardware_test_design/common/rv64/secure_boot_policy.sv \
  hardware_test_design/common/rv64/secure_boot_mmio.sv \
  hardware_test_design/common/rv64/secure_boot_control.sv \
  hardware_test_design/common/rv64/tb/tb_secure_boot_control.sv
./obj_dir/Vtb_secure_boot_control
```

Expected: all checkers and both RTL simulations pass. `bulk_data_enable`
remains unreachable in the integrated FPGA top because later prerequisite
signals are tied low.

- [ ] **Step 7: Commit the bounded integration**

```bash
git add hardware_test_design/common/rv64/rv64_cxl_top.sv \
        hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv \
        hardware_test_design/cxltyp2_ed.qsf \
        scripts/check_secure_boot_wiring.py
git commit -m "feat: integrate secure boot control boundary"
```

## Completion criteria for this plan

This plan is complete only when:

- the legacy ROM artifact is demonstrably rejected;
- the production Stage 0 is exactly 4096 bytes after validation and contains
  no forbidden dependency;
- the policy and CSR regressions pass from clean build directories;
- invalid transitions and security failure remain fail-stop until reset;
- removing keys or session readiness removes admission immediately;
- the active QSF contains the security-control sources;
- the FPGA top exports but does not falsely assert later-stage evidence;
- the next plan remains responsible for Stage 1 memory, signed manifest
  verification, real IOPMP locking, and transactional HDM admission.
