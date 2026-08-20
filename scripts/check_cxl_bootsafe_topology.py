#!/usr/bin/env python3
"""Compatibility entry point for the IA-780i CXL bootable-shell gate."""

from __future__ import annotations

import sys

from check_cxl_preflash_gate import main


if __name__ == "__main__":
    sys.exit(main())
