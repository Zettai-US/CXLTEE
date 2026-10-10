/* Native memory boundary only. Does not emulate an IOMMU, caches, or GPU CC. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "uvm_cxlcc_buffer_provider.h"
typedef struct uvm_gpu_struct uvm_gpu_t;
typedef struct { NvU64 address; int aperture; bool is_virtual, is_unprotected; } uvm_gpu_address_t;
enum { UVM_APERTURE_MAX = 9 };
typedef struct { NvU64 size; unsigned id; bool cpu, gpu, shared; NvU8 bytes[4096]; } uvm_mem_t;
static unsigned native_step, native_fail, allocs, frees, barriers, native_events[128], native_count;
static uvm_mem_t *allocations[8];
static void (*before_free)(uvm_mem_t *);
static NV_STATUS native_boundary(void) { return ++native_step == native_fail ? NV_ERR_NO_MEMORY : NV_OK; }
static void record(unsigned event) { assert(native_count < 128); native_events[native_count++] = event; }
static NV_STATUS uvm_mem_alloc_sysmem_dma(NvU64 size, uvm_gpu_t *gpu, void *unused, uvm_mem_t **out)
{
    NV_STATUS status = native_boundary();
    assert(size <= 4096 && gpu && !unused);
    if (status != NV_OK) return status; /* NVIDIA leaves out untouched on error. */
    assert(allocs < 8);
    *out = calloc(1, sizeof(**out)); assert(*out);
    (*out)->size = size; (*out)->id = allocs; (*out)->shared = true;
    allocations[allocs++] = *out;
    return NV_OK;
}
static NV_STATUS uvm_mem_map_cpu_kernel(uvm_mem_t *mem)
{
    NV_STATUS status = native_boundary();
    if (status == NV_OK) mem->cpu = true;
    return status;
}
static NV_STATUS uvm_mem_map_gpu_kernel(uvm_mem_t *mem, uvm_gpu_t *gpu)
{
    NV_STATUS status = native_boundary(); assert(gpu);
    if (status == NV_OK) mem->gpu = true;
    return status;
}
static void *uvm_mem_get_cpu_addr_kernel(uvm_mem_t *mem) { assert(mem->cpu); return mem->bytes; }
static uvm_gpu_address_t uvm_gpu_address_virtual(NvU64 va)
{
    return (uvm_gpu_address_t){va, UVM_APERTURE_MAX, true, false};
}
static uvm_gpu_address_t uvm_mem_gpu_address_virtual_kernel(uvm_mem_t *mem, uvm_gpu_t *gpu)
{
    uvm_gpu_address_t a = uvm_gpu_address_virtual((mem->id + 1) * 0x10000);
    assert(gpu && mem->gpu); a.is_unprotected = mem->shared; return a;
}
static void uvm_mem_unmap_gpu_kernel(uvm_mem_t *mem, uvm_gpu_t *gpu)
{
    assert(gpu); if (!mem->gpu) return;
    mem->gpu = false; record(60 + mem->id);
}
static void uvm_mem_unmap_cpu_kernel(uvm_mem_t *mem)
{
    if (!mem->cpu) return;
    mem->cpu = false; record(70 + mem->id);
}
static void uvm_mem_free(uvm_mem_t *mem)
{
    if (!mem) return;
    if (before_free) before_free(mem);
    record(80 + mem->id); assert(allocations[mem->id] == mem);
    allocations[mem->id] = NULL; frees++; free(mem);
}
#define mb() (++barriers)
static void reset_native(void)
{
    unsigned i;
    for (i = 0; i < 8; ++i) assert(!allocations[i]);
    native_step = native_fail = allocs = frees = barriers = native_count = 0;
}
