#!/usr/bin/env python3
"""Independent NVIDIA 590.48.01 KDF oracle. Uses deterministic test keys only.

Default: Python HMAC/SHA-256 versus compiled firmware C. --nvidia-header also
checks ID/label mapping against the hash-pinned original NVIDIA header compiled
as a separate program. No GPU, network, deployed keys or admission bypass.
"""
import argparse
import ctypes as C
import hashlib
import hmac
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

LABELS = {
    0x00000: b"cpu_gsp_locked_rpc",
    0x00001: b"gsp_cpu_locked_rpc",
    0x00002: b"cpu_gsp_dma",
    0x00003: b"gsp_cpu_dma",
    0x00005: b"gsp_cpu_replayable_fault",
    0x00007: b"gsp_cpu_non_replayable_fault",
    0x0000A: b"cpu_gsp_nvle_p2p_wrapping",
    0x10000: b"cpu_sec2_data_user",
    0x10001: b"cpu_sec2_hmac_user",
    0x10002: b"cpu_sec2_data_kernel",
    0x10003: b"cpu_sec2_hmac_kernel",
    0x10004: b"cpu_sec2_data_scrubber",
    0x10005: b"cpu_sec2_hmac_scrubber",
}
VENDOR_HEADER_SHA256 = "7494454ab733a89eeb15065c382eebe3594a7b0229a1d54cbd728ee06dfb2942"
U8 = C.c_ubyte
KEY = U8 * 32


class Seed(C.Structure):
    _fields_ = [("seed", KEY), ("generation", C.c_uint64)]


def expand(prk, label):
    # One SHA-256 output block; no Extract and no label NUL.
    return hmac.new(prk, label + b"\x01", hashlib.sha256).digest()


def vendor_labels(header, temp, cc):
    if hashlib.sha256(header.read_bytes()).hexdigest() != VENDOR_HEADER_SHA256:
        raise ValueError("NVIDIA reference header does not match pinned 590.48.01")
    source = temp / "vendor.c"
    source.write_text('''#include <stdint.h>
#include <stdio.h>
typedef uint32_t NvU32;
typedef uint16_t NvU16;
#include "cc_keystore.h"
int main(void) {
    for (unsigned space = 0; space != 2; ++space)
        for (unsigned local = 0; local != 16; ++local) {
            unsigned id = CC_GKEYID_GEN(space, local);
            const char *label = CC_GKEYID_GET_STR(id);
            if (label) printf("%u %s\\n", id, label);
        }
    return 0;
}
''')
    exe = temp / "vendor"
    subprocess.run(cc + ["-std=c11", "-Wall", "-Wextra", "-Werror", "-I", str(header.parent),
                         str(source), "-o", str(exe)], check=True)
    output = subprocess.check_output([str(exe)], text=True)
    actual = {int(line.split()[0]): line.split()[1].encode() for line in output.splitlines()}
    assert actual == LABELS, "NVIDIA ID/label mapping differs from independent oracle"


def check(lib):
    ptr = C.POINTER(U8)
    lib.cc_rm_global_key_label.argtypes = [C.c_uint32]
    lib.cc_rm_global_key_label.restype = C.c_char_p
    for name in ("cc_rm_derive_global_key", "cc_rm_update_global_key"):
        fn = getattr(lib, name)
        fn.argtypes, fn.restype = [ptr, C.c_uint32, ptr], C.c_int
    lib.cc_keyseed_init.argtypes = [ptr, C.POINTER(Seed)]
    lib.cc_keyseed_next.argtypes = [C.POINTER(Seed), ptr, ptr]
    lib.cc_keyseed_wipe.argtypes = [C.POINTER(Seed)]
    lib.cc_keyseed_wipe.restype = None
    checks = 0
    for ident, label in LABELS.items():
        assert lib.cc_rm_global_key_label(ident) == label
        checks += 1
    for index in range(32):
        master = hashlib.sha256(b"CXLTEE-RM-KDF-TEST" + index.to_bytes(4, "little")).digest()
        source = KEY.from_buffer_copy(master)
        for ident, label in LABELS.items():
            out = KEY()
            expected = expand(master, label)
            assert lib.cc_rm_derive_global_key(source, ident, out) == 0
            assert bytes(out) == expected and bytes(source) == master
            alias = KEY.from_buffer_copy(master)
            assert lib.cc_rm_derive_global_key(alias, ident, alias) == 0
            assert bytes(alias) == expected
            checks += 2
            for _ in range(4):
                old = KEY.from_buffer_copy(expected)
                expected = expand(hashlib.sha256(expected).digest(), label)
                before = bytes(old)
                assert lib.cc_rm_update_global_key(old, ident, out) == 0
                assert bytes(out) == expected and bytes(old) == before
                assert lib.cc_rm_update_global_key(alias, ident, alias) == 0
                assert bytes(alias) == expected
                checks += 2
        state = Seed()
        assert lib.cc_keyseed_init(source, C.byref(state)) == 0
        seed = expand(master, b"ce_channel")
        assert bytes(state.seed) == seed and state.generation == 0
        for generation in range(1, 65):
            h2d, d2h = KEY(), KEY()
            assert lib.cc_keyseed_next(C.byref(state), h2d, d2h) == 0
            assert bytes(h2d) == expand(seed, b"update_key1")
            assert bytes(d2h) == expand(seed, b"update_key2")
            seed = expand(seed, b"update_keyseeed")
            assert bytes(state.seed) == seed and state.generation == generation
            checks += 3
        lib.cc_keyseed_wipe(C.byref(state))
        assert bytes(state) == bytes(C.sizeof(state))
        assert lib.cc_keyseed_next(C.byref(state), h2d, d2h) == 10  # CC_ERR_STATE
        assert bytes(h2d) == bytes(32) and bytes(d2h) == bytes(32)
        checks += 1

    # Reserved GSP slots, invalid local IDs, Hopper LCE space and upper bits.
    invalid = [4, 6, 8, 9, 11, 12, 0x10006, 0x1FFFF, 0x20000, 0x10000000, 0xFFFFFFFF]
    for ident in invalid:
        assert lib.cc_rm_global_key_label(ident) is None
        for name in ("cc_rm_derive_global_key", "cc_rm_update_global_key"):
            out = KEY(*([0xA5] * 32))
            assert getattr(lib, name)(source, ident, out) == 6  # CC_ERR_UNSUPPORTED
            assert bytes(out) == bytes(32)
            checks += 1
    for name in ("cc_rm_derive_global_key", "cc_rm_update_global_key"):
        out = KEY(*([0xA5] * 32))
        assert getattr(lib, name)(None, 0, out) == 1
        assert bytes(out) == bytes(32)
        assert getattr(lib, name)(source, 0, None) == 1
        checks += 2
    return checks


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--nvidia-header", type=Path)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    bear = root.parent / "gpu_verifier/third_party/BearSSL"
    cc = shlex.split(os.environ.get("CC_HOST", "cc"))
    with tempfile.TemporaryDirectory(prefix="cxltee-rm-kdf-") as directory:
        temp = Path(directory)
        if args.nvidia_header:
            vendor_labels(args.nvidia_header.resolve(), temp, cc)
            print("Pinned NVIDIA 590.48.01 header: 13 ID/label mappings match")
        shared = temp / "kdf.so"
        sources = [root / "src" / name for name in ("cc_hkdf.c", "cc_kdf.c")]
        adapter = root / "src/cc_rm_kdf.c"
        if adapter.exists():
            sources.append(adapter)
        subprocess.run(cc + ["-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-shared", "-fPIC",
                             "-I", str(root / "include"), "-I", str(bear / "inc")]
                       + [str(p) for p in sources] + [str(bear / "build/libbearssl.a"), "-o", str(shared)],
                       check=True)
        count = check(C.CDLL(str(shared)))
        print(f"RM KDF oracle PASS: {count} checks; 13 globals, 4 updates, 2048 CE channels; SOFTWARE ONLY")


if __name__ == "__main__":
    main()
