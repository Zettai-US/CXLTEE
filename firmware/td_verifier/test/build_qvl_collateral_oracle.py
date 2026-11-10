#!/usr/bin/env python3
"""Build the HOST-ONLY TCB/QE partial oracle against pinned, pristine Intel QVL."""
import argparse
from pathlib import Path
import subprocess

p = argparse.ArgumentParser()
p.add_argument('qvl_checkout', type=Path)
p.add_argument('output', type=Path)
a = p.parse_args()
ref = a.qvl_checkout.resolve()
commit = subprocess.check_output(['git','rev-parse','HEAD'], cwd=ref, text=True).strip()
if commit != 'd12717e3f1f2ab81313f88001fd902b5ef5f9c8c':
    raise SystemExit('Unexpected Intel QVL commit')
subprocess.run(['git','diff','--exit-code','HEAD','--','Src'],cwd=ref,check=True)
src = ref/'Src'
lib = src/'Build/Release/out/lib'
incs = ['AttestationLibrary/src','AttestationLibrary/include',
        'AttestationParsers/include','AttestationCommons/include']
cmd = ['c++','-std=c++17','-O2','-shared','-fPIC'] + ['-I'+str(src/i) for i in incs]
cmd += [str(Path(__file__).with_name('qvl_collateral_oracle.cpp')), '-Wl,--no-undefined',
        '-Wl,--start-group', str(lib/'libQuoteVerificationStatic.a'),
        str(lib/'libAttestationParsersStatic.a'), str(lib/'libAttestationCommonsStatic.a'),
        '-Wl,--end-group','-lssl','-lcrypto','-pthread','-o',str(a.output.resolve())]
subprocess.run(cmd,check=True)
print('Built pinned QVL partial TCB/QE oracle; no proof or admission.')
