#!/usr/bin/env python3
"""Fail closed unless verified runtime and workspace stay off the CXL path."""

from pathlib import Path
import re


def require(text: str, needle: str, filename: str, errors: list[str]) -> None:
    if needle not in text:
        errors.append(f"{filename}: missing {needle!r}")


def require_intercept(
    text: str, selector: str, suppressed_signal: str, errors: list[str]
) -> None:
    pattern = re.compile(
        rf"if\s*\(\s*{re.escape(selector)}\s*\)\s*begin"
        rf"(?P<body>.*?)\n\s*end",
        re.DOTALL,
    )
    match = pattern.search(text)
    if not match:
        errors.append(f"rv64_cxl_top.sv: no unconditional {selector} intercept")
        return
    required = f"{suppressed_signal} = 1'b0;"
    if required not in match.group("body"):
        errors.append(
            f"rv64_cxl_top.sv: {selector} does not suppress {suppressed_signal}"
        )


def main() -> int:
    errors: list[str] = []
    module_path = Path(
        "hardware_test_design/common/rv64/rv64_secure_local_ram.sv"
    )
    block_ram_path = Path(
        "hardware_test_design/common/rv64/rv64_m20k_ram.sv"
    )
    top_path = Path("hardware_test_design/common/rv64/rv64_cxl_top.sv")
    qsf_path = Path("hardware_test_design/cxltyp2_ed.qsf")
    for path in (module_path, block_ram_path, top_path, qsf_path):
        if not path.is_file():
            errors.append(f"missing required file: {path}")
    if errors:
        print("\n".join(errors))
        return 1

    module = module_path.read_text(encoding="utf-8")
    top = top_path.read_text(encoding="utf-8")
    qsf = qsf_path.read_text(encoding="utf-8")

    for needle in (
        "rv64_m20k_ram",
        "s_axi_arprot[2]",
        "write_locked <= 1'b1",
        "(!exec_enable && !write_locked)",
        "EXECUTABLE && exec_allowed",
        "write_selected = write_active || s_axi_bvalid",
        "read_selected = s_axi_rvalid",
    ):
        require(module, needle, str(module_path), errors)

    for needle in (
        "RUNTIME_BASE = 35'h0_8004_0000",
        "RUNTIME_END  = 35'h0_8008_0000",
        "WORKSPACE_BASE = 35'h0_8008_0000",
        "WORKSPACE_END  = 35'h0_8009_0000",
        ".EXECUTABLE(1'b1)",
        ".LOCK_WRITES_ON_EXEC(1'b1)",
        ".EXECUTABLE(1'b0)",
        ".LOCK_WRITES_ON_EXEC(1'b0)",
        ".s_axi_arprot(private_ar_prot)",
        "runtime_write_selected",
        "workspace_write_selected",
        "runtime_read_selected",
        "workspace_read_selected",
        ".s_axi_awvalid(private_aw_valid && private_aw_is_stage1",
        ".s_axi_arvalid(private_ar_valid && private_ar_is_stage1",
        ".s_axi_awvalid(private_aw_valid && private_aw_is_runtime",
        ".s_axi_arvalid(private_ar_valid && private_ar_is_runtime",
        ".s_axi_awvalid(private_aw_valid && private_aw_is_workspace",
        ".s_axi_arvalid(private_ar_valid && private_ar_is_workspace",
        "wc_awvalid = rocket_aw_valid && !aw_is_private;",
        "wc_arvalid = rocket_ar_valid && !ar_is_private;",
    ):
        require(top, needle, str(top_path), errors)

    require(
        qsf,
        "common/rv64/rv64_secure_local_ram.sv",
        str(qsf_path),
        errors,
    )
    require(
        qsf,
        "common/rv64/rv64_m20k_ram.sv",
        str(qsf_path),
        errors,
    )

    if errors:
        print("\n".join(errors))
        return 1
    print(
        "secure-local-memory: PASS runtime=0x80040000..0x80080000 "
        "workspace=0x80080000..0x80090000"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
