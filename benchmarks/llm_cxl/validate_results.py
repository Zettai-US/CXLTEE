#!/usr/bin/env python3
"""Independently check token pairing, CPU placement and exact memory/traffic counts."""
import argparse
import hashlib
import itertools
import json
import math
from pathlib import Path


def validate(root, allow_partial=False):
    state = json.loads((root/'state.json').read_text())
    if not allow_partial and state['status'] != 'COMPLETE_AND_WORKLOAD_RESTORED':
        raise ValueError('Campaign is incomplete or workloads were not restored')
    if state.get('error') or state.get('restoration_error'):
        raise ValueError('Campaign has a retained execution/restoration error')
    qualified = {}; seen = set(); skips = 0; hashes = {}
    for case in state['cases']:
        key = (case['prompt'], case['generate'], case['batch'], case['host_cpu_budget'])
        mode = case['mode']; full = (*key, mode)
        if full in seen:
            raise ValueError('Duplicate configuration/mode')
        seen.add(full)
        prompt, generate, batch, budget = key
        coefficient = 36*2*batch*8*128*2
        capacity = coefficient*(prompt+generate)
        if case['status'] == 'SKIPPED_CXL_CAPACITY':
            assert mode.startswith('cxl_') and capacity > state['topology']['size_bytes']
            assert case['required_bytes'] == capacity
            skips += 1
            continue
        if case['status'] != 'PAIRED_OUTPUT_VERIFIED':
            if allow_partial and case['status'] == 'RUNNING':
                continue
            raise ValueError('Unqualified case: ' + str(full))
        path = root/case['result']; data = json.loads(path.read_text())
        assert data['schema_version'] == 2 and data['status'] == 'CASE_COMPLETE_NOT_YET_PAIRED'
        assert (data['prompt_tokens'], data['generated_tokens_per_sequence'], data['batch']) == key[:3]
        assert data['mode'] == mode and data['cpu_configuration']['kind'] == 'host_cpu_budget'
        assert data['cpu_configuration']['vm_vcpus'] is None
        assert data['cpu_configuration']['affinity'] == state['cpu_plan']['affinities'][str(budget)]
        assert data['cpu_configuration']['intraop_threads'] == budget
        assert len(data['cpu_configuration']['affinity']) == budget
        if 'cpu_wait_policy' in state:
            conf=data['cpu_configuration']
            assert conf['wait_policy_profile'] == state['cpu_wait_policy']
            if state['cpu_wait_policy'] == 'passive':
                assert conf['thread_environment']['OMP_WAIT_POLICY'] == 'PASSIVE'
                assert conf['thread_environment']['KMP_BLOCKTIME'] == '0'
                assert conf['thread_environment']['GOMP_SPINCOUNT'] == '0'
        count = 1 if state['phase'] == 'qualification' else 3
        assert [s['repeat'] for s in data['samples']] == list(range(-1, count))
        assert [s['warmup'] for s in data['samples']] == [True]+[False]*count
        for s in data['samples']:
            assert s['token_sha256'] == case['token_sha256'] and s['tokens_shape'] == [batch, generate]
            assert math.isclose(s['output_tokens_per_s'], batch*generate/s['total_s'])
            assert math.isclose(s['cpu_s_per_output_token'], s['process_cpu_s']/(batch*generate))
            assert math.isclose(s['cpu_core_equivalents'], s['process_cpu_s']/s['total_s'])
            memory = s['memory_footprint']
            assert memory['status'] == 'COMPLETE' and memory['samples'] >= 2
            assert memory['observer_affinity'] == [state['cpu_plan']['observer_cpu']]
            assert state['cpu_plan']['observer_cpu'] not in data['cpu_configuration']['affinity']
            assert memory['sampled_peak']['rss_bytes'] >= memory['sampled_peak']['pss_bytes']
            assert s['peak_reserved_gpu_bytes'] >= s['peak_allocated_gpu_bytes']
            if mode == 'gpu_reference':
                continue
            t=s['transfers']; assert t['logical_kv_capacity_bytes'] == capacity
            if mode == 'gpu':
                assert t['resident_gpu_kv_bytes'] == capacity
                assert t['cuda_h2d_payload_bytes'] == t['cuda_d2h_payload_bytes'] == 0
                continue
            h2d=coefficient*(generate*prompt+generate*(generate-1)//2)
            d2h=coefficient*(prompt+generate-1)
            assert t['cuda_h2d_payload_bytes'] == h2d and t['cuda_d2h_payload_bytes'] == d2h
            assert t['gpu_scratch_bytes'] == capacity//36
            assert t['pool']['bytes'] == capacity and t['pool']['registered']
            if mode.startswith('cxl_'):
                assert t['pool']['physical_pfn_samples_match']
                assert t['pool']['mapping_bytes'] == ((capacity+(2<<20)-1)//(2<<20))*(2<<20)
                assert t['pool']['mapping_bytes'] <= state['topology']['size_bytes']
            if mode == 'cxl_bounce':
                assert t['explicit_cpu_copy_bytes'] == h2d+d2h
                assert t['pinned_host_staging_bytes'] == capacity//36
            else:
                assert t['explicit_cpu_copy_bytes'] == t['pinned_host_staging_bytes'] == 0
        qualified.setdefault(key, {})[mode] = case['token_sha256']
        hashes[case['result']]=hashlib.sha256(path.read_bytes()).hexdigest()
    for modes in qualified.values():
        assert len(set(modes.values())) == 1, 'Paired output tokens differ'
    if not allow_partial:
        if state['phase'] == 'matrix':
            dimensions=((512,),(128,),(1,)) if state.get('experiment_plan') == 'cpu-wait' else ((512,2048,8192,32768),(128,512),(1,4,8))
            expected=set(itertools.product(*dimensions,
                          state['cpu_budgets'],('gpu','dram_direct','cxl_bounce','cxl_direct')))
            assert seen == expected, 'Missing or extra matrix configurations'
        else:
            expected_configs=set([(64,8,1,min(state['cpu_budgets'])),
                                  (64,8,1,max(state['cpu_budgets'])),(512,8,4,4)])
            expected={(*key, mode) for key in expected_configs for mode in
                      ('gpu_reference','gpu','dram_direct','cxl_bounce','cxl_direct')}
            assert seen == expected
    pairs=sum({'cxl_bounce','cxl_direct'} <= modes.keys() for modes in qualified.values())
    return dict(status='PARTIAL_ACCOUNTING_VERIFIED' if allow_partial else 'COMPLETE_ACCOUNTING_VERIFIED',
                campaign_status=state['status'], qualified_cases=len(hashes), qualified_pairs=pairs,
                capacity_skips=skips, source_results_sha256=hashes,
                security=state['security'], vm_vcpu_measurement=False,
                whole_host_cpu_accounting=False, summed_total_memory_footprint=False)


if __name__ == '__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('results', type=Path)
    p.add_argument('--allow-partial', action='store_true')
    p.add_argument('--out', type=Path, required=True)
    a=p.parse_args()
    result=validate(a.results, a.allow_partial)
    a.out.write_text(json.dumps(result, indent=2)+'\n')
    print(result['status'], 'cases', result['qualified_cases'], 'pairs', result['qualified_pairs'])
