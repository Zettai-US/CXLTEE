#!/usr/bin/env python3
"""Reclassify one X14SBI-F CEDT CFMWS for CXL Type-2 device memory."""

import argparse
import struct
from pathlib import Path


ACPI_HEADER_SIZE = 36
CEDT_TYPE_CHBS = 0
CEDT_TYPE_CFMWS = 1
CHBS_SIZE = 32
CFMWS_MIN_SIZE = 40
CXL11_RCH = 0
CXL20_VH = 1
CXL11_RCRB_LENGTH = 0x2000
CXL20_CHBCR_LENGTH = 0x10000
HOSTONLY_VOLATILE = 0x0006
DEVMEM_VOLATILE = 0x0005
X14SBI_F_CEDT_IDENTITY = (
    b"SUPERM"
    b"A M I \x00\x00"
    b"\x09\x20\x07\x01"
    b"AMI "
    b"\x28\x06\x23\x20"
)


def patch_cedt(
    data: bytes,
    *,
    base: int,
    target_uid: int,
    expected_size: int,
    expected_chbs_base: int,
    upgrade_oem_revision: bool = False,
    revert_invalid_rch_override: bool = False,
) -> bytes:
    if len(data) < ACPI_HEADER_SIZE or data[:4] != b"CEDT":
        raise ValueError("input is not a CEDT ACPI table")

    if data[10:36] != X14SBI_F_CEDT_IDENTITY:
        raise ValueError("CEDT firmware identity mismatch for the X14SBI-F live table")

    table_length = struct.unpack_from("<I", data, 4)[0]
    if table_length != len(data):
        raise ValueError(
            f"CEDT length mismatch: header={table_length} file={len(data)}"
        )
    if sum(data) & 0xFF:
        raise ValueError("input has an invalid ACPI checksum")

    cfmws_matches = []
    chbs_matches = []
    offset = ACPI_HEADER_SIZE
    while offset < table_length:
        if table_length - offset < 4:
            raise ValueError(f"truncated CEDT subtable header at 0x{offset:x}")
        subtable_type, _, subtable_length = struct.unpack_from("<BBH", data, offset)
        if subtable_length < 4 or offset + subtable_length > table_length:
            raise ValueError(f"invalid CEDT subtable length at 0x{offset:x}")

        if subtable_type == CEDT_TYPE_CHBS:
            if subtable_length != CHBS_SIZE:
                raise ValueError(f"unexpected CHBS size at 0x{offset:x}")
            uid = struct.unpack_from("<I", data, offset + 4)[0]
            if uid == target_uid:
                chbs_matches.append(offset)
        elif subtable_type == CEDT_TYPE_CFMWS:
            if subtable_length < CFMWS_MIN_SIZE:
                raise ValueError(f"truncated CFMWS at 0x{offset:x}")
            window_base = struct.unpack_from("<Q", data, offset + 8)[0]
            window_size = struct.unpack_from("<Q", data, offset + 16)[0]
            interleave_members = data[offset + 24]
            first_target = struct.unpack_from("<I", data, offset + 36)[0]
            if (
                window_base == base
                and window_size == expected_size
                and interleave_members == 0
                and first_target == target_uid
            ):
                cfmws_matches.append(offset)

        offset += subtable_length

    if offset != table_length or len(cfmws_matches) != 1:
        raise ValueError(
            "expected exactly one matching CFMWS "
            f"(base=0x{base:x}, size=0x{expected_size:x}, target={target_uid}, ways=1); "
            f"found {len(cfmws_matches)}"
        )
    if len(chbs_matches) != 1:
        raise ValueError(
            f"expected exactly one CHBS for UID {target_uid}; found {len(chbs_matches)}"
        )

    chbs_offset = chbs_matches[0]
    chbs_base = struct.unpack_from("<Q", data, chbs_offset + 16)[0]
    chbs_version = struct.unpack_from("<I", data, chbs_offset + 8)[0]
    chbs_length = struct.unpack_from("<Q", data, chbs_offset + 24)[0]
    if chbs_base != expected_chbs_base:
        raise ValueError(
            f"CHBS UID {target_uid} base mismatch: expected 0x{expected_chbs_base:x}, "
            f"found 0x{chbs_base:x}"
        )
    expected_chbs = (CXL20_VH, CXL20_CHBCR_LENGTH)
    invalid_override = (CXL11_RCH, CXL11_RCRB_LENGTH)
    if revert_invalid_rch_override:
        if (chbs_version, chbs_length) != invalid_override:
            raise ValueError(
                "RCH override recovery requested, but CHBS is not the exact "
                "invalid CXL1.1/0x2000 override"
            )
    elif (chbs_version, chbs_length) != expected_chbs:
        raise ValueError(
            f"CHBS UID {target_uid} is not the expected CXL2.0 VH host: "
            f"version={chbs_version} length=0x{chbs_length:x}"
        )

    cfmws_offset = cfmws_matches[0]
    restrictions = struct.unpack_from("<H", data, cfmws_offset + 32)[0]
    if restrictions not in (HOSTONLY_VOLATILE, DEVMEM_VOLATILE):
        raise ValueError(
            f"expected restrictions 0x{HOSTONLY_VOLATILE:04x} or "
            f"0x{DEVMEM_VOLATILE:04x}, "
            f"found 0x{restrictions:04x}"
        )

    patched = bytearray(data)
    if revert_invalid_rch_override:
        struct.pack_into("<I", patched, chbs_offset + 8, CXL20_VH)
        struct.pack_into("<Q", patched, chbs_offset + 24, CXL20_CHBCR_LENGTH)
    struct.pack_into("<H", patched, cfmws_offset + 32, DEVMEM_VOLATILE)
    if upgrade_oem_revision:
        oem_revision = struct.unpack_from("<I", patched, 24)[0]
        if oem_revision == 0xFFFFFFFF:
            raise ValueError("cannot increment the CEDT OEM revision")
        struct.pack_into("<I", patched, 24, oem_revision + 1)
    patched[9] = 0
    patched[9] = (-sum(patched)) & 0xFF
    return bytes(patched)


def parse_int(value: str) -> int:
    return int(value, 0)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--base", type=parse_int, required=True)
    parser.add_argument("--size", type=parse_int, required=True)
    parser.add_argument("--target-uid", type=parse_int, required=True)
    parser.add_argument("--chbs-base", type=parse_int, required=True)
    parser.add_argument(
        "--upgrade-oem-revision",
        action="store_true",
        help="increment OEM revision so Linux upgrades the matching BIOS table",
    )
    parser.add_argument(
        "--revert-invalid-rch-override",
        action="store_true",
        help="recover only the exact invalid CXL1.1/0x2000 UID override",
    )
    args = parser.parse_args()

    original = args.input.read_bytes()
    patched = patch_cedt(
        original,
        base=args.base,
        target_uid=args.target_uid,
        expected_size=args.size,
        expected_chbs_base=args.chbs_base,
        upgrade_oem_revision=args.upgrade_oem_revision,
        revert_invalid_rch_override=args.revert_invalid_rch_override,
    )
    args.output.write_bytes(patched)
    print(
        f"validated CHBS UID {args.target_uid}: CXL2.0/VH, "
        f"base=0x{args.chbs_base:x}; patched CFMWS base=0x{args.base:x} "
        f"size=0x{args.size:x} restrictions=0x0006->0x0005"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
