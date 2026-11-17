#!/usr/bin/env python3
"""Archive a validated software campaign without keys, environments or VM disks."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import shutil

from summarize import derive


def digest(path):
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--results', required=True, type=Path)
    parser.add_argument('--support', required=True, type=Path)
    parser.add_argument('--figures', required=True, type=Path)
    parser.add_argument('--out', required=True, type=Path)
    args = parser.parse_args()
    summary = derive(args.results)
    assert summary['completed_performance_runs'] == 36
    plotted = json.loads((args.figures / 'summary.json').read_text())
    assert plotted['completed_performance_runs'] == 36
    assert plotted['source_sha256'] == summary['source_sha256'], 'Figures do not match the validated final inputs'
    receipt_path = args.support / 'admission' / 'receipt.json'
    receipt = json.loads(receipt_path.read_text())
    measured = json.loads((args.results / 'qwen-p512-software_direct.json').read_text())
    assert receipt['status'] == 'FRESH_GPU_ATTESTATION_VERIFIED_READY'
    assert digest(receipt_path) == measured['platform']['gpu_admission_receipt_sha256']
    for name, expected in receipt['artifacts'].items():
        assert name in ('evidence.json', 'claims.json', 'policy.json')
        assert digest(receipt_path.parent / name) == expected
    assert not args.out.exists(), 'Preserve the existing artifact; select a new output directory'
    temporary = args.out.with_name(args.out.name + '.partial')
    temporary.mkdir(parents=True)
    manifest = {}

    def copy(source, relative, compress=False):
        target = temporary / relative
        if compress:
            target = target.with_suffix(target.suffix + '.gz')
        target.parent.mkdir(parents=True, exist_ok=True)
        if compress:
            with source.open('rb') as input_file, target.open('wb') as output_file:
                with gzip.GzipFile(filename='', mode='wb', fileobj=output_file,
                                   compresslevel=6, mtime=0) as compressed:
                    shutil.copyfileobj(input_file, compressed)
        else:
            shutil.copyfile(source, target)
        assert target.stat().st_size < 90 * 1024**2, 'Split this artifact before committing to Git'
        manifest[str(target.relative_to(temporary))] = {
            'bytes': target.stat().st_size,
            'sha256': digest(target),
            'uncompressed_bytes': source.stat().st_size,
            'uncompressed_sha256': digest(source),
        }

    # Only collector data formats are accepted. No recursive workspace export.
    for source in sorted(args.results.rglob('*')):
        if source.is_file() and source.suffix in ('.json', '.jsonl', '.npy'):
            copy(source, Path('raw') / source.relative_to(args.results),
                 compress=source.suffix == '.jsonl')
    for name in ('campaign-state.json', 'deployed-code.json', 'final-input-code-provenance.json',
                 'security-output-gate-revision.json', 'queue-instrumentation-revision.json',
                 'full-warmup-revision.json', 'pending-gpu-revision.json',
                 'pending-gpu-local-validation.json', 'publication-snapshot.json'):
        copy(args.support / name, Path('provenance') / name)
    for name in ('receipt.json', 'evidence.json', 'claims.json', 'policy.json'):
        copy(args.support / 'admission' / name, Path('admission') / name)
    for name in ('summary.json', 'software-results.csv'):
        copy(args.figures / name, Path('figures') / name)
    for prefix in ('rq1-software', 'rq2-software', 'rq3-software'):
        for suffix in ('.pdf', '.png'):
            copy(args.figures / (prefix + suffix), Path('figures') / (prefix + suffix))
    (temporary / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
    observed = sum(c['status'] == 'SOFTWARE_CASE_OBSERVED' for c in summary['security']['cases'])
    gate_only = sum(c['status'] == 'GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY' for c in summary['security']['cases'])
    (temporary / 'README.md').write_text(
        '# Software-only RQ1–4 measurements\n\n'
        'This artifact contains 36 performance runs on a real TD and CC-on GPU, '
        'plus software lifecycle cases. It does not measure an FPGA or CXL storage. '
        'Both paths retain the stock GPU driver’s native confidential-transfer staging.\n\n'
        f'The eight security rows contain {observed} observed software injections, '
        f'{gate_only} gate-only outcomes without observed pending GPU work, and one '
        'unsupported native K2 tag injection. Gate-only is not pending-GPU coverage '
        'and unsupported is not a pass. The TD uses the operator-approved '
        'laboratory trust profile, without Intel production attestation.\n\n'
        'Raw samples are in `raw/`; JSONL files are gzip compressed without losing '
        'samples. Invalid attempts stay under `raw/invalid-windows/` and are excluded '
        'from accepted statistics. `manifest.json` records compressed and original '
        'hashes. No private keys, VM disks or credential files are included.\n\n'
        'To regenerate, decompress the JSONL files alongside their metadata, then '
        'run `benchmarks/rq_eval/software/summarize.py` with this artifact’s `raw/` '
        'directory and the manuscript’s `tools/` style directory.\n\n'
        'One run per configuration, direct before bounce: observed ratios are '
        'not between-run confidence intervals or FPGA acceleration estimates.\n')
    temporary.rename(args.out)
    print(json.dumps({'artifact': str(args.out), 'files': len(manifest),
                      'scope': summary['scope']}, indent=2))


if __name__ == '__main__':
    main()
