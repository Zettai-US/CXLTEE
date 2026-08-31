#!/usr/bin/env python3
"""Fail-closed checker for the Ubuntu 7.0.0-30 CXL module bundle."""

from __future__ import annotations

import argparse
import hashlib
import os
import re
import shutil
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path


sys.dont_write_bytecode = True

BUNDLE = Path(__file__).resolve().parents[1]
RELEASE = "7.0.0-30-generic"
KBUILD = Path("/usr/src/linux-headers-7.0.0-30-generic")
EXPECTED_VERMAGIC = f"{RELEASE} SMP preempt mod_unload modversions"
EXPECTED_MODULES = (
    "cxl_core.ko",
    "cxl_port.ko",
    "cxl_acpi.ko",
    "cxl_cache.ko",
    "cxl_type2_accel.ko",
    "dax_cxl.ko",
)
EXPECTED_SHARED_IMPORTS = {"cxl_mem": 12, "cxl_pmem": 14}
TOOLS = {
    "modinfo": Path("/usr/sbin/modinfo"),
    "modprobe": Path("/usr/sbin/modprobe"),
    "nm": Path("/usr/bin/nm"),
    "readelf": Path("/usr/bin/readelf"),
}

EXPECTED_PARAMS = {
    "cxl_core.ko": {"media_ready_timeout": ("ushort", 2, 60)},
    "cxl_port.ko": {},
    "cxl_acpi.ko": {
        "rch_hpa_base": ("ullong", 8, 0x180000000000),
        "rch_hpa_size": ("ullong", 8, 0),
        "rch_parent_uid": ("int", 4, 0xFFFFFFFF),
    },
    "cxl_cache.ko": {},
    "cxl_type2_accel.ko": {
        "enable_cache": ("bool", 1, 0),
        "enable_memdev": ("bool", 1, 1),
        "allow_uncommitted_hdm": ("bool", 1, 0),
        "type2_hpa_base": ("ullong", 8, 0x2080000000),
        "type2_hpa_size": ("ullong", 8, 0),
    },
    "dax_cxl.ko": {},
}


class CheckFailure(RuntimeError):
    pass


def fail(message: str) -> None:
    raise CheckFailure(message)


def command(*args: str | Path) -> str:
    result = subprocess.run(
        [str(arg) for arg in args],
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
        env={"PATH": "/usr/bin:/bin:/usr/sbin", "LC_ALL": "C"},
    )
    if result.returncode:
        detail = result.stderr.strip() or result.stdout.strip()
        fail(f"command failed ({' '.join(map(str, args))}): {detail}")
    return result.stdout


class ElfModule:
    """Small fail-closed ELF64 reader for module symbols and section bytes."""

    ELF_HEADER = struct.Struct("<16sHHIQQQIHHHHHH")
    SECTION_HEADER = struct.Struct("<IIQQQQIIQQ")
    SYMBOL = struct.Struct("<IBBHQQ")

    def __init__(self, path: Path):
        self.path = path
        self.data = path.read_bytes()
        if len(self.data) < self.ELF_HEADER.size:
            fail(f"truncated ELF module: {path.name}")
        header = self.ELF_HEADER.unpack_from(self.data)
        ident = header[0]
        if ident[:4] != b"\x7fELF" or ident[4:6] != b"\x02\x01":
            fail(f"module is not little-endian ELF64: {path.name}")
        shoff = header[6]
        shentsize, shnum, shstrndx = header[11], header[12], header[13]
        if shentsize != self.SECTION_HEADER.size or not shnum or shstrndx >= shnum:
            fail(f"unsupported ELF section table in {path.name}")
        if shoff + shentsize * shnum > len(self.data):
            fail(f"truncated ELF section table in {path.name}")
        raw_sections = [
            self.SECTION_HEADER.unpack_from(self.data, shoff + index * shentsize)
            for index in range(shnum)
        ]
        shstr = self._raw_section(raw_sections[shstrndx], "section-name table")
        self.sections = []
        self.section_names = []
        for section in raw_sections:
            name = self._cstring(shstr, section[0], "section name")
            self.sections.append(section)
            self.section_names.append(name)
        self.symbols: dict[str, list[tuple[int, int, int]]] = {}
        for index, section in enumerate(self.sections):
            if section[1] != 2:  # SHT_SYMTAB
                continue
            entsize = section[9]
            if entsize != self.SYMBOL.size or section[6] >= len(self.sections):
                fail(f"unsupported symbol table in {path.name}")
            symtab = self._raw_section(section, "symbol table")
            strings = self._raw_section(self.sections[section[6]], "symbol strings")
            if len(symtab) % entsize:
                fail(f"malformed symbol table in {path.name}")
            for offset in range(0, len(symtab), entsize):
                symbol = self.SYMBOL.unpack_from(symtab, offset)
                name = self._cstring(strings, symbol[0], "symbol name")
                if name:
                    self.symbols.setdefault(name, []).append(
                        (symbol[3], symbol[4], symbol[5])
                    )

    def _raw_section(self, section: tuple[int, ...], description: str) -> bytes:
        section_type, offset, size = section[1], section[4], section[5]
        if section_type == 8:  # SHT_NOBITS
            return bytes(size)
        if offset + size > len(self.data):
            fail(f"truncated {description} in {self.path.name}")
        return self.data[offset:offset + size]

    @staticmethod
    def _cstring(data: bytes, offset: int, description: str) -> str:
        if offset >= len(data):
            fail(f"invalid {description} offset")
        end = data.find(b"\0", offset)
        if end < 0:
            fail(f"unterminated {description}")
        try:
            return data[offset:end].decode("ascii")
        except UnicodeDecodeError:
            fail(f"non-ASCII {description}")

    def symbol(self, name: str) -> tuple[int, int, int]:
        matches = self.symbols.get(name, [])
        if len(matches) != 1:
            fail(f"expected one ELF symbol {name} in {self.path.name}, found {len(matches)}")
        return matches[0]

    def symbol_bytes(self, name: str, size: int) -> bytes:
        section_index, value, recorded_size = self.symbol(name)
        if section_index == 0 or section_index >= len(self.sections):
            fail(f"ELF symbol {name} has no concrete section in {self.path.name}")
        if recorded_size not in (0, size):
            fail(f"ELF symbol {name} has unexpected size {recorded_size} in {self.path.name}")
        section = self.sections[section_index]
        if value + size > section[5]:
            fail(f"ELF symbol {name} exceeds its section in {self.path.name}")
        if section[1] == 8:
            return bytes(size)
        start = section[4] + value
        return self.data[start:start + size]

    def symbol_file_offset(self, name: str, size: int) -> int:
        """Return a concrete file offset; exposed for deterministic mutation tests."""
        section_index, value, _ = self.symbol(name)
        if section_index == 0 or section_index >= len(self.sections):
            fail(f"ELF symbol {name} has no concrete section in {self.path.name}")
        section = self.sections[section_index]
        if section[1] == 8 or value + size > section[5]:
            fail(f"ELF symbol {name} has no mutable file bytes in {self.path.name}")
        return section[4] + value

    def symbol_string(self, name: str) -> str:
        section_index, value, _ = self.symbol(name)
        if section_index == 0 or section_index >= len(self.sections):
            fail(f"ELF string symbol {name} has no section in {self.path.name}")
        return self._cstring(self._raw_section(self.sections[section_index], name), value, name)

    def exports(self) -> dict[str, tuple[str, str, str]]:
        result: dict[str, tuple[str, str, str]] = {}
        prefix = "__ksymtab_"
        for table_symbol in sorted(name for name in self.symbols if name.startswith(prefix)):
            symbol = table_symbol[len(prefix):]
            section_index, _, _ = self.symbol(table_symbol)
            section_name = self.section_names[section_index]
            export_type = {
                "__ksymtab": "EXPORT_SYMBOL",
                "__ksymtab_gpl": "EXPORT_SYMBOL_GPL",
            }.get(section_name)
            if export_type is None:
                fail(f"unsupported export section {section_name} for {symbol} in {self.path.name}")
            crc = int.from_bytes(self.symbol_bytes(f"__crc_{symbol}", 4), "little")
            namespace_name = f"__kstrtabns_{symbol}"
            namespace = self.symbol_string(namespace_name) if namespace_name in self.symbols else ""
            result[symbol] = (f"0x{crc:08x}", export_type, namespace)
        return result


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def require_regular(path: Path, description: str) -> None:
    if path.is_symlink():
        fail(f"symlink is forbidden for {description}: {path}")
    if not path.is_file():
        fail(f"missing regular {description}: {path}")


def reject_symlinks(root: Path) -> None:
    for directory, dirs, files in os.walk(root, followlinks=False):
        for name in dirs + files:
            path = Path(directory) / name
            if path.is_symlink():
                fail(f"symlink is forbidden in artifact tree: {path}")


def module_name(field: str) -> str:
    name = Path(field).name
    if name.endswith(".ko"):
        name = name[:-3]
    return name


def read_symvers(path: Path) -> list[tuple[str, str, str, str, str]]:
    require_regular(path, "Module.symvers")
    rows: list[tuple[str, str, str, str, str]] = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        fields = line.split()
        if len(fields) not in (4, 5):
            fail(f"malformed Module.symvers line {line_number}: {line!r}")
        crc, symbol, module, export = fields[:4]
        namespace = fields[4] if len(fields) == 5 else ""
        if not re.fullmatch(r"0x[0-9a-fA-F]{8}", crc):
            fail(f"malformed Module.symvers CRC on line {line_number}: {crc}")
        rows.append((crc.lower(), symbol, module_name(module), export, namespace))
    return rows


def dump_versions(path: Path) -> dict[str, str]:
    rows: dict[str, str] = {}
    for line in command(TOOLS["modprobe"], "--dump-modversions", path).splitlines():
        fields = line.split()
        if len(fields) != 2 or not re.fullmatch(r"0x[0-9a-fA-F]{8}", fields[0]):
            fail(f"malformed modversion row in {path.name}: {line!r}")
        rows[fields[1]] = fields[0].lower()
    if not rows:
        fail(f"module has no modversions: {path.name}")
    return rows


def check_hash_manifest(root: Path, modules: dict[str, Path]) -> None:
    manifest = root / "SHA256SUMS"
    require_regular(manifest, "SHA256SUMS")
    lines = manifest.read_text(encoding="ascii").splitlines()
    expected_paths = [f"modules/{RELEASE}/{name}" for name in EXPECTED_MODULES]
    observed_paths: list[str] = []
    recorded: dict[str, str] = {}
    for line in lines:
        match = re.fullmatch(r"([0-9a-f]{64})  ([^\s]+)", line)
        if not match:
            fail(f"malformed SHA256SUMS row: {line!r}")
        digest, relative = match.groups()
        observed_paths.append(relative)
        recorded[relative] = digest
    if observed_paths != expected_paths:
        fail(f"SHA256SUMS path set/order mismatch: {observed_paths}")
    for name, module in modules.items():
        relative = f"modules/{RELEASE}/{name}"
        observed = sha256(module)
        if observed != recorded[relative]:
            fail(
                f"SHA-256 mismatch for {relative}: "
                f"observed {observed}; expected {recorded[relative]}"
            )


def installed_module(name: str) -> Path:
    path = Path(command(TOOLS["modinfo"], "-k", RELEASE, "-n", name).strip())
    expected_root = Path("/lib/modules") / RELEASE
    try:
        path.resolve(strict=True).relative_to(expected_root.resolve(strict=True))
    except (FileNotFoundError, ValueError):
        fail(f"installed {name} path is outside exact release tree: {path}")
    require_regular(path, f"installed {name}")
    vermagic = command(TOOLS["modinfo"], "-F", "vermagic", path).strip()
    if vermagic != EXPECTED_VERMAGIC:
        fail(f"installed {name} vermagic mismatch: {vermagic!r}")
    return path


def check_exports_and_versions(
    root: Path, modules: dict[str, Path]
) -> tuple[dict[str, str], dict[str, dict[str, str]]]:
    generated = read_symvers(root / "Module.symvers")
    installed = read_symvers(KBUILD / "Module.symvers")

    elf_exports_by_module: dict[str, dict[str, tuple[str, str, str]]] = {}
    for filename, path in modules.items():
        name = module_name(filename)
        elf_exports_by_module[name] = ElfModule(path).exports()

    generated_by_module: dict[str, dict[str, tuple[str, str, str]]] = {}
    for crc, symbol, module, export, namespace in generated:
        generated_by_module.setdefault(module, {})[symbol] = (crc, export, namespace)
    expected_manifest_modules = {
        module for module, exports in elf_exports_by_module.items() if exports
    }
    if set(generated_by_module) != expected_manifest_modules:
        fail(
            "Module.symvers module set differs from actual ELF exporters: "
            f"observed={sorted(generated_by_module)}; "
            f"expected={sorted(expected_manifest_modules)}"
        )
    for module, actual in elf_exports_by_module.items():
        recorded = generated_by_module.get(module, {})
        if actual != recorded:
            added = sorted(set(actual.items()) - set(recorded.items()))
            missing = sorted(set(recorded.items()) - set(actual.items()))
            fail(
                f"{module} ELF export metadata differs from Module.symvers: "
                f"ELF-only={added[:5]} manifest-only={missing[:5]}"
            )

    rwsem = elf_exports_by_module["cxl_core"].get("cxl_rwsem")
    if rwsem is None:
        fail("cxl_core ELF is missing the cxl_rwsem export")
    rwsem_crc, rwsem_export, rwsem_namespace = rwsem
    if (rwsem_export, rwsem_namespace) != ("EXPORT_SYMBOL_GPL", "CXL"):
        fail(f"cxl_rwsem ELF export namespace/type mismatch: {rwsem}")

    for replacement in ("cxl_core", "cxl_port", "cxl_acpi"):
        built_rows = {
            (crc, symbol, export, namespace)
            for symbol, (crc, export, namespace) in elf_exports_by_module[replacement].items()
            if symbol != "cxl_rwsem"
        }
        stock_rows = {
            (crc, symbol, export, namespace)
            for crc, symbol, module, export, namespace in installed
            if module == replacement
        }
        if built_rows != stock_rows:
            added = sorted(built_rows - stock_rows)
            missing = sorted(stock_rows - built_rows)
            fail(
                f"{replacement} replacement export CRC closure mismatch: "
                f"added={added[:5]} missing={missing[:5]}"
            )

    exports: dict[str, str] = {}
    for module_exports in elf_exports_by_module.values():
        for symbol, (crc, _export, _namespace) in module_exports.items():
            prior = exports.setdefault(symbol, crc)
            if prior != crc:
                fail(f"conflicting ELF CRCs for export {symbol}")

    module_versions: dict[str, dict[str, str]] = {}
    for name, path in modules.items():
        sections = command(TOOLS["readelf"], "-SW", path)
        if " __versions " not in sections:
            fail(f"modversions section is missing from {name}")
        module_versions[name] = dump_versions(path)

    imported_rwsem = module_versions["cxl_type2_accel.ko"].get("cxl_rwsem")
    if imported_rwsem != rwsem_crc:
        fail(
            "cxl_rwsem import CRC mismatch: "
            f"cxl_type2_accel={imported_rwsem}; cxl_core={rwsem_crc}"
        )

    for stock_name, expected_count in EXPECTED_SHARED_IMPORTS.items():
        stock_versions = dump_versions(installed_module(stock_name))
        shared = {symbol: crc for symbol, crc in stock_versions.items()
                  if symbol in exports}
        if len(shared) != expected_count:
            fail(
                f"{stock_name} shared import count mismatch: "
                f"{len(shared)}/{expected_count}"
            )
        bad = {
            symbol: (crc, exports[symbol])
            for symbol, crc in shared.items()
            if crc != exports[symbol]
        }
        if bad:
            fail(f"{stock_name} shared-import CRC closure mismatch: {bad}")
        print(f"  {stock_name} shared imports: {len(shared)}/{expected_count}")

    approved = {symbol: crc for crc, symbol, _module, _export, _ns in installed}
    approved.update(exports)
    for name, versions in module_versions.items():
        unapproved_versions = sorted(set(versions) - set(approved))
        if unapproved_versions:
            fail(f"{name} has unapproved versioned symbols: {unapproved_versions}")
        bad_versions = {
            symbol: (crc, approved[symbol])
            for symbol, crc in versions.items()
            if symbol in approved and crc != approved[symbol]
        }
        if bad_versions:
            fail(f"{name} import CRC closure mismatch: {bad_versions}")
        undefined = set()
        for line in command(TOOLS["nm"], "-u", "--format=posix", modules[name]).splitlines():
            fields = line.split()
            if fields:
                undefined.add(fields[0])
        unapproved_undefined = sorted(undefined - set(approved))
        if unapproved_undefined:
            fail(f"{name} has undefined/unapproved symbols: {unapproved_undefined}")

    return exports, module_versions


def parse_depmod(root: Path, modules: dict[str, Path]) -> None:
    modules_dep = root / "dependency" / "modules.dep"
    require_regular(modules_dep, "bundle-local modules.dep")

    expected_keys = {
        *(f"updates/cxl/{name}" for name in EXPECTED_MODULES),
        "external/cxl_mem.ko.zst",
        "external/cxl_pmem.ko.zst",
    }
    dependencies: dict[str, list[str]] = {}
    for line in modules_dep.read_text(encoding="utf-8").splitlines():
        if ":" not in line:
            fail(f"malformed bundle-local modules.dep row: {line!r}")
        key, values = line.split(":", 1)
        if key.startswith("/") or ".." in Path(key).parts:
            fail(f"unsafe dependency key: {key}")
        dependencies[key] = values.split()
    if set(dependencies) != expected_keys:
        fail(
            "bundle-local dependency module set mismatch: "
            f"observed={sorted(dependencies)}"
        )
    for key, values in dependencies.items():
        for value in values:
            if value.startswith("/") or ".." in Path(value).parts:
                fail(f"unsafe dependency target for {key}: {value}")
            if value not in expected_keys:
                fail(f"dependency target is missing for {key}: {value}")

    type2_deps = set(dependencies["updates/cxl/cxl_type2_accel.ko"])
    required_type2 = {
        "updates/cxl/cxl_core.ko",
        "updates/cxl/cxl_cache.ko",
        "external/cxl_mem.ko.zst",
    }
    if not required_type2.issubset(type2_deps):
        fail(f"cxl_type2_accel dependency closure mismatch: {sorted(type2_deps)}")

    dax_deps = set(dependencies["updates/cxl/dax_cxl.ko"])
    if "updates/cxl/cxl_core.ko" not in dax_deps:
        fail(f"dax_cxl dependency closure mismatch: {sorted(dax_deps)}")

    with tempfile.TemporaryDirectory(prefix=".depmod-check.", dir=BUNDLE) as temp:
        dep_root = Path(temp)
        release_root = dep_root / "lib" / "modules" / RELEASE
        updates = release_root / "updates" / "cxl"
        external = release_root / "external"
        updates.mkdir(parents=True)
        external.mkdir(parents=True)
        for metadata in ("modules.order", "modules.builtin", "modules.builtin.modinfo"):
            (release_root / metadata).touch()
        for name, source in modules.items():
            shutil.copy2(source, updates / name)
        for name in ("cxl_mem", "cxl_pmem"):
            shutil.copy2(installed_module(name), external / f"{name}.ko.zst")

        command(Path("/usr/sbin/depmod"), "-b", dep_root, RELEASE)
        generated_dep = release_root / "modules.dep"
        require_regular(generated_dep, "fresh bundle-local modules.dep")
        if generated_dep.read_bytes() != modules_dep.read_bytes():
            fail("stored dependency tree differs from fresh bundle-local depmod output")

        for name in (*EXPECTED_MODULES, "cxl_mem.ko.zst", "cxl_pmem.ko.zst"):
            module = name.split(".ko", 1)[0]
            output = command(
                TOOLS["modprobe"], "-C", "/dev/null", "-d", dep_root, "-S", RELEASE,
                "--show-depends", module,
            )
            for line in output.splitlines():
                fields = line.split()
                if not fields or fields[0] not in {"insmod", "builtin"}:
                    fail(f"{module} emitted malformed dependency action: {line!r}")
                if fields[0] == "builtin":
                    if len(fields) != 2:
                        fail(f"{module} builtin action contains unexpected arguments: {line!r}")
                    continue
                if len(fields) != 2:
                    fail(f"{module} dependency action contains unexpected arguments: {line!r}")
                try:
                    Path(fields[1]).resolve(strict=True).relative_to(dep_root)
                except (IndexError, FileNotFoundError, ValueError):
                    fail(f"{module} dependency resolution escaped bundle-local tree: {line}")


def module_params(path: Path) -> dict[str, str]:
    result: dict[str, str] = {}
    for line in command(TOOLS["modinfo"], "-F", "parmtype", path).splitlines():
        if ":" not in line:
            fail(f"malformed parmtype in {path.name}: {line!r}")
        name, kind = line.split(":", 1)
        result[name] = kind
    return result


def check_parameter_contract(modules: dict[str, Path]) -> None:
    for name, contracts in EXPECTED_PARAMS.items():
        wanted = {parameter: contract[0] for parameter, contract in contracts.items()}
        observed = module_params(modules[name])
        if observed != wanted:
            fail(f"{name} module parameter contract mismatch: {observed}")
        elf = ElfModule(modules[name])
        for parameter, (_kind, size, expected_value) in contracts.items():
            actual = int.from_bytes(elf.symbol_bytes(parameter, size), "little")
            if actual != expected_value:
                fail(
                    f"{name} ELF parameter default mismatch for {parameter}: "
                    f"observed 0x{actual:x}; expected 0x{expected_value:x}"
                )


def check_live_modprobe_options(
    modules: dict[str, Path], config_file: Path | None = None
) -> None:
    args: list[str | Path] = [TOOLS["modprobe"]]
    if config_file is not None:
        require_regular(config_file, "test modprobe config")
        args.extend(("-C", config_file))
    args.append("-c")
    supported = {
        module_name(filename): set(module_params(path))
        for filename, path in modules.items()
    }
    bad: list[str] = []
    for line in command(*args).splitlines():
        try:
            fields = shlex.split(line, comments=True, posix=True)
        except ValueError as error:
            fail(f"malformed live modprobe configuration: {error}")
        if len(fields) < 3 or fields[0] != "options":
            continue
        module = fields[1].replace("-", "_")
        if module not in supported:
            continue
        for option in fields[2:]:
            parameter = option.split("=", 1)[0].replace("-", "_")
            if parameter not in supported[module]:
                bad.append(f"{module}.{parameter}")
    if bad:
        fail(f"unsupported live modprobe parameters for replacement modules: {sorted(set(bad))}")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--artifact-root", required=True)
    parser.add_argument(
        "--pre-load", action="store_true",
        help="also reject unsupported parameters in the effective live modprobe configuration",
    )
    parser.add_argument(
        "--test-modprobe-config", type=Path,
        help=argparse.SUPPRESS,
    )
    args = parser.parse_args()
    if args.test_modprobe_config is not None and not args.pre_load:
        fail("--test-modprobe-config requires --pre-load")
    if (args.test_modprobe_config is not None and
            os.environ.get("KERNEL_DRIVER_CHECKER_TEST_MODE") != "1"):
        fail("--test-modprobe-config is restricted to the checker test harness")

    supplied = Path(args.artifact_root)
    if not supplied.is_absolute():
        fail("artifact root must be an absolute path")
    if supplied.is_symlink():
        fail(f"symlink is forbidden for artifact root: {supplied}")
    try:
        root = supplied.resolve(strict=True)
        root.relative_to(BUNDLE)
    except (FileNotFoundError, ValueError):
        fail(f"artifact root must resolve inside the bundle: {supplied}")
    if root == BUNDLE:
        fail("artifact root may not be the bundle root")
    reject_symlinks(root)

    for tool, path in TOOLS.items():
        if not path.exists() or not path.resolve(strict=True).is_file():
            fail(f"missing executable tool: {tool} ({path})")
        if not os.access(path, os.X_OK):
            fail(f"tool is not executable: {tool} ({path})")
    require_regular(KBUILD / "Module.symvers", "exact-header Module.symvers")

    module_dir = root / "modules" / RELEASE
    if module_dir.is_symlink() or not module_dir.is_dir():
        fail(f"missing regular module directory: {module_dir}")
    observed = sorted(path.name for path in module_dir.iterdir())
    if observed != sorted(EXPECTED_MODULES):
        fail(
            "module set mismatch: "
            f"observed={observed}; expected={sorted(EXPECTED_MODULES)}"
        )
    modules = {name: module_dir / name for name in EXPECTED_MODULES}
    for name, path in modules.items():
        require_regular(path, name)
        if b".build-stage." in path.read_bytes():
            fail(f"{name} embeds a randomized staging path")

    check_hash_manifest(root, modules)
    for name, path in modules.items():
        vermagic = command(TOOLS["modinfo"], "-F", "vermagic", path).strip()
        if vermagic != EXPECTED_VERMAGIC:
            fail(
                f"{name} vermagic mismatch: observed {vermagic!r}; "
                f"expected {EXPECTED_VERMAGIC!r}"
            )

    print("CHECK: exact six-module set and SHA-256 manifest")
    print(f"  vermagic: {EXPECTED_VERMAGIC}")
    check_exports_and_versions(root, modules)
    parse_depmod(root, modules)
    check_parameter_contract(modules)
    if args.pre_load:
        check_live_modprobe_options(modules, args.test_modprobe_config)
    print("CHECK: cxl_rwsem namespace/CRC and replacement export closure")
    print("CHECK: bundle-local depmod resolution and approved undefined symbols")
    print("CHECK: module parameter types and ELF-encoded safe defaults")
    if args.pre_load:
        print("CHECK: effective live modprobe options use only artifact-supported parameters")
    print("PASS: module artifact contract")
    print("NOT INSTALLED / NOT LOADED")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except CheckFailure as error:
        print(f"FAIL: {error}", file=sys.stderr)
        raise SystemExit(1)
