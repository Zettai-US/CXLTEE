# Repository Guidelines

## Project Structure & Module Organization
- `relelase/Makefile` — entry point for generating the CXL example design and QSYS/IP artifacts.
- `relelase/qsys/` — Quartus/Platform Designer project: `rv64_qsys.qsys`, `rv64_qsys.qpf`, `rv64_qsys.qsf`, plus IP and board metadata.
- `relelase/tcl/` — generation scripts (e.g., `intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl`).
- `relelase/patches/` — patches applied to vendor/example collateral.
- `relelase/dni`, `relelase/qdb` — device and database assets used by the toolchain.
- Generated outputs appear under `relelase/intel_rtile_cxl_top_cxltyp2_ed_example_design/`.

## Build, Test, and Development Commands
- Set Quartus install path: `export QTS=/path/to/quartus_pro_24.1` (must contain `qsys/bin`).
- Generate IP and example design:
  - `make -C relelase intel_rtile_cxl_top_cxltyp2_ed.ip`
  - `make -C relelase intel_rtile_cxl_top_cxltyp2_ed_example_design/intel_rtile_cxl_top_0_ed/hardware_test_design/cxltyp2_ed.sv`
- Clean generated artifacts: `make -C relelase clean`.
- Direct tool use (advanced):
  - `${QTS}/qsys/bin/qsys-script --script=intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl`
  - `${QTS}/qsys/bin/qsys-generate <system>.ip --part=AGIB027R29A1E2VR3 -ed=all`

## Coding Style & Naming Conventions
- TCL: 2‑space indent; one command per line; `lower_snake_case` vars/procs; scripts idempotent and non-interactive.
- SystemVerilog: 2‑space indent; modules/nets `lower_snake_case`; params/consts `UPPER_SNAKE_CASE`; keep lines ≤ 100 cols.
- Filenames: prefer `lower_snake_case` with clear suffixes (e.g., `_genqsys.tcl`).

## Testing Guidelines
- Regeneration is the smoke test: run the Makefile targets above and verify zero tool errors/warnings of severity “Error”.
- If editing `rv64_qsys.qsys`, re-open in Platform Designer and validate upgrades before committing.
- Avoid committing transient Quartus outputs; rely on `make clean` to reset state.

## Commit & Pull Request Guidelines
- Commits: concise, imperative present tense (e.g., "update tcl flow", "correct board id"). Group related changes per commit.
- PRs: include purpose, tool versions (Quartus/QSYS), exact commands run, and any resulting output paths; attach screenshots for GUI-only validations.
- Link related issues and call out any changes to generated file sets.

## Security & Configuration Tips
- Do not commit licenses, machine-specific settings, or absolute paths.
- Keep `QTS` in your shell profile; prefer relative paths inside scripts.
