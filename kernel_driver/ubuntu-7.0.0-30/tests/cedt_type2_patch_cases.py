#!/usr/bin/env python3

import importlib.util
import struct
import tempfile
import unittest
from pathlib import Path


TOOL = Path(__file__).resolve().parents[1] / "tools" / "patch_cedt_type2.py"


def load_tool():
    spec = importlib.util.spec_from_file_location("patch_cedt_type2", TOOL)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"cannot load {TOOL}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def cfmws(base, size, restrictions, target):
    return struct.pack(
        "<BBHIQQBBHIHHI",
        1,  # CFMWS subtable
        0,
        40,
        0,
        base,
        size,
        0,  # one interleave member
        0,
        0,
        0,
        restrictions,
        0,
        target,
    )


def chbs(uid, version=1, base=0xA2BF0000, length=0x10000):
    return struct.pack(
        "<BBHIIIQQ",
        0,  # CHBS subtable
        0,
        32,
        uid,
        version,
        0,
        base,
        length,
    )


def cedt(*subtables):
    body = b"".join(subtables)
    table = bytearray(
        struct.pack(
            "<4sIBB6s8sI4sI",
            b"CEDT",
            36 + len(body),
            1,
            0,
            b"SUPERM",
            b"A M I \0\0",
            0x01072009,
            b"AMI ",
            0x20230628,
        )
        + body
    )
    table[9] = (-sum(table)) & 0xFF
    return bytes(table)


class CedtType2PatchCases(unittest.TestCase):
    def test_patches_only_uid3_window_and_acpi_checksum(self):
        tool = load_tool()
        original = cedt(
            chbs(3),
            cfmws(0x2080000000, 0x1FD40000000, 0x0006, 3),
            cfmws(0x21DC0000000, 0x1FD40000000, 0x0006, 0x13),
        )

        patched = tool.patch_cedt(
            original,
            base=0x2080000000,
            target_uid=3,
            expected_size=0x1FD40000000,
            expected_chbs_base=0xA2BF0000,
        )

        self.assertEqual(sum(patched) & 0xFF, 0)
        self.assertEqual(struct.unpack_from("<I", patched, 36 + 8)[0], 1)
        self.assertEqual(struct.unpack_from("<Q", patched, 36 + 24)[0], 0x10000)
        cfmws_offset = 36 + 32
        self.assertEqual(struct.unpack_from("<H", patched, cfmws_offset + 32)[0], 0x0005)
        changed = {i for i, pair in enumerate(zip(original, patched)) if pair[0] != pair[1]}
        self.assertEqual(
            changed,
            {9, cfmws_offset + 32},
        )

    def test_rejects_host_window_with_unexpected_geometry(self):
        tool = load_tool()
        original = cedt(
            chbs(3), cfmws(0x2080000000, 0x100000000, 0x0006, 3)
        )

        with self.assertRaisesRegex(ValueError, "exactly one matching CFMWS"):
            tool.patch_cedt(
                original,
                base=0x2080000000,
                target_uid=3,
                expected_size=0x1FD40000000,
                expected_chbs_base=0xA2BF0000,
            )

    def test_accepts_already_type2_while_validating_chbs(self):
        tool = load_tool()
        original = cedt(
            chbs(3), cfmws(0x2080000000, 0x1FD40000000, 0x0005, 3)
        )

        patched = tool.patch_cedt(
            original,
            base=0x2080000000,
            target_uid=3,
            expected_size=0x1FD40000000,
            expected_chbs_base=0xA2BF0000,
        )

        self.assertEqual(struct.unpack_from("<I", patched, 36 + 8)[0], 1)
        self.assertEqual(struct.unpack_from("<Q", patched, 36 + 24)[0], 0x10000)
        self.assertEqual(struct.unpack_from("<H", patched, 36 + 32 + 32)[0], 0x0005)

    def test_rejects_mixed_restrictions(self):
        tool = load_tool()
        for restrictions in (0x0007, 0x0002):
            with self.subTest(restrictions=restrictions):
                original = cedt(
                    chbs(3),
                    cfmws(0x2080000000, 0x1FD40000000, restrictions, 3),
                )
                with self.assertRaisesRegex(ValueError, "expected restrictions 0x0006 or 0x0005"):
                    tool.patch_cedt(
                        original,
                        base=0x2080000000,
                        target_uid=3,
                        expected_size=0x1FD40000000,
                        expected_chbs_base=0xA2BF0000,
                    )

    def test_rejects_chbs_with_unexpected_mode_or_geometry(self):
        tool = load_tool()
        cases = (
            chbs(3, version=1, length=0x2000),
            chbs(3, version=0, length=0x10000),
            chbs(3, base=0xA2BE0000),
        )
        for bad_chbs in cases:
            with self.subTest(chbs=bad_chbs):
                original = cedt(
                    bad_chbs,
                    cfmws(0x2080000000, 0x1FD40000000, 0x0006, 3),
                )
                with self.assertRaisesRegex(ValueError, "CHBS"):
                    tool.patch_cedt(
                        original,
                        base=0x2080000000,
                        target_uid=3,
                        expected_size=0x1FD40000000,
                        expected_chbs_base=0xA2BF0000,
                    )

    def test_recovers_only_the_exact_invalid_rch_override(self):
        tool = load_tool()
        original = cedt(
            chbs(3, version=0, length=0x2000),
            cfmws(0x2080000000, 0x1FD40000000, 0x0005, 3),
        )

        patched = tool.patch_cedt(
            original,
            base=0x2080000000,
            target_uid=3,
            expected_size=0x1FD40000000,
            expected_chbs_base=0xA2BF0000,
            revert_invalid_rch_override=True,
        )

        self.assertEqual(struct.unpack_from("<I", patched, 36 + 8)[0], 1)
        self.assertEqual(struct.unpack_from("<Q", patched, 36 + 24)[0], 0x10000)
        self.assertEqual(struct.unpack_from("<H", patched, 36 + 32 + 32)[0], 0x0005)
        self.assertEqual(sum(patched) & 0xFF, 0)

    def test_rejects_invalid_input_checksum(self):
        tool = load_tool()
        original = bytearray(
            cedt(chbs(3), cfmws(0x2080000000, 0x1FD40000000, 0x0006, 3))
        )
        original[-1] ^= 1

        with self.assertRaisesRegex(ValueError, "invalid ACPI checksum"):
            tool.patch_cedt(
                bytes(original),
                base=0x2080000000,
                target_uid=3,
                expected_size=0x1FD40000000,
                expected_chbs_base=0xA2BF0000,
            )

    def test_rejects_a_table_from_another_firmware_owner(self):
        tool = load_tool()
        original = bytearray(
            cedt(chbs(3), cfmws(0x2080000000, 0x1FD40000000, 0x0006, 3))
        )
        original[10:16] = b"OTHER!"
        original[9] = 0
        original[9] = (-sum(original)) & 0xFF

        with self.assertRaisesRegex(ValueError, "firmware identity mismatch"):
            tool.patch_cedt(
                bytes(original),
                base=0x2080000000,
                target_uid=3,
                expected_size=0x1FD40000000,
                expected_chbs_base=0xA2BF0000,
            )

    def test_initrd_override_increments_oem_revision(self):
        tool = load_tool()
        original = cedt(
            chbs(3), cfmws(0x2080000000, 0x1FD40000000, 0x0006, 3)
        )

        patched = tool.patch_cedt(
            original,
            base=0x2080000000,
            target_uid=3,
            expected_size=0x1FD40000000,
            expected_chbs_base=0xA2BF0000,
            upgrade_oem_revision=True,
        )

        self.assertEqual(struct.unpack_from("<I", patched, 24)[0], 0x0107200A)
        self.assertEqual(struct.unpack_from("<I", patched, 36 + 8)[0], 1)
        self.assertEqual(struct.unpack_from("<Q", patched, 36 + 24)[0], 0x10000)
        self.assertEqual(struct.unpack_from("<H", patched, 36 + 32 + 32)[0], 0x0005)
        self.assertEqual(sum(patched) & 0xFF, 0)


if __name__ == "__main__":
    unittest.main()
