"""Explicit KV transfer paths; no implicit pageable-tensor CUDA copies.

All copies use a registered pointer and cudaMemcpy2DAsync. The direct path
never allocates a host staging buffer. This is ordinary CC-OFF inference,
not authenticated native-record production by the FPGA.
"""

import ctypes
import mmap
import os
import time
from pathlib import Path
import torch
from transformers.cache_utils import Cache, DynamicLayer


class Cuda:
    def __init__(self):
        self.lib = ctypes.CDLL(
            str(
                next(
                    Path(torch.__file__)
                    .resolve()
                    .parents[1]
                    .glob("nvidia/cu13/lib/libcudart.so.*")
                )
            )
        )
        for name, args in {
            "cudaHostRegister": [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_uint],
            "cudaHostUnregister": [ctypes.c_void_p],
            "cudaHostGetFlags": [ctypes.POINTER(ctypes.c_uint), ctypes.c_void_p],
            "cudaMemcpy2DAsync": [
                ctypes.c_void_p,
                ctypes.c_size_t,
                ctypes.c_void_p,
                ctypes.c_size_t,
                ctypes.c_size_t,
                ctypes.c_size_t,
                ctypes.c_int,
                ctypes.c_void_p,
            ],
            "cudaStreamSynchronize": [ctypes.c_void_p],
        }.items():
            getattr(self.lib, name).argtypes = args
        self.lib.cudaGetErrorString.argtypes = [ctypes.c_int]
        self.lib.cudaGetErrorString.restype = ctypes.c_char_p

    def call(self, name, *args):
        rc = getattr(self.lib, name)(*args)
        if rc:
            raise RuntimeError(
                f"{name}: {rc} {self.lib.cudaGetErrorString(rc).decode()}"
            )

    def copy(self, dst, dpitch, src, spitch, width, rows, kind):
        self.call(
            "cudaMemcpy2DAsync",
            dst,
            dpitch,
            src,
            spitch,
            width,
            rows,
            kind,
            torch.cuda.current_stream().cuda_stream,
        )

    def sync(self):
        self.call("cudaStreamSynchronize", torch.cuda.current_stream().cuda_stream)


class HostPool:
    def __init__(self, shape, dax, cuda):
        self.cuda = cuda
        self.fd = None
        self.mapping = None
        self.tensor = None
        self.registered = False
        self.nbytes = 2
        for v in shape:
            self.nbytes *= v
        self.mapped_bytes = (self.nbytes + (2 << 20) - 1) // (2 << 20) * (2 << 20)
        if dax:
            capacity = int(Path("/sys/bus/dax/devices/dax6.0/size").read_text())
            if self.mapped_bytes > capacity:
                raise MemoryError("CXL_CAPACITY_EXCEEDED")
            self.fd = os.open("/dev/dax6.0", os.O_RDWR)
            self.mapping = mmap.mmap(
                self.fd,
                self.mapped_bytes,
                flags=mmap.MAP_SHARED,
                prot=mmap.PROT_READ | mmap.PROT_WRITE,
            )
            self.tensor = torch.frombuffer(
                self.mapping, dtype=torch.bfloat16, count=self.nbytes // 2
            ).reshape(shape)
            try:
                cuda.call(
                    "cudaHostRegister", self.tensor.data_ptr(), self.mapped_bytes, 0
                )
                self.registered = True
                flags = ctypes.c_uint()
                cuda.call(
                    "cudaHostGetFlags", ctypes.byref(flags), self.tensor.data_ptr()
                )
            except BaseException:
                self.close()
                raise
        else:
            self.tensor = torch.empty(shape, dtype=torch.bfloat16, pin_memory=True)
        self.is_dax = dax

    def evidence(self):
        data = {
            "kind": "physical_devdax" if self.is_dax else "pinned_dram",
            "bytes": self.nbytes,
            "registered": self.registered if self.is_dax else self.tensor.is_pinned(),
        }
        if self.is_dax:
            data.update(
                device="/dev/dax6.0",
                mapping_bytes=self.mapped_bytes,
                offset=0,
                fpga_producer=False,
            )
            # Inspect all sampled translation entries, never read the KV payload.
            base = int(Path("/sys/bus/dax/devices/dax6.0/resource").read_text(), 0)
            ptr = self.tensor.data_ptr()
            samples = []
            with open("/proc/self/pagemap", "rb", buffering=0) as f:
                for off in sorted(
                    {0, self.mapped_bytes - 4096, *range(0, self.mapped_bytes, 2 << 20)}
                ):
                    f.seek(((ptr + off) // 4096) * 8)
                    entry = int.from_bytes(f.read(8), "little")
                    pfn = entry & ((1 << 55) - 1)
                    if not (entry >> 63) & 1 or pfn == 0:
                        raise RuntimeError("DAX_PFN_NOT_OBSERVABLE")
                    if pfn * 4096 != base + off:
                        raise RuntimeError("DAX_PHYSICAL_BACKING_MISMATCH")
                    samples.append(off)
            data["physical_pfn_samples"] = len(samples)
            data["physical_pfn_samples_match"] = True
        return data

    def close(self):
        if self.registered:
            self.cuda.sync()
            self.cuda.call("cudaHostUnregister", self.tensor.data_ptr())
            self.registered = False
        self.tensor = None
        if self.mapping is not None:
            self.mapping.close()
            self.mapping = None
        if self.fd is not None:
            os.close(self.fd)
            self.fd = None


class Layer(DynamicLayer):
    def __init__(self, owner, index):
        super().__init__()
        self.owner = owner
        self.index = index
        self.length = 0
        self.dtype = torch.bfloat16
        self.device = torch.device("cuda")
        self.is_initialized = True

    def get_seq_length(self):
        return self.length

    def update(self, key, value, *args, **kwargs):
        owner = self.owner
        q = key.shape[-2]
        end = self.length + q
        if end > owner.capacity:
            raise RuntimeError("KV capacity exceeded")
        if owner.mode == "gpu":
            target = owner.resident[self.index]
            target[0, :, :, self.length : end, :].copy_(key)
            target[1, :, :, self.length : end, :].copy_(value)
            self.length = end
            return target[0, :, :, :end, :], target[1, :, :, :end, :]
        cuda = owner.cuda
        pitch = owner.capacity * owner.head_dim * 2
        rows = owner.batch * owner.heads
        width = q * owner.head_dim * 2
        # GPU-local contiguity copies are common to both host-buffer paths.
        incoming = (key.contiguous(), value.contiguous())
        for j, src in enumerate(incoming):
            stored = owner.pool.tensor[self.index, j]
            offset = self.length * owner.head_dim * 2
            if owner.mode == "cxl_bounce":
                staging = owner.staging[j]
                cuda.copy(
                    staging.data_ptr() + offset,
                    pitch,
                    src.data_ptr(),
                    width,
                    width,
                    rows,
                    2,
                )
                cuda.sync()
                copy_cpu_start = time.process_time_ns()
                copy_wall_start = time.perf_counter_ns()
                stored[:, :, self.length : end, :].copy_(
                    staging[:, :, self.length : end, :]
                )
                staging[:, :, :end, :].copy_(stored[:, :, :end, :])
                owner.cpu_copy_wall_ns += time.perf_counter_ns() - copy_wall_start
                owner.cpu_copy_cpu_ns += time.process_time_ns() - copy_cpu_start
                source = staging
                owner.cpu_copy_bytes += (q + end) * rows * owner.head_dim * 2
            else:
                cuda.copy(
                    stored.data_ptr() + offset,
                    pitch,
                    src.data_ptr(),
                    width,
                    width,
                    rows,
                    2,
                )
                cuda.sync()
                source = stored
            cuda.copy(
                owner.scratch[j].data_ptr(),
                pitch,
                source.data_ptr(),
                pitch,
                end * owner.head_dim * 2,
                rows,
                1,
            )
            owner.d2h_bytes += q * rows * owner.head_dim * 2
            owner.h2d_bytes += end * rows * owner.head_dim * 2
        self.length = end
        return owner.scratch[0, :, :, :end, :], owner.scratch[1, :, :, :end, :]


class ExplicitKV(Cache):
    def __init__(self, config, batch, capacity, mode):
        self.mode = mode
        self.batch = batch
        self.capacity = capacity
        self.heads = config.num_key_value_heads
        self.head_dim = config.head_dim
        self.cuda = Cuda()
        self.pool = None
        self.staging = None
        self.scratch = None
        self.resident = None
        self.h2d_bytes = self.d2h_bytes = self.cpu_copy_bytes = 0
        self.cpu_copy_cpu_ns = self.cpu_copy_wall_ns = 0
        shape = (
            config.num_hidden_layers,
            2,
            batch,
            self.heads,
            capacity,
            self.head_dim,
        )
        if mode == "gpu":
            self.resident = torch.empty(shape, dtype=torch.bfloat16, device="cuda")
        else:
            self.pool = HostPool(shape, mode.startswith("cxl_"), self.cuda)
            self.scratch = torch.empty(shape[1:], dtype=torch.bfloat16, device="cuda")
            if mode == "cxl_bounce":
                self.staging = torch.empty(
                    shape[1:], dtype=torch.bfloat16, pin_memory=True
                )
        super().__init__(
            layers=[Layer(self, i) for i in range(config.num_hidden_layers)]
        )

    def evidence(self):
        return {
            "mode": self.mode,
            "pool": self.pool.evidence() if self.pool else {"kind": "gpu_vram"},
            "explicit_cpu_copy_bytes": self.cpu_copy_bytes,
            "explicit_cpu_copy_cpu_s": self.cpu_copy_cpu_ns / 1e9,
            "explicit_cpu_copy_wall_s": self.cpu_copy_wall_ns / 1e9,
            "pinned_host_staging_bytes": self.staging.numel() * self.staging.element_size() if self.staging is not None else 0,
            "gpu_scratch_bytes": self.scratch.numel() * self.scratch.element_size() if self.scratch is not None else 0,
            "resident_gpu_kv_bytes": self.resident.numel() * self.resident.element_size() if self.resident is not None else 0,
            "logical_kv_capacity_bytes": self.capacity * self.batch * self.heads * self.head_dim * 2 * 2 * len(self.layers),
            "cuda_h2d_payload_bytes": self.h2d_bytes,
            "cuda_d2h_payload_bytes": self.d2h_bytes,
            "allocation_in_timing": False,
            "overlap": False,
            "confidential_mode": False,
        }

    def close(self):
        self.cuda.sync()
        self.layers = []
        self.staging = None
        self.scratch = None
        self.resident = None
        if self.pool:
            self.pool.close()
            self.pool = None
