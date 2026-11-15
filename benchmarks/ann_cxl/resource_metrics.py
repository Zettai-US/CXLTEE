"""Process memory sampling in a separate observer, outside inference CPU time."""
import argparse
import json
import os
from pathlib import Path
import select
import subprocess
import sys
import time


def parse_kib_fields(text):
    values = {}
    for line in text.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[0].endswith(':') and parts[2] == 'kB':
            values[parts[0][:-1]] = int(parts[1]) * 1024
    return values


def snapshot(pid):
    root = Path('/proc') / str(pid)
    status = parse_kib_fields((root / 'status').read_text())
    rollup = parse_kib_fields((root / 'smaps_rollup').read_text())
    return {
        'rss_bytes': rollup['Rss'], 'pss_bytes': rollup['Pss'],
        'private_bytes': rollup['Private_Clean'] + rollup['Private_Dirty'],
        'locked_bytes': rollup['Locked'],
        'virtual_bytes': status['VmSize'],
        'lifetime_rss_highwater_bytes': status['VmHWM'],
    }


class MemoryObserver:
    def __init__(self, observer_cpu=None, interval=0.2):
        argv = [sys.executable, str(Path(__file__).resolve()), '--pid', str(os.getpid()),
                '--interval', str(interval)]
        if observer_cpu is not None:
            argv += ['--observer-cpu', str(observer_cpu)]
        self.child = subprocess.Popen(argv, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                      text=True, bufsize=1)

    def command(self, value):
        self.child.stdin.write(value + '\n')
        self.child.stdin.flush()
        if not select.select([self.child.stdout], [], [], 15)[0]:
            raise RuntimeError('Memory observer response timeout')
        line = self.child.stdout.readline()
        if not line:
            raise RuntimeError('Memory observer exited unexpectedly')
        result = json.loads(line)
        if 'error' in result:
            raise RuntimeError(result['error'])
        return result

    def start(self):
        return self.command('start')

    def stop(self):
        return self.command('stop')

    def close(self):
        try:
            if self.child.poll() is None:
                try:
                    self.command('quit')
                    self.child.wait(timeout=5)
                finally:
                    if self.child.poll() is None:
                        self.child.terminate()
                        self.child.wait(timeout=5)
        finally:
            self.child.stdin.close()
            self.child.stdout.close()


def observe(pid, interval):
    active = False
    peak = {}
    samples = 0
    cpu_start = 0.0
    def take():
        nonlocal peak, samples
        current = snapshot(pid)
        peak = {key: max(peak.get(key, 0), value) for key, value in current.items()}
        samples += 1
        return current
    def respond(result):
        print(json.dumps(result), flush=True)
    while True:
        ready = select.select([sys.stdin], [], [], interval if active else None)[0]
        if not ready:
            take()
            continue
        command = sys.stdin.readline().strip()
        if command in ('quit', ''):
            respond({'status': 'CLOSED'})
            return
        if command == 'start':
            if active:
                raise RuntimeError('Already sampling')
            peak = {}; samples = 0; cpu_start = time.process_time()
            baseline = take(); active = True
            respond({'status': 'STARTED', 'baseline': baseline})
        elif command == 'stop':
            if not active:
                raise RuntimeError('Not sampling')
            final = take(); active = False
            respond({'status': 'COMPLETE', 'sampled_peak': peak, 'final': final,
                     'samples': samples, 'interval_s': interval,
                     'observer_cpu_s': time.process_time() - cpu_start,
                     'observer_affinity': sorted(os.sched_getaffinity(0)),
                     'scope': 'Linux process accounting; device DAX capacity is reported separately',
                     'peaks_are_sampled': True})
        else:
            raise ValueError('Unknown observer command')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--pid', type=int, required=True)
    parser.add_argument('--interval', type=float, default=0.2)
    parser.add_argument('--observer-cpu', type=int)
    args = parser.parse_args()
    try:
        if args.observer_cpu is not None:
            os.sched_setaffinity(0, {args.observer_cpu})
        observe(args.pid, args.interval)
    except Exception as error:
        print(json.dumps({'error': type(error).__name__ + ': ' + str(error)}), flush=True)
        raise
