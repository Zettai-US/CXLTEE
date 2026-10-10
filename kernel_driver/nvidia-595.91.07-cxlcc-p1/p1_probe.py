#!/usr/bin/env python3
"""Default: read-only inventory. --run: invoke the experimental native driver test.

No module loading, CC mode changes, device resets, key export, or host fallback.
Requires the matching patched driver inside an already qualified TDX guest.
"""
import argparse
import csv
import ctypes
import fcntl
import json
import os
import pathlib
import platform
import subprocess
import time

DRIVER_VERSION = "595.91.07"
UVM_INITIALIZE = 0x30000001
UVM_TEST_CXLCC_P1 = 315


class Params(ctypes.Structure):
    _fields_ = [("gpu_uuid", ctypes.c_ubyte * 16), ("request_id", ctypes.c_uint64),
                ("fault", ctypes.c_uint32), ("verified", ctypes.c_uint32),
                ("stage", ctypes.c_uint32), ("reservations", ctypes.c_uint32),
                ("submissions", ctypes.c_uint32), ("rmStatus", ctypes.c_uint32)]


class Init(ctypes.Structure):
    _fields_ = [("flags", ctypes.c_uint64), ("rmStatus", ctypes.c_uint32)]


def read(path):
    try:
        return pathlib.Path(path).read_text().strip()
    except OSError:
        return None


def query(args):
    try:
        result = subprocess.run(args, text=True, capture_output=True, timeout=15)
        if result.returncode:
            return "", (result.stderr or result.stdout).strip()
        return result.stdout, None
    except (OSError, subprocess.TimeoutExpired) as error:
        return "", str(error)


def collect():
    rows, gpu_error = query(["nvidia-smi", "--query-gpu=name,driver_version,uuid",
                             "--format=csv,noheader"])
    mode, mode_error = query(["nvidia-smi", "conf-compute", "-q"])
    fields = {key.strip(): value.strip() for line in mode.splitlines()
              if ":" in line for key, value in [line.split(":", 1)]}
    gpus = [dict(zip(("name", "driver", "uuid"), (cell.strip() for cell in row)))
            for row in csv.reader(rows.splitlines()) if len(row) == 3]
    cpuinfo = read("/proc/cpuinfo") or ""
    flags = [line.split(":", 1)[1].split() for line in cpuinfo.splitlines()
             if line.startswith("flags") and ":" in line]
    return dict(kernel=platform.release(), gpus=gpus, cc_state=fields.get("CC State"),
                ready=fields.get("CC GPUs Ready State"),
                tdx_guest=bool(flags) and all("tdx_guest" in cpu for cpu in flags),
                builtin_tests=read("/sys/module/nvidia_uvm/parameters/uvm_enable_builtin_tests"),
                p1_enabled=read("/sys/module/nvidia_uvm/parameters/uvm_cxlcc_p1_enable"),
                query_errors=[error for error in (gpu_error, mode_error) if error])


def assess(snapshot):
    blockers = list(snapshot["query_errors"])
    if len(snapshot["gpus"]) != 1:
        blockers.append("P1 requires exactly one visible GPU")
    if any(gpu["driver"] != DRIVER_VERSION for gpu in snapshot["gpus"]):
        blockers.append("driver release must be " + DRIVER_VERSION)
    if snapshot["cc_state"] != "ON":
        blockers.append("GPU CC state must be ON (DevTools is not admitted)")
    if snapshot["ready"] != "Ready":
        blockers.append("GPU CC ready state must be Ready")
    if not snapshot["tdx_guest"]:
        blockers.append("this process must run inside a TDX guest")
    if snapshot["builtin_tests"] not in ("Y", "1"):
        blockers.append("UVM built-in test entry points are disabled")
    if snapshot["p1_enabled"] not in ("Y", "1"):
        blockers.append("patched UVM P1 test is absent or disabled")
    return blockers


def ioctl(fd, command, params):
    data = bytearray(ctypes.string_at(ctypes.addressof(params), ctypes.sizeof(params)))
    fcntl.ioctl(fd, command, data, True)
    ctypes.memmove(ctypes.addressof(params), bytes(data), len(data))


def run_transfer(request_id, fault, repeat):
    cuda = ctypes.CDLL("libcuda.so.1")

    def call(name, types, *args):
        fn = getattr(cuda, name)
        fn.argtypes = types
        fn.restype = ctypes.c_int
        code = fn(*args)
        if code:
            raise RuntimeError(f"{name}: CUDA status {code}")

    device = ctypes.c_int()
    count = ctypes.c_int()
    context = ctypes.c_void_p()
    allocation = ctypes.c_uint64()
    uuid = (ctypes.c_ubyte * 16)()
    records = []
    safe_cleanup = True
    call("cuInit", [ctypes.c_uint], 0)
    call("cuDeviceGetCount", [ctypes.POINTER(ctypes.c_int)], ctypes.byref(count))
    if count.value != 1:
        raise RuntimeError("CUDA device count changed; refusing native operation")
    call("cuDeviceGet", [ctypes.POINTER(ctypes.c_int), ctypes.c_int], ctypes.byref(device), 0)
    try:
        call("cuDevicePrimaryCtxRetain", [ctypes.POINTER(ctypes.c_void_p), ctypes.c_int],
             ctypes.byref(context), device)
        call("cuCtxSetCurrent", [ctypes.c_void_p], context)
        # Force UVM registration on the single GPU. This allocation carries no
        # test payload: the kernel test owns all private and shared data buffers.
        call("cuMemAllocManaged", [ctypes.POINTER(ctypes.c_uint64), ctypes.c_size_t, ctypes.c_uint],
             ctypes.byref(allocation), 4096, 1)
        call("cuDeviceGetUuid_v2", [ctypes.POINTER(ctypes.c_ubyte * 16), ctypes.c_int],
             ctypes.byref(uuid), device)
        fd = os.open("/dev/nvidia-uvm", os.O_RDWR | os.O_CLOEXEC)
        try:
            init = Init()
            ioctl(fd, UVM_INITIALIZE, init)
            if init.rmStatus:
                raise RuntimeError(f"UVM_INITIALIZE: {init.rmStatus:#x}")
            for _ in range(repeat):
                params = Params(gpu_uuid=uuid, request_id=request_id, fault=fault)
                # If a submission's fate becomes uncertain, issue no further
                # CUDA commands. Kernel quarantine preserves mappings until reboot.
                safe_cleanup = False
                ioctl(fd, UVM_TEST_CXLCC_P1, params)
                record = {field: int(getattr(params, field)) for field in
                          ("request_id", "fault", "verified", "stage", "reservations",
                           "submissions", "rmStatus")}
                records.append(record)
                if params.rmStatus or params.verified != 1:
                    break
                safe_cleanup = True
            if len(records) > 1 and any(record != records[0] for record in records[1:]):
                raise RuntimeError("exact retry changed the trusted result/accounting")
        finally:
            os.close(fd)
    finally:
        if safe_cleanup:
            if allocation.value:
                call("cuMemFree_v2", [ctypes.c_uint64], allocation)
            if context.value:
                call("cuDevicePrimaryCtxRelease_v2", [ctypes.c_int], device)
    return records


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", action="store_true")
    parser.add_argument("--request-id", type=int, default=None)
    parser.add_argument("--repeat", type=int, choices=(1, 2, 3), default=2)
    parser.add_argument("--fault", choices=("none", "ciphertext", "tag", "nonce"), default="none")
    parser.add_argument("--allow-device-fault", action="store_true",
                        help="acknowledge that a negative test may require reboot")
    args = parser.parse_args()
    request_id = args.request_id if args.request_id is not None else time.monotonic_ns()
    if not 0 < request_id < 2**64:
        parser.error("request-id must be a nonzero uint64")
    if args.run and args.fault != "none" and not args.allow_device_fault:
        parser.error("negative tests require --allow-device-fault")
    snapshot = collect()
    blockers = assess(snapshot)
    result = dict(platform=snapshot, blockers=blockers, hardware_test="NOT_RUN",
                  placement="ordinary-shared-DMA", p5_receipt="NOT_IMPLEMENTED")
    if blockers or not args.run:
        result["status"] = "BLOCKED" if blockers else "READY_TO_ATTEMPT"
        print(json.dumps(result, indent=2))
        return 2 if blockers else 0
    try:
        fault = ("none", "ciphertext", "tag", "nonce").index(args.fault)
        result["records"] = run_transfer(request_id, fault, args.repeat)
        passed = (len(result["records"]) == args.repeat and fault == 0 and
                  all(record["rmStatus"] == 0 and record["verified"] == 1 and
                      record["reservations"] == 1 and record["submissions"] == 1
                      for record in result["records"]))
        result["hardware_test"] = "PASS" if passed else "UNQUALIFIED_FAILURE"
        result["status"] = result["hardware_test"]
    except (OSError, RuntimeError, AttributeError) as error:
        result["hardware_test"] = "UNQUALIFIED_FAILURE"
        result["status"] = "ERROR"
        result["error"] = str(error)
    print(json.dumps(result, indent=2))
    return 0 if result["hardware_test"] == "PASS" else 1


if __name__ == "__main__":
    raise SystemExit(main())
