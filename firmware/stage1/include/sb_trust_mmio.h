#ifndef CXLTEE_SB_TRUST_MMIO_H
#define CXLTEE_SB_TRUST_MMIO_H

#include <stdint.h>

/* Stage 1-only trust-control page; keep outside the S-mode PMP whitelist. */
#define SB_TRUST_STATUS                 0x000u
#define SB_TRUST_MEASUREMENT_WORD0      0x100u
#define SB_TRUST_MEASUREMENT_WORDS      12u
#define SB_TRUST_SECURITY_VERSION       0x130u
#define SB_TRUST_EVIDENCE_COMMIT        0x134u
#define SB_TRUST_ATTEST_SESSION_LO      0x138u
#define SB_TRUST_ATTEST_SESSION_HI      0x13cu
#define SB_TRUST_ATTEST_COMMIT          0x140u

#define SB_TRUST_IOPMP_INDEX            0x180u
#define SB_TRUST_IOPMP_CONTROL          0x184u
#define SB_TRUST_IOPMP_BASE_LO          0x188u
#define SB_TRUST_IOPMP_BASE_HI          0x18cu
#define SB_TRUST_IOPMP_LIMIT_LO         0x190u
#define SB_TRUST_IOPMP_LIMIT_HI         0x194u
#define SB_TRUST_IOPMP_SOURCE_MASK      0x198u
#define SB_TRUST_IOPMP_COMMAND          0x19cu

#define SB_TRUST_KEY_WORD0              0x200u
#define SB_TRUST_KEY_WORDS              8u
#define SB_TRUST_KEY_COMMAND            0x220u

#define SB_TRUST_EVIDENCE_MEASUREMENT   (UINT32_C(1) << 0)
#define SB_TRUST_EVIDENCE_DEBUG_COMMIT  (UINT32_C(1) << 1)
#define SB_TRUST_EVIDENCE_DEBUG_ALLOW   (UINT32_C(1) << 2)
#define SB_TRUST_ATTEST_COMMIT_VALID    (UINT32_C(1) << 0)
#define SB_TRUST_ATTEST_ALLOW           (UINT32_C(1) << 1)

#define SB_TRUST_IOPMP_ENABLE           (UINT32_C(1) << 0)
#define SB_TRUST_IOPMP_ALLOW_READ       (UINT32_C(1) << 1)
#define SB_TRUST_IOPMP_ALLOW_WRITE      (UINT32_C(1) << 2)
#define SB_TRUST_IOPMP_COMMIT           (UINT32_C(1) << 0)
#define SB_TRUST_IOPMP_LOCK             (UINT32_C(1) << 1)

#define SB_TRUST_KEY_INSTALL            (UINT32_C(1) << 0)
#define SB_TRUST_KEY_DIRECTION_RX       (UINT32_C(1) << 1)
#define SB_TRUST_KEY_NEXT               (UINT32_C(1) << 2)
#define SB_TRUST_KEY_ROTATE             (UINT32_C(1) << 8)
#define SB_TRUST_KEY_ROTATE_RX           (UINT32_C(1) << 9)

static inline uint32_t sb_trust_iopmp_control(int enable,
                                              int allow_read,
                                              int allow_write)
{
    return (enable ? SB_TRUST_IOPMP_ENABLE : 0u) |
           (allow_read ? SB_TRUST_IOPMP_ALLOW_READ : 0u) |
           (allow_write ? SB_TRUST_IOPMP_ALLOW_WRITE : 0u);
}

#endif
