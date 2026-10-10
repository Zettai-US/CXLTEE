/* Only user-copy/FD and handler boundaries are substituted. The router is
 * extracted from the actual patched driver; global fatal state is simulated.
 */
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "nvtypes.h"
#include "nvstatus.h"
#define __user
#define BUILD_BUG_ON(expr) _Static_assert(!(expr), #expr)
typedef struct {
    NvU8 gpu_uuid[16];
    NvU64 request_id;
    NvU32 fault, verified, stage, reservations, submissions;
    NV_STATUS rmStatus;
} UVM_TEST_CXLCC_P1_PARAMS;
struct file { int initialized; };
static int copy_fails;
static int handler_calls;
static NV_STATUS global_status = NV_ERR_GENERIC;
static int copy_from_user(void *dst, const void *src, size_t size)
{
    if (copy_fails == 1) return 1;
    memcpy(dst, src, size);
    return 0;
}
static int copy_to_user(void *dst, const void *src, size_t size)
{
    if (copy_fails == 2) return 1;
    memcpy(dst, src, size);
    return 0;
}
static int uvm_fd_va_space(struct file *filp) { return filp->initialized; }
static NV_STATUS uvm_test_cxlcc_p1(UVM_TEST_CXLCC_P1_PARAMS *params, struct file *filp)
{
    assert(filp->initialized);
    handler_calls++;
    params->verified = 0;
    params->stage = 6;
    params->reservations = params->submissions = 1;
    return global_status;
}

