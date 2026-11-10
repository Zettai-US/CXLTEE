"""Regression checks for actual Verilator metadata and omitted library inputs."""
import ast
import importlib.util
import tempfile
import unittest
from pathlib import Path

SCRIPT=Path(__file__).resolve().parents[2]/'scripts/run_fullwrapper_default_negative.py'
spec=importlib.util.spec_from_file_location('fullwrapper_runner',SCRIPT)
runner=importlib.util.module_from_spec(spec);spec.loader.exec_module(runner)

class InventoryTests(unittest.TestCase):
 def test_main_inventory_includes_library_resolved_gen_sv(self):
  # Evaluate the actual main preflight inventory expression, including its
  # helper when present; this exercises the original omission before repair.
  tree=ast.parse(SCRIPT.read_text())
  main=next(n for n in tree.body if isinstance(n,ast.FunctionDef) and n.name=='main')
  expression=next(n.value for n in main.body if isinstance(n,ast.Assign) and any(isinstance(t,ast.Name) and t.id=='tracked' for t in n.targets))
  with tempfile.TemporaryDirectory() as d:
   root=Path(d);rtl=root/'rtl';gen=rtl/'gen';test=root/'test';gen.mkdir(parents=True);test.mkdir()
   explicit=gen/'Explicit.sv';explicit.write_text('module Explicit; endmodule\n')
   omitted=gen/'AsyncQueue_TestHarness_UNIQUIFIED.sv';omitted.write_text('module AsyncQueue; endmodule\n')
   (gen/'filelist.f').write_text('Explicit.sv\n')
   env=vars(runner)|{'ROOT':root,'RTL':rtl,'GEN':gen,'TEST':test,'generated':[explicit],'__file__':str(SCRIPT)}
   tracked=eval(compile(ast.Expression(expression),str(SCRIPT),'eval'),env)
   self.assertIn(omitted,tracked,'-y GEN library-resolved .sv missing from actual preflight inventory')

class CoverageTests(unittest.TestCase):
 def setUp(self):
  self.tmp=tempfile.TemporaryDirectory();self.addCleanup(self.tmp.cleanup)
  self.base=Path(self.tmp.name);self.root=self.base/'source';self.root.mkdir()
  self.project=self.root/'generated library.sv';self.project.write_text('module actual; endmodule\n')
  self.external=self.base/'verilated_std.sv';self.external.write_text('package std; endpackage\n')
  self.meta=self.base/'Vtop__verFiles.dat'
  self.project_hashes={str(self.project.relative_to(self.root)):runner.digest(self.project)}
  self.tool_hashes={str(self.external):runner.digest(self.external)}
 def records(self,*paths):
  # Exact S-record field structure observed in actual run-03 __verFiles.dat.
  self.meta.write_text('# DESCRIPTION: Verilator output: Timestamp data\nC "--binary --timing"\nT 1 2 3 4 5 6 "ignored output.cpp"\n'+''.join('S 5218 142870817 1765416942 473813865 1756453333 0 "'+str(p)+'"\n' for p in paths))
 def check(self):
  return runner.verify_verilator_inputs(self.meta,self.root,self.project_hashes,self.tool_hashes,self.root)
 def test_actual_s_record_format_and_quoted_project_path(self):
  self.records(self.project,self.external)
  result=self.check();self.assertEqual(result['project_input_count'],1);self.assertEqual(result['tool_input_count'],1)
 def test_unrecorded_gen_source_fails_closed(self):
  self.records(self.project,self.external);self.project_hashes={}
  with self.assertRaisesRegex(RuntimeError,'UNRECORDED_PROJECT_INPUT'):self.check()
 def test_unrecorded_external_source_fails_closed(self):
  self.records(self.project,self.external);self.tool_hashes={}
  with self.assertRaisesRegex(RuntimeError,'UNRECORDED_EXTERNAL_INPUT'):self.check()
 def test_changed_source_bytes_fail_closed(self):
  self.records(self.project,self.external);self.project.write_text('module changed; endmodule\n')
  with self.assertRaisesRegex(RuntimeError,'SOURCE_DRIFT'):self.check()
 def test_changed_external_bytes_fail_closed(self):
  self.records(self.project,self.external);self.external.write_text('package changed; endpackage\n')
  with self.assertRaisesRegex(RuntimeError,'SOURCE_DRIFT'):self.check()
 def test_relative_record_resolves_from_build_cwd(self):
  self.records(Path(self.project.name),self.external)
  self.assertEqual(self.check()['project_input_count'],1)
 def test_empty_s_record_inventory_fails_closed(self):
  self.meta.write_text('# no source records\n')
  with self.assertRaisesRegex(RuntimeError,'NO_VERILATOR_SOURCE_RECORDS'):self.check()
 def test_malformed_s_record_fails_closed(self):
  self.meta.write_text('S 1 2 "truncated.sv"\n')
  with self.assertRaisesRegex(RuntimeError,'MALFORMED_VERILATOR_SOURCE_RECORD'):self.check()

if __name__=='__main__':unittest.main()
