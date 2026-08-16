#!/usr/bin/env python3
"""Run the focused stall-safe mc_top request-input register test."""

from __future__ import annotations

import os
import pathlib
import shutil
import subprocess
import tempfile


ROOT = pathlib.Path(__file__).resolve().parents[1]
MC = ROOT / "hardware_test_design" / "common" / "mc_top"
VERILATOR = shutil.which("verilator") or \
    "/home/victoryang00/tools/verilator/bin/verilator"


def main() -> int:
    package = (MC / "ddr_mc_top_common_pkg.sv").read_text(encoding="utf-8")
    required = "localparam MCTOP_REG_ON_REQFIFO_INPUT_EN  = 1;"
    if package.count(required) != 1:
        raise RuntimeError(
            "production request-FIFO input register is not enabled"
        )

    with tempfile.TemporaryDirectory(prefix="mc-reqfifo-") as temporary:
        build = pathlib.Path(temporary) / "obj"
        subprocess.run(
            [
                VERILATOR,
                "--binary",
                "--timing",
                "-Wall",
                "-Wno-fatal",
                "-DIA780I",
                "-DENABLE_1_SLICE",
                "--top-module",
                "tb_mc_reqfifo_input_register",
                "--Mdir",
                str(build),
                str(MC / "ddr_mc_top_common_pkg.sv"),
                str(MC / "mc_single_chan_cdc_reqfifo_ver2.sv"),
                str(MC / "tb" / "tb_mc_reqfifo_input_register.sv"),
            ],
            check=True,
            cwd=ROOT,
            env={**os.environ, "CCACHE_DISABLE": "1"},
        )
        subprocess.run(
            [str(build / "Vtb_mc_reqfifo_input_register")],
            check=True,
            cwd=ROOT,
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
