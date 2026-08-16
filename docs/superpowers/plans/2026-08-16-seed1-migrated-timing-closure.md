# Seed-1 Migrated Timing-Closure Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Repair the seed-1 UCP proof, register the `mc_top` request-FIFO input without losing requests, make the K2 key schedule retimeable while preserving fail-closed zeroization, and produce two independently timing-clean SOFs at 400 MHz.

**Architecture:** Keep the five virtual diagnostic outputs intentionally unconstrained but prove their exact seven source/target pairs and QSF status. Enable and harden the checked-in `mc_top` request-input register branch as a one-entry stall-safe pipeline. Move only the AES key-schedule bank to synchronous clear while combinationally denying key use during reset/zeroize, then require fitter evidence that K2 no longer carries `HAS_ASYNCH_CLEAR`.

**Tech Stack:** SystemVerilog, Verilator, Python `unittest`, Quartus Pro 25.1, TimeQuest, Bash signoff wrappers, Agilex 7 Hyperflex.

---

## File Map

| File | Responsibility in this iteration |
| --- | --- |
| `scripts/check_cxltee_ghash_timing.py` | Parse canonical UCP evidence, enforce the exact virtual-port policy, and reject K2 async-clear retiming restrictions. |
| `scripts/test_check_cxltee_ghash_timing.py` | Generate Quartus-25.1-shaped UCP fixtures and mutation-test every new proof rule. |
| `hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv` | Enable the existing request-FIFO input register while preserving the user-owned IA-780I width edits already present. |
| `hardware_test_design/common/mc_top/mc_single_chan_cdc_reqfifo_ver2.sv` | Make the enabled register branch hold valid and payload while the FIFO is full. Do not change the disabled branch or generated FIFO IP. |
| `hardware_test_design/common/mc_top/tb/tb_mc_reqfifo_input_register.sv` | Black-box the registered branch with a FIFO stub and verify ordering, one-cycle staging, stalls, reset, and no drop/duplicate. |
| `scripts/run_mc_reqfifo_input_register_test.py` | Compile/run the focused `mc_top` test with the correct package and `IA780I` defines. |
| `hardware_test_design/common/rv64/aes_gcm_256.sv` | Separate immediate access denial from synchronous key-schedule erasure. |
| `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv` | Extend bit-exact AES-GCM coverage with pre-edge denial, mid-expansion scrub, next-edge erasure, and rekey. |
| `scripts/run_cxltee_security_rtl_tests.py` | Statistically reject an asynchronous key-schedule block and continue running the existing AES KAT. |
| `scripts/build_cxltee_sof.sh` | Run and hash the new request-input focused test before Quartus. |

The current worktree already contains user-owned IA-780I changes in
`ddr_mc_top_common_pkg.sv`. Every staged diff and commit below must include only
the single parameter-line change from this plan in addition to those pre-existing
unstaged edits; do not stage the user's width changes.

### Task 1: Parse and Classify Real Quartus UCP Evidence

**Files:**
- Modify: `scripts/test_check_cxltee_ghash_timing.py:55-230,268-452`
- Modify: `scripts/check_cxltee_ghash_timing.py:1-230,654-733`

- [ ] **Step 1: Replace the invented UCP fixture with the Quartus 25.1 shape**

Add the seven reviewed source/target pairs and make the fixture emit both
`Setup Analysis` and `Hold Analysis` tables:

```python
ALLOWED_UCP_PAIRS = (
    ("top|tennm_pll~pll_e_reg__nff", "pll_lock_o"),
    ("top|cxl_pld_core_cold_sync|dreg[1]", "cxl_cold_rst_n"),
    ("top|cxl_pld_core_warm_sync|dreg[1]~SynDup", "cxl_warm_rst_n"),
    ("u_rocket_tee|tee_key_ready", "tee_key_ready"),
    ("u_rocket_tee|u_cxltee_trust_control|u_boundary|"
     "u_ingress_key_vault|active_valid", "crypto_ready"),
    ("u_rocket_tee|u_cxltee_trust_control|u_boundary|"
     "u_key_vault|tx_active_valid", "crypto_ready"),
    ("u_rocket_tee|u_cxltee_trust_control|u_boundary|"
     "u_key_vault|rx_active_valid", "crypto_ready"),
)

def ucp_analysis(name: str,
                 pairs: tuple[tuple[str, str], ...] = ALLOWED_UCP_PAIRS) -> str:
    rows = "\n".join(
        f"; {source} ; {target} ; coreclk ;" for source, target in pairs
    )
    return (
        f"; {name} Analysis ;\n"
        "; Paths to Unconstrained Output Ports (Pairs-Only) ;\n"
        "; From ; To ; From Clocks ;\n"
        f"{rows}\n"
    )

def unconstrained_paths_report(
    pairs: tuple[tuple[str, str], ...] = ALLOWED_UCP_PAIRS,
) -> str:
    targets = sorted({target for _, target in pairs})
    ports = "\n".join(f"; {port} ; virtual output ;" for port in targets)
    return (
        "; Unconstrained Paths Summary ;\n"
        "; Property ; Setup ; Hold ;\n"
        "; Illegal Clocks ; 0 ; 0 ;\n"
        "; Unconstrained Clocks ; 0 ; 0 ;\n"
        "; Unconstrained Input Ports ; 0 ; 0 ;\n"
        "; Paths from Unconstrained Input Ports (Pairs-Only) ; 0 ; 0 ;\n"
        f"; Unconstrained Output Ports ; {len(targets)} ; {len(targets)} ;\n"
        "; Paths to Unconstrained Output Ports (Pairs-Only) ; "
        f"{len(pairs)} ; {len(pairs)} ;\n"
        "; Output Port ; Comment ;\n"
        f"{ports}\n"
        + ucp_analysis("Setup", pairs)
        + ucp_analysis("Hold", pairs)
    )
```

Update `setUp()` so the synthetic QSF contains exactly one assignment for each
approved output:

```python
virtual_ports = (
    "pll_lock_o", "cxl_cold_rst_n", "cxl_warm_rst_n",
    "tee_key_ready", "crypto_ready",
)
qsf = "set_global_assignment -name SDC_FILE ./constraints/cxltyp2_ed.sdc\n"
qsf += "".join(
    "set_instance_assignment -name VIRTUAL_PIN ON "
    f"-to {port} -entity rv64_cxl_fpga_top\n"
    for port in virtual_ports
)
self.qsf = self.repo_root / "hardware_test_design" / "cxltyp2_ed.qsf"
self.qsf.write_text(qsf, encoding="utf-8")

rv64 = self.repo_root / "hardware_test_design" / "common" / "rv64"
rv64.mkdir(parents=True)
(rv64 / "rv64_cxl_top.sv").write_text(
    "// Key derivation state machine\n"
    "always_ff @(posedge sys_clk or negedge sys_rst_n) begin\n"
    "  if (!sys_rst_n) tee_key_ready <= 1'b0;\n"
    "  else tee_key_ready <= next_ready;\n"
    "end\n"
    "assign crypto_ready = trust_keys_ready;\n",
    encoding="utf-8")
(rv64 / "cxltee_security_boundary.sv").write_text(
    "assign keys_ready = gpu_pair_ready && active_producer_valid;\n",
    encoding="utf-8")
```

- [ ] **Step 2: Add failing UCP policy tests**

Add tests that require exact parsing, deduplication, and rejection:

```python
def test_accepts_real_quartus_25_1_virtual_output_pairs(self) -> None:
    result = self.run_checker()
    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
    self.assertIn("allowed_virtual_ports=5", result.stdout)
    self.assertIn("setup_pairs=7 hold_pairs=7 unexpected=0", result.stdout)

def test_deduplicates_identical_full_sta_ucp_summaries(self) -> None:
    sta = self.report_dir / f"{PREFIX}.sta.rpt"
    text = sta.read_text(encoding="utf-8")
    summary = text[text.index("; Unconstrained Paths Summary"):]
    sta.write_text(text + "\n" + summary, encoding="utf-8")
    os.utime(sta, (200, 200))
    self.assertEqual(self.run_checker().returncode, 0)

def test_rejects_conflicting_duplicate_full_sta_ucp_summaries(self) -> None:
    sta = self.report_dir / f"{PREFIX}.sta.rpt"
    text = sta.read_text(encoding="utf-8")
    duplicate = text[text.index("; Unconstrained Paths Summary"):].replace(
        "; 7 ; 7 ;", "; 8 ; 7 ;", 1)
    sta.write_text(text + "\n" + duplicate, encoding="utf-8")
    os.utime(sta, (200, 200))
    self.assert_rejected("conflicting unconstrained-path summaries")

def test_rejects_unreviewed_virtual_output_source(self) -> None:
    pairs = ALLOWED_UCP_PAIRS + (("top|new_source", "crypto_ready"),)
    self.write_reports(ucp_pairs=pairs)
    self.assert_rejected("unexpected unconstrained pair")

def test_rejects_allowlisted_port_with_wrong_source(self) -> None:
    pairs = (("top|wrong", "tee_key_ready"),) + ALLOWED_UCP_PAIRS[1:]
    self.write_reports(ucp_pairs=pairs)
    self.assert_rejected("unexpected unconstrained pair")

def test_rejects_allowlisted_port_that_is_not_virtual(self) -> None:
    text = self.qsf.read_text(encoding="utf-8").replace(
        "-name VIRTUAL_PIN ON -to crypto_ready",
        "-name VIRTUAL_PIN OFF -to crypto_ready")
    self.qsf.write_text(text, encoding="utf-8")
    self.assert_rejected("virtual-pin assignment")

def test_rejects_wildcard_virtual_pin_in_place_of_exact_port(self) -> None:
    text = self.qsf.read_text(encoding="utf-8").replace(
        "-to crypto_ready -entity rv64_cxl_fpga_top",
        "-to *ready* -entity rv64_cxl_fpga_top")
    self.qsf.write_text(text, encoding="utf-8")
    self.assert_rejected("virtual-pin assignment")

def test_rejects_duplicate_ucp_pair(self) -> None:
    pairs = ALLOWED_UCP_PAIRS + (ALLOWED_UCP_PAIRS[-1],)
    self.write_reports(ucp_pairs=pairs)
    self.assert_rejected("duplicate Hold unconstrained pair")

def test_rejects_changed_crypto_ready_source_equation(self) -> None:
    source = (self.repo_root / "hardware_test_design" / "common" / "rv64" /
              "cxltee_security_boundary.sv")
    source.write_text(
        "assign keys_ready = gpu_pair_ready || active_producer_valid;\n",
        encoding="utf-8")
    self.assert_rejected("crypto_ready source equation")

def test_rejects_missing_hold_analysis_rows(self) -> None:
    report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
    text = report.read_text(encoding="utf-8")
    report.write_text(text[:text.index("; Hold Analysis ;")], encoding="utf-8")
    os.utime(report, (200, 200))
    self.assert_rejected("missing Hold unconstrained-pair table")
```

Change `write_reports()` to accept `ucp_pairs` and make the full STA summary
report `len(ucp_pairs)` for setup and hold.

- [ ] **Step 3: Run the focused tests and verify the current parser fails**

Run:

```bash
python3 -m unittest \
  scripts.test_check_cxltee_ghash_timing.TimingGateTest -v
```

Expected: the new positive test fails with the current
`rows=0`/`unconstrained-path evidence count mismatch` behavior.

- [ ] **Step 4: Implement canonical summary and UCP-table parsing**

Add these value types and parser entry points to the checker:

```python
from dataclasses import dataclass

@dataclass(frozen=True)
class UcpPair:
    source: str
    target: str
    clock: str

UCP_SOURCE_PATTERNS = {
    "pll_lock_o": (re.compile(r"tennm_pll~pll_e_reg__nff$"),),
    "cxl_cold_rst_n": (re.compile(r"cxl_pld_core_cold_sync\|dreg\[1\]$"),),
    "cxl_warm_rst_n": (
        re.compile(r"cxl_pld_core_warm_sync\|dreg\[1\](?:~SynDup)?$"),
    ),
    "tee_key_ready": (re.compile(r"u_rocket_tee\|tee_key_ready$"),),
    "crypto_ready": (
        re.compile(r"u_ingress_key_vault\|active_valid$"),
        re.compile(r"u_key_vault\|tx_active_valid$"),
        re.compile(r"u_key_vault\|rx_active_valid$"),
    ),
}

def parse_unconstrained_summary_counts(text: str) -> tuple[int, int]:
    row_re = re.compile(
        r";\s*Paths (?:from Unconstrained Input|to Unconstrained Output) "
        r"Ports \(Pairs-Only\)\s*;\s*(\d+)\s*;\s*(\d+)\s*;", re.I)
    rows = [(int(a), int(b)) for a, b in row_re.findall(text)]
    if not rows or len(rows) % 2:
        raise ReportError("truncated unconstrained-path endpoint report")
    summaries = {
        (rows[index][0] + rows[index + 1][0],
         rows[index][1] + rows[index + 1][1])
        for index in range(0, len(rows), 2)
    }
    if len(summaries) != 1:
        raise ReportError("conflicting unconstrained-path summaries")
    return summaries.pop()
```

Implement `parse_ucp_pair_tables()` as a line-state parser: enter only after
`; Setup Analysis ;` or `; Hold Analysis ;`, require the exact
`; From ; To ; From Clocks ;` header, collect three-field rows until the next
analysis section, and reject duplicate `(source, target)` rows within one
analysis. Return `{"setup": tuple(...), "hold": tuple(...)}`.

Implement `validate_virtual_output_policy(repo_root, tables)` to require:

```python
expected_targets = set(UCP_SOURCE_PATTERNS)
for analysis in ("setup", "hold"):
    rows = tables[analysis]
    if len(rows) != 7:
        raise ReportError(f"{analysis} UCP pair count is {len(rows)}, expected 7")
    for row in rows:
        patterns = UCP_SOURCE_PATTERNS.get(row.target)
        if patterns is None or sum(bool(p.search(row.source)) for p in patterns) != 1:
            raise ReportError(
                f"unexpected unconstrained pair: {row.source} -> {row.target}")
    if {row.target for row in rows} != expected_targets:
        raise ReportError(f"{analysis} UCP target set does not match allowlist")
```

Read the active QSF and require exactly one literal `VIRTUAL_PIN ON` assignment
for each target and no `OFF` assignment. Also read
`rv64_cxl_top.sv` and `cxltee_security_boundary.sv`; require exactly one
`assign crypto_ready = trust_keys_ready;`, exactly one
`assign keys_ready = gpu_pair_ready && active_producer_valid;`, and a unique
clocked assignment owner for `tee_key_ready`. Pin that owner without trying to
parse arbitrary SystemVerilog:

```python
key_start = top_source.index("// Key derivation state machine")
key_end = top_source.index("assign crypto_ready = trust_keys_ready;", key_start)
key_owner = top_source[key_start:key_end]
if key_owner.count(
        "always_ff @(posedge sys_clk or negedge sys_rst_n)") != 1:
    raise ReportError("tee_key_ready clocked owner is ambiguous")
assignment_spans = [
    match.start() for match in re.finditer(r"\btee_key_ready\s*<=", top_source)
]
if not assignment_spans or not all(key_start <= span < key_end
                                   for span in assignment_spans):
    raise ReportError("tee_key_ready escapes its clocked owner")
```

Replace `validate_unconstrained_evidence()` so it compares canonical STA counts
against both parsed setup and hold row counts, applies the policy, and returns
the table dictionary. Print:

```python
print("CXLTEE_UCP allowed_virtual_ports=5 "
      f"setup_pairs={len(ucp_tables['setup'])} "
      f"hold_pairs={len(ucp_tables['hold'])} unexpected=0")
```

Delete the old loop that only rejects protected hierarchies: after this change,
every UCP pair must be explicitly approved.

- [ ] **Step 5: Run the checker suite and verify it passes**

Run:

```bash
python3 scripts/test_check_cxltee_ghash_timing.py
```

Expected: all checker, wrapper, archive, and detached-launcher tests pass.

- [ ] **Step 6: Commit only the UCP checker work**

```bash
git add scripts/check_cxltee_ghash_timing.py \
        scripts/test_check_cxltee_ghash_timing.py
git commit -m "build: prove intentional virtual timing endpoints"
```

### Task 2: Reject K2 Async-Clear Retiming Restrictions

**Files:**
- Modify: `scripts/test_check_cxltee_ghash_timing.py`
- Modify: `scripts/check_cxltee_ghash_timing.py`

- [ ] **Step 1: Add a failing fitter-evidence test**

Extend `fit_report()` with an `async_clear_k2` option and append the real report
shape when enabled:

```python
if async_clear_k2:
    report += (
        "; u_hdm0_secure_writer|u_translator|u_encrypt|u_k2_encrypt|"
        "round_keys[4][30]~DUPLICATE:CE_LOOP:0 [FF]: HAS_ASYNCH_CLEAR ;\n"
    )
```

Add:

```python
def test_rejects_k2_async_clear_retiming_restriction(self) -> None:
    self.write_reports(async_clear_k2=True)
    self.assert_rejected("K2 key schedule retains asynchronous-clear restriction")

def test_does_not_reject_async_clear_outside_k2(self) -> None:
    fit = self.report_dir / f"{PREFIX}.fit.rpt"
    fit.write_text(
        fit.read_text(encoding="utf-8")
        + "; top|ordinary_reset_reg: HAS_ASYNCH_CLEAR ;\n",
        encoding="utf-8")
    os.utime(fit, (200, 200))
    self.assertEqual(self.run_checker().returncode, 0)
```

- [ ] **Step 2: Run the two tests and verify the K2 case fails**

Run:

```bash
python3 -m unittest \
  scripts.test_check_cxltee_ghash_timing.TimingGateTest.test_rejects_k2_async_clear_retiming_restriction \
  scripts.test_check_cxltee_ghash_timing.TimingGateTest.test_does_not_reject_async_clear_outside_k2 -v
```

Expected: the first test fails because the checker currently ignores the
retiming restriction.

- [ ] **Step 3: Add the narrow physical gate**

```python
def validate_k2_retiming_evidence(fit_text: str) -> None:
    lines = fit_text.splitlines()
    for index, line in enumerate(lines):
        if "HAS_ASYNCH_CLEAR" not in line:
            continue
        context = "\n".join(lines[max(0, index - 1):index + 1])
        if "u_k2_encrypt|" in context:
            raise ReportError(
                "K2 key schedule retains asynchronous-clear restriction")
```

Call it on `texts["fit.rpt"]` inside the parsing `try` block. Do not reject
unrelated reset registers.

- [ ] **Step 4: Run the complete checker suite**

Run: `python3 scripts/test_check_cxltee_ghash_timing.py`

Expected: all tests pass.

- [ ] **Step 5: Commit the physical proof gate**

```bash
git add scripts/check_cxltee_ghash_timing.py \
        scripts/test_check_cxltee_ghash_timing.py
git commit -m "build: reject K2 async-clear retiming blocks"
```

### Task 3: Prove and Enable a Stall-Safe Request-FIFO Input Register

**Files:**
- Create: `hardware_test_design/common/mc_top/tb/tb_mc_reqfifo_input_register.sv`
- Create: `scripts/run_mc_reqfifo_input_register_test.py`
- Modify: `hardware_test_design/common/mc_top/mc_single_chan_cdc_reqfifo_ver2.sv:90-195`
- Modify: `hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv:135`

- [ ] **Step 1: Write the black-box FIFO-stall test**

The testbench defines a port-compatible `reqfifo` stub. The stub exposes
`force_full`, records every `wrreq/data` pair, and keeps read-side outputs idle.
Instantiate `mc_single_chan_cdc_reqfifo_ver2` with
`REG_ON_REQFIFO_INPUT_EN=1`. Drive three unique requests and check:

```systemverilog
task automatic send_request(input logic [45:0] address,
                            input logic [7:0] marker);
    @(negedge ipclk);
    while (!o_mem_cntrl_ready_post_ram_init_ipclk) @(negedge ipclk);
    i_ip2reqfifo_new_req_ipclk = '0;
    i_ip2reqfifo_new_req_ipclk.write = 1'b1;
    i_ip2reqfifo_new_req_ipclk.address = address;
    i_ip2reqfifo_new_req_ipclk.writedata[7:0] = marker;
    @(posedge ipclk);
    @(negedge ipclk);
    i_ip2reqfifo_new_req_ipclk = '0;
endtask

task automatic check(input logic condition, input string message);
    if (condition !== 1'b1) $fatal(1, "FAIL: %s", message);
endtask

initial begin
    ipresetn = 1'b0;
    emifresetn = 1'b0;
    i_mc_baseaddr_cl_valid = 1'b0;
    i_ram_init_done_ipclk = 1'b0;
    i_ip2reqfifo_new_req_ipclk = '0;
    dut.reqfifo_inst.force_full = 1'b0;
    repeat (3) @(posedge ipclk);
    ipresetn = 1'b1;
    emifresetn = 1'b1;
    i_ram_init_done_ipclk = 1'b1;
    i_mc_baseaddr_cl_valid = 1'b1;

    send_request(46'h100, 8'h11);
    @(posedge ipclk);
    #1;
    check(dut.reqfifo_inst.write_count == 1,
          "registered request writes after one staging cycle");

    // Accept 0x22 while ready, then make the FIFO full before the staged
    // request can write.  The stage must retain both valid and payload.
    @(negedge ipclk);
    i_ip2reqfifo_new_req_ipclk = '0;
    i_ip2reqfifo_new_req_ipclk.write = 1'b1;
    i_ip2reqfifo_new_req_ipclk.address = 46'h140;
    i_ip2reqfifo_new_req_ipclk.writedata[7:0] = 8'h22;
    @(posedge ipclk);
    #1;
    dut.reqfifo_inst.force_full = 1'b1;
    @(negedge ipclk);
    i_ip2reqfifo_new_req_ipclk = '0;
    repeat (3) begin
        @(posedge ipclk);
        #1;
        check(dut.write_or_read_active, "staged valid holds while full");
        check(dut.cdc_reqfifo_din_intf_ipclk.writedata[7:0] == 8'h22,
              "staged payload holds while full");
        check(dut.reqfifo_inst.write_count == 1,
              "full FIFO accepts no staged write");
    end
    @(negedge ipclk);
    dut.reqfifo_inst.force_full = 1'b0;
    @(posedge ipclk);
    #1;
    check(dut.reqfifo_inst.captured[1][7:0] == 8'h22,
          "payload survives full transition");

    send_request(46'h180, 8'h33);
    @(posedge ipclk);
    #1;
    check(dut.reqfifo_inst.write_count == 3, "no drop or duplicate");
    check(dut.reqfifo_inst.captured[0][7:0] == 8'h11 &&
          dut.reqfifo_inst.captured[1][7:0] == 8'h22 &&
          dut.reqfifo_inst.captured[2][7:0] == 8'h33,
          "request ordering and payload are exact");

    @(negedge ipclk);
    dut.reqfifo_inst.force_full = 1'b1;
    i_ip2reqfifo_new_req_ipclk = '0;
    i_ip2reqfifo_new_req_ipclk.write = 1'b1;
    i_ip2reqfifo_new_req_ipclk.writedata[7:0] = 8'h44;
    repeat (2) @(posedge ipclk);
    check(dut.reqfifo_inst.write_count == 3,
          "request presented while ready low is not accepted");
    @(negedge ipclk);
    i_ip2reqfifo_new_req_ipclk = '0;
    ipresetn = 1'b0;
    @(posedge ipclk);
    check(dut.write_or_read_active == 1'b0, "reset clears staged valid");
    $display("ALL MC REQUEST INPUT REGISTER TESTS PASSED");
    $finish;
end
```

The stub must model `wrfull`, `wrusedw`, `wrempty`, `rdempty`, and `q` with the
exact widths used by the production instance. It does not need to model CDC
reads because this test owns only the input register contract.

- [ ] **Step 2: Add the focused Verilator runner and static parameter check**

Create a runner using these sources and flags:

```python
ROOT = pathlib.Path(__file__).resolve().parents[1]
MC = ROOT / "hardware_test_design" / "common" / "mc_top"
VERILATOR = shutil.which("verilator") or \
    "/home/victoryang00/tools/verilator/bin/verilator"

package = (MC / "ddr_mc_top_common_pkg.sv").read_text(encoding="utf-8")
if package.count("localparam MCTOP_REG_ON_REQFIFO_INPUT_EN  = 1;") != 1:
    raise RuntimeError("production request-FIFO input register is not enabled")

with tempfile.TemporaryDirectory(prefix="mc-reqfifo-") as temporary:
    build = pathlib.Path(temporary) / "obj"
    subprocess.run([
        VERILATOR, "--binary", "--timing", "-Wall", "-Wno-fatal",
        "-DIA780I", "-DENABLE_1_SLICE",
        "--top-module", "tb_mc_reqfifo_input_register",
        "--Mdir", str(build),
        str(MC / "ddr_mc_top_common_pkg.sv"),
        str(MC / "mc_single_chan_cdc_reqfifo_ver2.sv"),
        str(MC / "tb" / "tb_mc_reqfifo_input_register.sv"),
    ], check=True, cwd=ROOT, env={**os.environ, "CCACHE_DISABLE": "1"})
    subprocess.run([str(build / "Vtb_mc_reqfifo_input_register")],
                   check=True, cwd=ROOT)
```

- [ ] **Step 3: Run the focused test and verify it fails before enabling**

Run: `python3 scripts/run_mc_reqfifo_input_register_test.py`

Expected: FAIL with `production request-FIFO input register is not enabled`.

- [ ] **Step 4: Preserve the user diff and enable only the parameter**

Inspect:

```bash
git diff -- hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv
```

Change only:

```systemverilog
localparam MCTOP_REG_ON_REQFIFO_INPUT_EN  = 1;
```

Do not stage the existing `IA780I` EMIF width hunk.

- [ ] **Step 5: Run the focused test and capture the backpressure failure**

Run: `python3 scripts/run_mc_reqfifo_input_register_test.py`

Expected with the current registered branch: the parameter check passes, then
the RTL test fails at `staged payload holds while full`. The current
unconditional payload capture writes zero while `wrfull` is asserted; this is
the red test for the stall-safe repair.

- [ ] **Step 6: Make the registered branch hold payload and valid while full**

In `gen_reg_reqfifo_input_on`, replace the unconditional data capture and the
separate hold-valid block with this behavior:

```systemverilog
logic request_present_ipclk;
assign request_present_ipclk =
    i_ip2reqfifo_new_req_ipclk.write |
    i_ip2reqfifo_new_req_ipclk.read;

always_ff @(posedge ipclk) begin
    if (!ipresetn) begin
        cdc_reqfifo_din_intf_ipclk <= '0;
        write_or_read_active <= 1'b0;
    end else if (!reqfifo_wrfull_ipclk) begin
        write_or_read_active <=
            o_mem_cntrl_ready_post_ram_init_ipclk && request_present_ipclk;
        if (o_mem_cntrl_ready_post_ram_init_ipclk && request_present_ipclk)
            cdc_reqfifo_din_intf_ipclk <= cdc_reqfifo_din_intf_comb;
        else
            cdc_reqfifo_din_intf_ipclk <= '0;
    end
end

assign reqfifo_wen_ipclk = write_or_read_active && !reqfifo_wrfull_ipclk;
```

Move the disabled branch's write-valid assignment into
`gen_reg_reqfifo_input_off` so it remains exactly:

```systemverilog
assign write_or_read_active =
    i_ip2reqfifo_new_req_ipclk.write |
    i_ip2reqfifo_new_req_ipclk.read;
assign reqfifo_wen_ipclk =
    write_or_read_active & o_mem_cntrl_ready_post_ram_init_ipclk;
```

Delete the second write-valid `generate` block entirely. This gives each
parameter branch one owner for data, valid, and `reqfifo_wen_ipclk`, and keeps
the disabled branch's behavior unchanged.

- [ ] **Step 7: Run the request test and lint the production module**

Run:

```bash
python3 scripts/run_mc_reqfifo_input_register_test.py
```

Expected: `ALL MC REQUEST INPUT REGISTER TESTS PASSED`.

- [ ] **Step 8: Stage only this task's hunks and commit**

Use interactive staging so the user-owned width hunk remains unstaged:

```bash
git add scripts/run_mc_reqfifo_input_register_test.py \
        hardware_test_design/common/mc_top/tb/tb_mc_reqfifo_input_register.sv \
        hardware_test_design/common/mc_top/mc_single_chan_cdc_reqfifo_ver2.sv
git add -p hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv
git diff --cached --check
git diff --cached -- hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv
git commit -m "rtl: register CXL request FIFO input safely"
```

Expected staged package diff: only `MCTOP_REG_ON_REQFIFO_INPUT_EN` changes from
`0` to `1`.

### Task 4: Make the K2 Key Schedule Synchronously Erasable and Immediately Unusable

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv:336-393,531-628`
- Modify: `hardware_test_design/common/rv64/aes_gcm_256.sv:154-166,338-395,400-540`
- Modify: `scripts/run_cxltee_security_rtl_tests.py:1-270`

- [ ] **Step 1: Add pre-edge denial and mid-expansion scrub assertions**

Extend `cancel_now()` before the zeroize edge:

```systemverilog
check({ctx, ": zeroize closes engine ready pre-edge"}, !ready);
check({ctx, ": zeroize makes key unusable pre-edge"},
      !dut.key_schedule_usable);
```

Add a dedicated mid-expansion test:

```systemverilog
task automatic test_zeroize_mid_key_expansion;
    @(negedge clk);
    key = ~KAT_KEY;
    key_valid = 1'b1;
    @(posedge clk);
    @(negedge clk);
    key_valid = 1'b0;
    repeat (2) @(posedge clk);
    check("mid-expansion test reached active schedule",
          dut.key_expand_active && dut.key_round > 4'd2);

    @(negedge clk);
    zeroize = 1'b1;
    #1;
    check("mid-expansion zeroize denies key before edge",
          !ready && !dut.key_schedule_usable);
    @(posedge clk);
    #1;
    check("mid-expansion zeroize clears schedule next edge",
          !dut.key_expanded && !dut.key_expand_active &&
          dut.key_round == '0 && dut.round_keys[0] == '0 &&
          dut.round_keys[14] == '0);
    @(negedge clk);
    zeroize = 1'b0;
    recover_and_rerun_nist("mid-expansion zeroize");
endtask
```

Call it from the initial test sequence. Retain all existing NIST encryption,
decryption, tag, bad-tag, response-stall, and cancellation cases.

- [ ] **Step 2: Add a structural test that rejects async key-schedule reset**

In `run_cxltee_security_rtl_tests.py`, add:

```python
def audit_aes_key_schedule_reset() -> None:
    source = (RV64 / "aes_gcm_256.sv").read_text(encoding="utf-8")
    marker = "// Key Expansion Logic"
    start = source.index(marker)
    end = source.index("// Main State Machine", start)
    block = source[start:end]
    if "always_ff @(posedge clk)" not in block:
        raise RuntimeError("AES key schedule is not synchronously clocked")
    if "negedge rst_n" in block:
        raise RuntimeError("AES key schedule retains asynchronous clear")
    for required in ("!rst_n || zeroize", "round_keys[i] <= '0",
                     "key_schedule_usable"):
        if required not in source:
            raise RuntimeError(f"AES key schedule contract missing {required}")
```

Call `audit_aes_key_schedule_reset()` before simulator discovery.

- [ ] **Step 3: Run the AES group and verify the new contract fails**

Run: `python3 scripts/run_cxltee_security_rtl_tests.py`

Expected: FAIL with `AES key schedule is not synchronously clocked`.

- [ ] **Step 4: Split synchronous erasure from public key usability**

Add:

```systemverilog
logic ready_q;
logic key_schedule_usable;

assign key_schedule_usable = rst_n && !zeroize && key_expanded;
assign ready = rst_n && !zeroize && ready_q;
```

Rename every procedural assignment to the public `ready` register as an
assignment to `ready_q`. Replace every condition that consumes round keys with
`key_schedule_usable`, including the `IDLE` start condition.

Make the key-expansion reset change as this exact mechanical diff; leave every
line of the expansion arithmetic below the priority chain unchanged:

```diff
-    always_ff @(posedge clk or negedge rst_n) begin
-        if (!rst_n) begin
+    always_ff @(posedge clk) begin
+        if (!rst_n || zeroize) begin
             key_expanded <= 1'b0;
             key_expand_active <= 1'b0;
             key_round <= 4'd0;
             for (int i = 0; i < 15; i++) round_keys[i] <= '0;
-        end else if (zeroize) begin
-            key_expanded <= 1'b0;
-            key_expand_active <= 1'b0;
-            key_round <= 4'd0;
-            for (int i = 0; i < 15; i++) round_keys[i] <= '0;
         end else if (key_valid) begin
```

The main FSM retains its asynchronous reset and synchronous zeroize priority;
only the key-schedule bank loses asynchronous clear. `ready` is now visibly low
as soon as reset or zeroize asserts, while the bank erases at the next clock.

- [ ] **Step 5: Run the full RTL suite**

Run:

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: all 22 RTL groups pass, including exact AES-256-GCM encryption,
decryption, tags, bad-tag rejection, zeroization, and rekey; trust-control lint
passes.

- [ ] **Step 6: Commit the AES lifecycle change**

```bash
git add hardware_test_design/common/rv64/aes_gcm_256.sv \
        hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv \
        scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: make K2 key schedule retimeable"
```

### Task 5: Integrate the New Focused Test into the Official Build

**Files:**
- Modify: `scripts/build_cxltee_sof.sh:20-75`
- Modify: `scripts/test_check_cxltee_ghash_timing.py:780-1110`

- [ ] **Step 1: Add a failing build-wrapper contract test**

Add to the wrapper tests:

```python
def test_build_runs_and_hashes_request_input_register_test(self) -> None:
    text = BUILD_SCRIPT.read_text(encoding="utf-8")
    name = "scripts/run_mc_reqfifo_input_register_test.py"
    self.assertIn(name, text)
    self.assertIn(f"python3 {name}", text)
```

- [ ] **Step 2: Run the wrapper test and verify it fails**

Run:

```bash
python3 -m unittest \
  scripts.test_check_cxltee_ghash_timing.FakeQuartusBuildTest.test_build_runs_and_hashes_request_input_register_test -v
```

Expected: FAIL because the focused runner is not yet in the wrapper.

- [ ] **Step 3: Run and hash the focused test before IP generation**

Add `scripts/run_mc_reqfifo_input_register_test.py` to the explicit
`security_input_hash()` list and add this preflight beside the RTL suite:

```bash
python3 scripts/run_mc_reqfifo_input_register_test.py
python3 scripts/run_cxltee_security_rtl_tests.py
```

- [ ] **Step 4: Run all offline gates**

Run:

```bash
python3 scripts/test_check_cxltee_ghash_timing.py
python3 scripts/run_mc_reqfifo_input_register_test.py
make -C firmware all
make -C firmware stage1-host-test runtime-host-test \
  runtime-layout-test stage1-runtime-image-test
python3 firmware/tools/check_runtime_elf.py firmware/runtime.elf
python3 scripts/check_secure_boot_wiring.py
python3 scripts/check_stage1_tcm.py
python3 scripts/check_secure_local_memory.py
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/check_secure_session_control.py
python3 scripts/check_cxltee_rocket_mmio.py
python3 scripts/update_cxltee_rocket_qsf.py --check
python3 scripts/check_one_slice_pin_contract.py
```

Expected: every command exits zero. The RTL suite still reports 22 groups; the
request-input test reports its separate pass banner.

- [ ] **Step 5: Commit official-build integration**

```bash
git add scripts/build_cxltee_sof.sh \
        scripts/test_check_cxltee_ghash_timing.py
git commit -m "build: gate registered CXL request ingress"
```

### Task 6: Run Fresh Seed 1 Through the Hard Gate

**Files:**
- Generated: `hardware_test_design/quartus_cxltee_20260816_seed1_retime.log`
- Generated: `hardware_test_design/quartus_cxltee_20260816_seed1_retime.status`
- Generated on pass: `hardware_test_design/signoff/seed-1/`

- [ ] **Step 1: Confirm no active Quartus process and record the input HEAD**

Run:

```bash
pgrep -af '[q]uartus_(ipgenerate|syn|fit|sta|asm)|[r]un_cxltee_two_seed_signoff'
git rev-parse HEAD
git status --short
```

Expected: no active build. Record the HEAD. The pre-existing user changes may
remain dirty but must be included consistently in the build input hash.

- [ ] **Step 2: Launch seed 1 detached with both `nohup` and `setsid`**

Run:

```bash
nohup setsid env CXLTEE_FITTER_SEED=1 \
  bash scripts/run_detached_cxltee_build.sh \
  /home/5iri/ia780i_type2_vortex \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260816_seed1_retime.log \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260816_seed1_retime.status \
  > /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260816_seed1_retime.launch.log \
  2>&1 < /dev/null &
```

Expected: the status file reaches `state=running` and the process survives the
launching shell.

- [ ] **Step 3: Monitor without starting another build**

Run periodically:

```bash
tail -n 40 hardware_test_design/quartus_cxltee_20260816_seed1_retime.status
tail -n 100 hardware_test_design/quartus_cxltee_20260816_seed1_retime.log
pgrep -af '[q]uartus_(ipgenerate|syn|fit|sta|asm)|[r]un_cxltee_two_seed_signoff'
```

Expected stage order: preflight, IP generation, synthesis, exact RAM proof,
fitter, fitted hierarchy, TimeQuest/UCP, structure/timing gate, assembler.

- [ ] **Step 4: Apply the hard decision gate**

On completion, run:

```bash
tail -n 20 hardware_test_design/quartus_cxltee_20260816_seed1_retime.status
tail -n 160 hardware_test_design/quartus_cxltee_20260816_seed1_retime.log
test -d hardware_test_design/signoff/seed-1
```

Expected pass evidence:

```text
state=passed
CXLTEE_UCP allowed_virtual_ports=5 setup_pairs=7 hold_pairs=7 unexpected=0
CXLTEE_GHASH residual_ghash_recurrences=0
CXLTEE_GHASH_TIMING_GATE=PASS
CXLTEE_SIGNOFF_SEED=1 PASS
```

Also require setup/recovery `>= +0.200 ns`, hold/removal `>= 0`, all routing
demands `<=100%`, and no K2 `HAS_ASYNCH_CLEAR` violation. If any gate fails,
do not launch seed 17; diagnose the new worst paths and amend the design before
adding floorplanning or exceptions.

### Task 7: Run Independent Seed 17 and Verify the Fresh SOFs

**Files:**
- Generated: `hardware_test_design/quartus_cxltee_20260816_seed17_retime.log`
- Generated: `hardware_test_design/quartus_cxltee_20260816_seed17_retime.status`
- Generated on pass: `hardware_test_design/signoff/seed-17/`

- [ ] **Step 1: Revalidate seed 1 before launch**

Run:

```bash
(cd hardware_test_design/signoff/seed-1 && sha256sum -c sha256sum.txt)
```

Expected: every seed-1 artifact reports `OK`. The seed-17 wrapper performs its
own second revalidation before starting Quartus.

- [ ] **Step 2: Launch only seed 17 detached**

Run:

```bash
nohup setsid env CXLTEE_FITTER_SEED=17 \
  bash scripts/run_detached_cxltee_build.sh \
  /home/5iri/ia780i_type2_vortex \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260816_seed17_retime.log \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260816_seed17_retime.status \
  > /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260816_seed17_retime.launch.log \
  2>&1 < /dev/null &
```

Expected: the wrapper first prints `CXLTEE_SIGNOFF_SEED=1 REVALIDATE`, then
builds seed 17.

- [ ] **Step 3: Verify both archives and distinct SOFs**

Run after `state=passed`:

```bash
(cd hardware_test_design/signoff/seed-1 && sha256sum -c sha256sum.txt)
(cd hardware_test_design/signoff/seed-17 && sha256sum -c sha256sum.txt)
sha256sum hardware_test_design/signoff/seed-1/cxltyp2_ed.sof \
          hardware_test_design/signoff/seed-17/cxltyp2_ed.sof
rg 'CXLTEE_SECURITY_INPUT_HASH|CXLTEE_FITTER_SEED|CXLTEE_SOF=' \
  hardware_test_design/signoff/seed-{1,17}/metadata.txt
```

Expected: both manifests pass; the two security-input hashes match; the fitter
seeds are `1` and `17`; the two SOF hashes differ; both timing/UCP gates pass.

- [ ] **Step 4: Record the final proof boundary**

Report the two archive paths, SOF hashes, exact timing slacks, peak routing
demands, ALM use, secure-M20K rows, and K2-retiming evidence. State separately
that this is offline build/signoff proof: flashing, CXL enumeration, HDM mapping,
GPU DMA, and workload acceptance remain live-board gates.

Do not create a completion commit for generated Quartus reports or SOFs unless
the repository policy explicitly tracks those artifacts.
