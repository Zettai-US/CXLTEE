"""Bounded GPU work for lifecycle injection; not a performance measurement.

The stock CUDA driver JITs this ordinary compute kernel inside the admitted
TD/GPU context. It reads the authenticated input and performs a finite serial
recurrence before publishing a marker. No device clock controls termination.
API references: https://docs.nvidia.com/cuda/cuda-driver-api/cuda_driver_api/group__CUDA__EXEC.html
https://docs.nvidia.com/cuda/cuda-driver-api/cuda_driver_api/group__CUDA__STREAM.html
"""
import ctypes as C
import hashlib

PTX = b'''.version 8.0
.target sm_80
.address_size 64
.visible .entry bounded_consumer(
    .param .u64 input_address, .param .u64 output_address,
    .param .u32 iterations)
{
    .reg .pred %p;
    .reg .b64 %rd<5>;
    .reg .b32 %r<5>;
    ld.param.u64 %rd0, [input_address];
    ld.param.u64 %rd1, [output_address];
    ld.param.u32 %r0, [iterations];
    ld.global.u32 %r1, [%rd0];
    mov.u32 %r2, 0;
    mov.u64 %rd2, %clock64;
loop_body:
    mad.lo.u32 %r1, %r1, 1664525, 1013904223;
    add.u32 %r2, %r2, 1;
    setp.lt.u32 %p, %r2, %r0;
    @%p bra loop_body;
    mov.u64 %rd3, %clock64;
    sub.u64 %rd4, %rd3, %rd2;
    st.global.u32 [%rd1], %r1;
    st.global.u32 [%rd1+4], %r2;
    st.global.u64 [%rd1+8], %rd4;
    ret;
}
'''


def recurrence(value, count):
    """Independent O(log count) CPU reference for repeated affine updates."""
    mask = 2**32 - 1
    mul, add = 1664525, 1013904223
    while count:
        if count & 1:
            value = (mul * value + add) & mask
        mul, add = (mul * mul) & mask, (mul * add + add) & mask
        count >>= 1
    return value


class BoundedConsumer:
    def __init__(self, cuda, iterations=50_000_000):
        assert 1 <= iterations <= 50_000_000
        self.cuda, self.iterations = cuda, iterations
        p, u = C.c_void_p, C.c_uint
        signatures = {
            'cuModuleLoadData': [C.POINTER(p), p],
            'cuModuleGetFunction': [C.POINTER(p), p, C.c_char_p],
            'cuModuleUnload': [p],
            'cuLaunchKernel': [p, u, u, u, u, u, u, u, p, C.POINTER(p), C.POINTER(p)],
            'cuStreamQuery': [p],
        }
        for name, args in signatures.items():
            f = getattr(cuda.library, name)
            f.argtypes, f.restype = args, C.c_int
        self.module, self.function = p(), p()
        self.image = C.create_string_buffer(PTX)
        cuda.call('cuModuleLoadData', C.byref(self.module), self.image)
        cuda.call('cuModuleGetFunction', C.byref(self.function), self.module, b'bounded_consumer')
        self.marker_gpu, self.marker_host = C.c_uint64(), p()
        cuda.call('cuMemAlloc_v2', C.byref(self.marker_gpu), 16)
        cuda.call('cuMemHostAlloc', C.byref(self.marker_host), 16, 0)

    def launch(self, gpu, stream):
        self.arguments = [C.c_uint64(gpu.value), C.c_uint64(self.marker_gpu.value), C.c_uint(self.iterations)]
        args = (C.c_void_p * 3)(*[C.cast(C.byref(x), C.c_void_p) for x in self.arguments])
        self.cuda.call('cuLaunchKernel', self.function, 1, 1, 1, 1, 1, 1, 0, stream, args, None)

    def marker(self, stream, input_word=0x63636363):
        self.cuda.call('cuMemcpyDtoHAsync_v2', self.marker_host, self.marker_gpu, 16, stream)
        self.cuda.call('cuStreamSynchronize', stream)
        words = C.cast(self.marker_host, C.POINTER(C.c_uint32))
        ticks = C.cast(C.c_void_p(self.marker_host.value + 8), C.POINTER(C.c_uint64))[0]
        assert words[0] == recurrence(input_word, self.iterations)
        assert words[1] == self.iterations
        return dict(kernel_output_matches_independent_reference=True, iterations=self.iterations,
                    observed_device_cycles=int(ticks), cycle_use='diagnostic only; no cross-device timing or termination',
                    ptx_sha256=hashlib.sha256(PTX).hexdigest())

    def close_drained(self):
        self.cuda.call('cuMemFree_v2', self.marker_gpu)
        self.cuda.call('cuMemFreeHost', self.marker_host)
        self.cuda.call('cuModuleUnload', self.module)
