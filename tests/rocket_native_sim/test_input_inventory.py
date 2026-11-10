"""Inventory-only tests; existing native executable/RTL is never rebuilt."""
import importlib.util
import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts'))
spec = importlib.util.spec_from_file_location('native_runner', ROOT / 'scripts/run_rocket_native_sim.py')
runner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)
RECORDED = Path(os.environ.get('ROCKET_NATIVE_RECORDED_OUTPUT', '/nonexistent-native-recorded-output'))
OLD_ROOT = Path(os.environ.get('ROCKET_NATIVE_OLD_SOURCE_ROOT', str(ROOT)))

class InventoryTests(unittest.TestCase):
    def guard(self, metadata, project, tools, root):
        guard = getattr(runner, 'verify_verilator_inputs', None)
        self.assertTrue(callable(guard), 'missing fail-closed actual Verilator input guard')
        return guard(metadata, project, tools, project_root=root, cwd=root)

    def synthetic(self, directory, extra=''):
        root = directory / 'project'
        root.mkdir()
        source = root / 'input.sv'
        source.write_text('module fixture; endmodule\n')
        tool = directory / 'tool.sv'
        tool.write_text('// trusted tool fixture\n')
        metadata = directory / 'inputs.dat'
        metadata.write_text(f'S 1 2 3 4 5 6 "{source}"\nS 1 2 3 4 5 6 "{tool}"\n' + extra)
        return root, source, tool, metadata, {'input.sv': runner.digest(source)}, {str(tool): runner.digest(tool)}

    def test_precompile_inventory_adds_generated_library_sv(self):
        collect = getattr(runner, 'project_input_inventory', None)
        self.assertTrue(callable(collect), 'missing precompile generated-library inventory')
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            generated = root / 'gen'
            generated.mkdir()
            hidden = generated / 'Hidden_UNIQUIFIED.sv'
            hidden.write_text('module Hidden; endmodule\n')
            explicit = root / 'top.sv'
            explicit.write_text('module top; Hidden h(); endmodule\n')
            inventory = collect([explicit], project_root=root, generated_root=generated)
            self.assertEqual(inventory['gen/Hidden_UNIQUIFIED.sv'], runner.digest(hidden))
            self.assertEqual(inventory['top.sv'], runner.digest(explicit))

    def test_fully_bound_synthetic_accepts(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            report = self.guard(metadata, project, tools, root)
            self.assertEqual(report['source_record_count'], 2)

    def test_project_changed_after_prehash_rejected(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            source.write_text('module changed; endmodule\n')
            with self.assertRaisesRegex(ValueError, 'source drift'):
                self.guard(metadata, project, tools, root)

    def test_tool_changed_after_prehash_rejected(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            tool.write_text('// changed\n')
            with self.assertRaisesRegex(ValueError, 'tool drift'):
                self.guard(metadata, project, tools, root)

    def test_unexpected_unbound_external_tool_source_rejected(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            unknown = Path(temp) / 'untrusted.sv'
            unknown.write_text('// untrusted external\n')
            with metadata.open('a') as stream:
                stream.write(f'S 1 2 3 4 5 6 "{unknown}"\n')
            with self.assertRaisesRegex(ValueError, 'unbound external'):
                self.guard(metadata, project, tools, root)

    def test_empty_metadata_rejected(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            metadata.write_text('# no source records\n')
            with self.assertRaisesRegex(ValueError, 'no S records'):
                self.guard(metadata, project, tools, root)

    def test_malformed_metadata_rejected(self):
        for bad in ['S 1 2 "input.sv"\n', 'S 1 2 bad 4 5 6 "input.sv"\n', 'S 1 2 3 4 5 6 "unterminated\n', 'S 1 2 3 4 5 6 input.sv\n']:
            with self.subTest(record=bad), tempfile.TemporaryDirectory() as temp:
                root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
                metadata.write_text(bad)
                with self.assertRaisesRegex(ValueError, 'malformed S record'):
                    self.guard(metadata, project, tools, root)

    def test_duplicate_metadata_rejected(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            with metadata.open('a') as stream:
                stream.write(f'S 1 2 3 4 5 6 "{source}"\n')
            with self.assertRaisesRegex(ValueError, 'duplicate S record'):
                self.guard(metadata, project, tools, root)

    def test_relative_record_resolves_against_actual_cwd(self):
        with tempfile.TemporaryDirectory() as temp:
            root, source, tool, metadata, project, tools = self.synthetic(Path(temp))
            metadata.write_text('S 1 2 3 4 5 6 "input.sv"\n')
            self.assertEqual(self.guard(metadata, project, tools, root)['project_record_count'], 1)

    def test_tool_root_comes_from_primary_version_environment_override(self):
        resolver = getattr(runner, 'verilator_tool_sources', None)
        self.assertTrue(callable(resolver), 'missing trusted primary Verilator tool resolver')
        with tempfile.TemporaryDirectory() as temp:
            base = Path(temp)
            effective = base / 'effective'
            (effective / 'include').mkdir(parents=True)
            (effective / 'bin').mkdir()
            (effective / 'include/verilated_std.sv').write_text('// tool std\n')
            (effective / 'bin/verilator_bin').write_text('tool binary fixture\n')
            wrapper = base / 'verilator'
            wrapper.write_text('wrapper fixture\n')
            report = f'Compiled in defaults if not in environment:\n VERILATOR_ROOT = /wrong-default\nEnvironment:\n VERILATOR_ROOT = {effective}\n VERILATOR_BIN = \n'
            sources = resolver(report, wrapper)
            self.assertIn(str(effective / 'include/verilated_std.sv'), sources)
            self.assertIn(str(effective / 'bin/verilator_bin'), sources)
            self.assertNotIn('/wrong-default/include/verilated_std.sv', sources)

    @unittest.skipUnless((RECORDED / 'receipt.json').exists(), 'set ROCKET_NATIVE_RECORDED_OUTPUT for historical metadata checks')
    def test_actual_metadata_old_555_rejects_exact_30_project_omissions(self):
        receipt = json.loads((RECORDED / 'receipt.json').read_text())
        metadata = RECORDED / 'build/actual-rocket/Vcxltee_rocket_native_sim_top__verFiles.dat'
        paths = [Path(shlex.split(line)[-1]) for line in metadata.read_text().splitlines() if line.startswith('S ')]
        missing = [p for p in paths if p.is_relative_to(OLD_ROOT) and str(p.relative_to(OLD_ROOT)) not in receipt['sources']]
        self.assertEqual(len(missing), 30)
        tools = {str(p): runner.digest(p) for p in paths if not p.is_relative_to(OLD_ROOT)}
        with self.assertRaisesRegex(ValueError, r'unbound project inputs \(30\)'):
            self.guard(metadata, receipt['sources'], tools, OLD_ROOT)

    @unittest.skipUnless((RECORDED / 'receipt.json').exists(), 'set ROCKET_NATIVE_RECORDED_OUTPUT for historical metadata checks')
    def test_actual_metadata_fully_bound_acceptance(self):
        receipt = json.loads((RECORDED / 'receipt.json').read_text())
        gen = OLD_ROOT / 'hardware_test_design/common/rv64/gen-collateral'
        project = runner.project_input_inventory([OLD_ROOT / name for name in receipt['sources']], project_root=OLD_ROOT, generated_root=gen)
        resolver = getattr(runner, 'verilator_tool_sources', None)
        self.assertTrue(callable(resolver), 'missing trusted primary Verilator tool resolver')
        import shutil
        executable = Path(shutil.which('verilator')).resolve()
        version = subprocess.run([str(executable), '-V'], check=True, capture_output=True, text=True).stdout
        tools = resolver(version, executable)
        for label in ['actual-rocket', 'disconnected-mmio']:
            metadata = RECORDED / f'build/{label}/Vcxltee_rocket_native_sim_top__verFiles.dat'
            result = self.guard(metadata, project, tools, OLD_ROOT)
            self.assertEqual(result['project_record_count'], 564)
            self.assertEqual(result['tool_record_count'], 2)
            self.assertEqual(result['source_record_count'], 566)

if __name__ == '__main__':
    unittest.main(verbosity=2)
