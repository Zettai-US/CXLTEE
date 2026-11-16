#!/usr/bin/env python3
"""Exercise the actual runtime time helper at the deferred RM boot boundary.

Only the hardware safe-point and fatal handler are modeled. No physical
attestation, trusted clock, admission or report verification is claimed.
"""
from pathlib import Path
import argparse
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PREFIX = r'''
#include <assert.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "control_state.h"
#include "td_profile.h"
#include "gpu_profile.h"
static cxltee_control_state_t control;
static cxltee_gpu_profile_t gpu_profile;
static cxltee_td_deployment_t deployment;
#define cxltee_td_deployment deployment
static jmp_buf fatal;
static unsigned polls;
static int cancel;
static void runtime_fail(void) { longjmp(fatal, 1); }
static void runtime_safe_point(void) { ++polls; if (cancel) runtime_fail(); }
'''
SUFFIX = r'''
static void reset(unsigned phase, unsigned boot) {
    memset(&control,0,sizeof control); memset(&gpu_profile,0,sizeof gpu_profile);
    memset(&deployment,0,sizeof deployment); polls=0; cancel=0;
    control.phase=phase; control.storage.gpu.rm_service.boot_only=boot;
    control.admission.last_unix=1700000000; control.admission.last_unix_upper=1700000002;
    control.admission.policy.lease_ticks=101; deployment.clock.minimum_hz=100;
}
static int attempt(int upper) {
    if(setjmp(fatal)) return 0;
    runtime_gpu_time(upper); return 1;
}
int main(void) {
    const unsigned phases[]={CXLTEE_CONTROL_GPU,CXLTEE_CONTROL_RM};
    for(unsigned i=0;i<2;++i) {
        reset(phases[i],1);
        assert(attempt(0) && polls==1);
        assert(gpu_profile.validation_days==739203 && gpu_profile.validation_seconds==80000);
        assert(attempt(1) && polls==2);
        assert(gpu_profile.validation_days==739203 && gpu_profile.validation_seconds==80004);
    }
    const unsigned denied[]={CXLTEE_CONTROL_HANDSHAKE,CXLTEE_CONTROL_ENROLLMENT,
                             CXLTEE_CONTROL_FAILED,CXLTEE_CONTROL_RM,99};
    for(unsigned i=0;i<sizeof denied/sizeof denied[0];++i) {
        reset(denied[i],0); assert(!attempt(0) && polls==1);
        assert(!gpu_profile.validation_days && !gpu_profile.validation_seconds);
    }
    reset(CXLTEE_CONTROL_RM,1);cancel=1;assert(!attempt(0) && polls==1);
    reset(CXLTEE_CONTROL_RM,1);control.admission.last_unix=0;assert(!attempt(0));
    reset(CXLTEE_CONTROL_RM,1);deployment.clock.minimum_hz=0;assert(!attempt(1));
    reset(CXLTEE_CONTROL_RM,1);control.admission.last_unix_upper=UINT64_MAX;assert(!attempt(1));
    reset(CXLTEE_CONTROL_RM,1);control.admission.last_unix=UINT64_MAX;assert(!attempt(0));
    puts("RUNTIME GPU TIME PASS: real helper, GPU and boot-only RM; invalid phases, cancellation and bounds rejected");
}
'''


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT/'firmware/runtime/main.c')
    args = parser.parse_args()
    source = args.source.read_text()
    start = source.index('static void runtime_gpu_time(int upper)')
    end = source.index('\nstatic void runtime_wait_td_ready', start)
    fw = ROOT/'firmware'
    with tempfile.TemporaryDirectory(prefix='runtime-gpu-time-') as directory:
        p = Path(directory)/'test.c'; binary = p.with_suffix('')
        p.write_text(PREFIX + source[start:end] + SUFFIX)
        subprocess.run(['cc','-std=c11','-O1','-g','-Wall','-Wextra','-Werror',
                        '-fsanitize=address,undefined','-fno-omit-frame-pointer',
                        *['-I'+str(fw/x) for x in ('runtime','cc_host/include',
                            'gpu_verifier/include','td_verifier/include')],
                        str(p),'-o',str(binary)],check=True)
        subprocess.run([str(binary)],check=True)


if __name__ == '__main__':
    main()
