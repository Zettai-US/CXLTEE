#include "stream_api.h"
#include <errno.h>
#define __user
#define CONFIG_X86_64 1
#define X86_FEATURE_TDX_GUEST 1
#define CAP_SYS_ADMIN 1
#define BUILD_BUG_ON(x) _Static_assert(!(x), "ABI size")
struct file { unsigned live; };
static bool authorized = true, tdx_guest = true, interrupt_lock;
static bool uvm_cxltee_native_stream = true, uvm_cxltee_native_probe = true;
static bool probe_used;
static CXLTEE_NATIVE_PROBE_PARAMS saved_result;
static struct { bool conf_computing_enabled; } g_uvm_global = {true};
static unsigned probe_mutex;
static bool capable(unsigned capability) { assert(capability == CAP_SYS_ADMIN); return authorized; }
static bool boot_cpu_has(unsigned feature) { assert(feature == X86_FEATURE_TDX_GUEST); return tdx_guest; }
static bool uvm_fd_va_space(struct file *f) { return f->live; }
static unsigned copy_from_user(void *dst, const void *src, size_t n) { memcpy(dst, src, n); return 0; }
static unsigned copy_to_user(void *dst, const void *src, size_t n) { memcpy(dst, src, n); return 0; }
static bool access_ok(void *p, size_t n) { return p && n; }
static void *kvcalloc(size_t n, size_t size, int flags) { (void)flags; return allocate(n * size, true); }
static void kvfree(void *p) { kfree(p); }
static int mutex_lock_interruptible(unsigned *m) {
    assert(!*m); if (interrupt_lock) return -1; *m=1; return 0;
}
static void mutex_unlock(unsigned *m) { assert(*m == 1); *m=0; }
static NV_STATUS uvm_global_get_status(void) { return fatals ? NV_ERR_GENERIC : NV_OK; }
