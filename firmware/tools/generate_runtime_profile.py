#!/usr/bin/env python3
"""Generate the explicit Stage-1 runtime signing and isolation profile."""

from __future__ import annotations

import argparse
import hashlib
import json
import pathlib
import sys
from typing import Any, NoReturn

RUNTIME_BASE = 0x80040000
RUNTIME_SIZE = 0x40000
WORKSPACE_BASE = 0x80080000
WORKSPACE_SIZE = 0x10000
SAFE_MMIO_BASE = 0x47FFC0000
SAFE_MMIO_SIZE = 0x40000
MAX_KEYS = 4
MAX_IOPMP = 4
P384_PRIME = int(
    "fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffe"
    "ffffffff0000000000000000ffffffff", 16
)
P384_B = int(
    "b3312fa7e23ee7e4988e056be3f82d19181d9c6efe8141120314088f5013875a"
    "c656398d8a2ed19d2a85c8edd3ec2aef", 16
)


def fail(message: str) -> NoReturn:
    raise ValueError(message)


def integer(value: Any, field: str) -> int:
    if isinstance(value, bool):
        fail(f"{field} must be an integer")
    if isinstance(value, int):
        result = value
    elif isinstance(value, str):
        try:
            result = int(value, 0)
        except ValueError as error:
            fail(f"{field} is not an integer: {error}")
    else:
        fail(f"{field} must be an integer or 0x-prefixed string")
    if result < 0 or result > 0xFFFFFFFFFFFFFFFF:
        fail(f"{field} is outside uint64 range")
    return result


def boolean(value: Any, field: str) -> int:
    if not isinstance(value, bool):
        fail(f"{field} must be true or false")
    return int(value)


def power_of_two(value: int) -> bool:
    return value != 0 and value & (value - 1) == 0


def region(value: Any, field: str, permissions: str) -> dict[str, int | str]:
    if not isinstance(value, dict):
        fail(f"{field} must be an object")
    base = integer(value.get("base"), f"{field}.base")
    size = integer(value.get("size"), f"{field}.size")
    if size < 8 or not power_of_two(size) or base & (size - 1):
        fail(f"{field} must have power-of-two size and natural alignment")
    return {"base": base, "size": size, "permissions": permissions}


def public_key(value: Any, field: str) -> bytes:
    if not isinstance(value, str):
        fail(f"{field} must be hexadecimal")
    try:
        encoded = bytes.fromhex(value)
    except ValueError as error:
        fail(f"{field} is not hexadecimal: {error}")
    if len(encoded) != 97 or encoded[0] != 0x04:
        fail(f"{field} must be one 97-byte uncompressed P-384 point")
    x = int.from_bytes(encoded[1:49], "big")
    y = int.from_bytes(encoded[49:97], "big")
    if x >= P384_PRIME or y >= P384_PRIME or (
        y * y - (x * x * x - 3 * x + P384_B)
    ) % P384_PRIME != 0:
        fail(f"{field} is not on secp384r1")
    return encoded


def normalize(config: Any) -> dict[str, Any]:
    if not isinstance(config, dict):
        fail("profile must be a JSON object")
    media = config.get("media")
    media_kind = 0
    if media is not None:
        if not isinstance(media, dict) or media.get("kind") != "embedded_rom":
            fail("media.kind must be embedded_rom")
        if "flash" in config:
            fail("choose exactly one boot medium")
        media_kind = 1
        flash = {**media, "chip_select": 0}
    else:
        flash = config.get("flash")
    manifest = config.get("manifest")
    pmp = config.get("pmp")
    keys = config.get("signing_keys")
    iopmp = config.get("iopmp")
    if not isinstance(flash, dict) or not isinstance(manifest, dict) or not isinstance(pmp, dict):
        fail("flash, manifest, and pmp must be objects")
    if not isinstance(keys, list) or not 1 <= len(keys) <= MAX_KEYS:
        fail("signing_keys must contain between one and four keys")
    if not isinstance(iopmp, list) or not 1 <= len(iopmp) <= MAX_IOPMP:
        fail("iopmp must contain between one and four entries")

    slot_base = integer(flash.get("slot_base"), "flash.slot_base")
    slot_size = integer(flash.get("slot_size"), "flash.slot_size")
    chip_select = integer(flash.get("chip_select"), "flash.chip_select")
    minimum = integer(manifest.get("min_security_version"),
                      "manifest.min_security_version")
    if slot_base > 0xFFFFFFFF or slot_size > 0xFFFFFFFF or slot_base & 3:
        fail("flash slot must fit uint32 and start at a word-aligned offset")
    if slot_size < 256 or slot_base + slot_size > 0x100000000:
        fail("flash slot is empty or overflows the SDM QSPI address space")
    if chip_select > 3:
        fail("flash.chip_select must be between zero and three")
    if media_kind == 1 and (slot_base != 0x800a0000 or slot_size != 0x20000):
        fail("embedded ROM slot must match the fixed 128 KiB private hardware window")
    if minimum == 0 or minimum > 0xFFFFFFFF:
        fail("manifest.min_security_version must be a nonzero uint32")

    normalized_keys = []
    key_mask = 0
    for index, item in enumerate(keys):
        if not isinstance(item, dict):
            fail(f"signing_keys[{index}] must be an object")
        key_id = integer(item.get("key_id"), f"signing_keys[{index}].key_id")
        if key_id >= 64 or key_mask & (1 << key_id):
            fail("runtime key IDs must be unique values below 64")
        key_mask |= 1 << key_id
        normalized_keys.append({
            "key_id": key_id,
            "public_key": public_key(item.get("public_key_hex"),
                                     f"signing_keys[{index}].public_key_hex"),
        })

    shared_config = pmp.get("shared_ciphertext")
    if isinstance(shared_config, dict) and "disabled" in shared_config:
        if set(shared_config) != {"disabled"} or shared_config["disabled"] is not True:
            fail("disabled shared ciphertext must be exactly {disabled: true}")
        shared = {"base": 0, "size": 0, "permissions": "0u"}
    else:
        shared = region(shared_config, "pmp.shared_ciphertext", "SB_PMP_RW")
    if shared["base"] < 0x800c0000 and shared["base"] + shared["size"] > 0x800a0000:
        fail("shared ciphertext must not overlap the private boot ROM")
    safe_mmio = region(pmp.get("safe_mmio"), "pmp.safe_mmio", "SB_PMP_RW")
    if (safe_mmio["base"] != SAFE_MMIO_BASE or
            safe_mmio["size"] != SAFE_MMIO_SIZE):
        fail("pmp.safe_mmio must exactly cover the 256 KiB runtime MMIO window")

    normalized_iopmp = []
    for index, item in enumerate(iopmp):
        if not isinstance(item, dict):
            fail(f"iopmp[{index}] must be an object")
        read = boolean(item.get("allow_read"), f"iopmp[{index}].allow_read")
        write = boolean(item.get("allow_write"), f"iopmp[{index}].allow_write")
        source_mask = integer(item.get("source_mask"),
                              f"iopmp[{index}].source_mask")
        base = integer(item.get("base"), f"iopmp[{index}].base")
        limit = integer(item.get("limit"), f"iopmp[{index}].limit")
        if not (read or write) or source_mask == 0 or source_mask > 0xFFFF:
            fail(f"iopmp[{index}] needs permission and a uint16 source mask")
        if base > limit:
            fail(f"iopmp[{index}] has a reversed address range")
        normalized_iopmp.append({
            "enable": 1, "read": read, "write": write,
            "source_mask": source_mask, "base": base, "limit": limit,
        })

    return {
        "slot_base": slot_base, "slot_size": slot_size,
        "chip_select": chip_select, "media_kind": media_kind, "minimum": minimum,
        "key_mask": key_mask, "keys": normalized_keys,
        "shared": shared, "safe_mmio": safe_mmio,
        "iopmp": normalized_iopmp,
    }


def c_bytes(value: bytes) -> str:
    return ", ".join(f"0x{byte:02x}" for byte in value)


def key_initializer(key: dict[str, Any]) -> str:
    return ("        { UINT16_C(%d), { %s } }" %
            (key["key_id"], c_bytes(key["public_key"])))


def iopmp_initializer(entry: dict[str, int]) -> str:
    return ("        { 1u, %du, %du, UINT16_C(0x%04x), "
            "UINT64_C(0x%x), UINT64_C(0x%x) }" %
            (entry["read"], entry["write"], entry["source_mask"],
             entry["base"], entry["limit"]))


def render(profile: dict[str, Any], source: str, digest: str) -> str:
    key_rows = ",\n".join(key_initializer(key) for key in profile["keys"])
    iopmp_rows = ",\n".join(iopmp_initializer(entry)
                              for entry in profile["iopmp"])
    return f'''/* Auto-generated by tools/generate_runtime_profile.py.
 * Source: {source}
 * Canonical profile SHA-384: {digest}
 */
#include "sb_runtime_profile.h"

#include <stddef.h>

int sb_runtime_load_profile(sb_runtime_profile_t *profile)
{{
    if (profile == NULL)
        return 0;
    *profile = (sb_runtime_profile_t){{
        .media_kind = {profile["media_kind"]}u,
        .flash_slot_base = UINT32_C(0x{profile["slot_base"]:x}),
        .flash_chip_select = {profile["chip_select"]}u,
        .signing_key_count = {len(profile["keys"])}u,
        .iopmp_entry_count = {len(profile["iopmp"])}u,
        .manifest = {{
            UINT32_C(0x{profile["slot_size"]:x}),
            UINT32_C({profile["minimum"]}),
            UINT64_C(0x{profile["key_mask"]:x})
        }},
        .pmp = {{
            .runtime = {{ UINT64_C(0x{RUNTIME_BASE:x}), UINT64_C(0x{RUNTIME_SIZE:x}), SB_PMP_RX }},
            .workspace = {{ UINT64_C(0x{WORKSPACE_BASE:x}), UINT64_C(0x{WORKSPACE_SIZE:x}), SB_PMP_RW }},
            .shared_ciphertext = {{ UINT64_C(0x{profile["shared"]["base"]:x}), UINT64_C(0x{profile["shared"]["size"]:x}), {profile["shared"]["permissions"]} }},
            .safe_mmio = {{ UINT64_C(0x{profile["safe_mmio"]["base"]:x}), UINT64_C(0x{profile["safe_mmio"]["size"]:x}), SB_PMP_RW }}
        }},
        .signing_keys = {{
{key_rows}
        }},
        .iopmp = {{
{iopmp_rows}
        }}
    }};
    return sb_runtime_profile_validate(profile);
}}
'''


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--config", required=True, type=pathlib.Path)
    parser.add_argument("--output", required=True, type=pathlib.Path)
    args = parser.parse_args()
    try:
        raw = json.loads(args.config.read_text(encoding="utf-8"))
        profile = normalize(raw)
        canonical = json.dumps(raw, sort_keys=True, separators=(",", ":")).encode()
        output = render(profile, args.config.name,
                        hashlib.sha384(canonical).hexdigest())
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(output, encoding="utf-8")
    except (OSError, ValueError, json.JSONDecodeError) as error:
        print(f"generate_runtime_profile: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
