#!/usr/bin/env python3
"""Bounded CUDA registration probe. No DAX payload reads or writes."""

import ctypes, json, mmap, os
from pathlib import Path
import torch


def main():
    result = {
        "scope": "CUDA registration only; no payload or authentication proof",
        "payload_accessed": False,
        "attempts": [],
    }
    torch.cuda.init()
    fd = os.open("/dev/dax6.0", os.O_RDWR)
    mapping = mmap.mmap(
        fd, 2 << 20, flags=mmap.MAP_SHARED, prot=mmap.PROT_READ | mmap.PROT_WRITE
    )
    anchor = ctypes.c_ubyte.from_buffer(mapping)
    ptr = ctypes.addressof(anchor)
    cuda = ctypes.CDLL(
        "/home/jcsu/Dev/nvclc/.venv/lib/python3.13/site-packages/nvidia/cu13/lib/libcudart.so.13"
    )
    cuda.cudaHostRegister.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_uint]
    cuda.cudaHostUnregister.argtypes = [ctypes.c_void_p]
    cuda.cudaGetErrorString.argtypes = [ctypes.c_int]
    cuda.cudaGetErrorString.restype = ctypes.c_char_p
    try:
        for flags in [0, 4]:
            rc = cuda.cudaHostRegister(ptr, 2 << 20, flags)
            record = {
                "flags": flags,
                "status": rc,
                "message": cuda.cudaGetErrorString(rc).decode(),
            }
            result["attempts"].append(record)
            if rc == 0:
                code = cuda.cudaHostUnregister(ptr)
                record["unregister_status"] = code
                if code:
                    raise RuntimeError("Registration cleanup failed")
                break
    finally:
        del anchor
        mapping.close()
        os.close(fd)
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
