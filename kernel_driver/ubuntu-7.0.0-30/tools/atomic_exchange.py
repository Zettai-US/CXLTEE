#!/usr/bin/python3
"""Atomically exchange two existing, same-filesystem directories."""

from __future__ import annotations

import ctypes
import errno
import os
import stat
import sys
from pathlib import Path


AT_FDCWD = -100
RENAME_EXCHANGE = 2


def fail(message: str) -> "NoReturn":
    print(f"FAIL: {message}", file=sys.stderr)
    raise SystemExit(1)


def checked_directory(value: str) -> bytes:
    path = Path(value)
    if not path.is_absolute():
        fail(f"exchange path is not absolute: {path}")
    try:
        metadata = os.lstat(path)
    except OSError as error:
        fail(f"cannot inspect exchange path {path}: {error}")
    if not stat.S_ISDIR(metadata.st_mode) or stat.S_ISLNK(metadata.st_mode):
        fail(f"exchange path is not a real directory: {path}")
    return os.fsencode(path)


def main() -> int:
    if len(sys.argv) != 3:
        fail(f"usage: {Path(sys.argv[0]).name} LEFT RIGHT")
    left = checked_directory(sys.argv[1])
    right = checked_directory(sys.argv[2])

    libc = ctypes.CDLL(None, use_errno=True)
    renameat2 = getattr(libc, "renameat2", None)
    if renameat2 is None:
        fail("libc does not expose renameat2; atomic publication is unavailable")
    renameat2.argtypes = (
        ctypes.c_int, ctypes.c_char_p, ctypes.c_int, ctypes.c_char_p,
        ctypes.c_uint,
    )
    renameat2.restype = ctypes.c_int
    if renameat2(AT_FDCWD, left, AT_FDCWD, right, RENAME_EXCHANGE) != 0:
        error = ctypes.get_errno()
        if error in (errno.ENOSYS, errno.EINVAL, errno.EXDEV):
            fail(f"atomic directory exchange is unsupported: {os.strerror(error)}")
        fail(f"atomic directory exchange failed: {os.strerror(error)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
