#ifndef CXLTEE_SB_TRUST_MMIO_H
#define CXLTEE_SB_TRUST_MMIO_H

#include <stdint.h>

/* Trust-control page shared across the measured boot lifecycle. Stage 1 locks
 * root/runtime/IOPMP state; the admitted S-mode Runtime may then commit the
 * verified GPU session and use write-only fabric key/KDF commands. */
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
#define SB_TRUST_KEY_STATUS             0x224u

#define SB_TRUST_KDF_EMK_WORD0          0x240u
#define SB_TRUST_KDF_EMK_WORDS          8u
#define SB_TRUST_KDF_COMMAND            0x260u
#define SB_TRUST_KDF_STATUS             0x264u
#define SB_TRUST_KDF_GENERATION         0x268u

/* Verified SDM/configuration evidence. Non-secret, write-once at COMMIT. */
#define SB_TRUST_ROOT_MEASUREMENT_WORD0 0x300u
#define SB_TRUST_ROOT_MEASUREMENT_WORDS 12u
#define SB_TRUST_ROOT_POLICY            0x330u
#define SB_TRUST_ROOT_COMMIT            0x334u
#define SB_TRUST_ROOT_GENERATION        0x338u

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
#define SB_TRUST_KEY_PRODUCER_DOMAIN    (UINT32_C(1) << 3)
#define SB_TRUST_KEY_ROTATE             (UINT32_C(1) << 8)
#define SB_TRUST_KEY_ROTATE_RX           (UINT32_C(1) << 9)
#define SB_TRUST_KEY_ROTATE_PRODUCER     (UINT32_C(1) << 10)
#define SB_TRUST_KEY_STATUS_INSTALL_DONE (UINT32_C(1) << 0)
#define SB_TRUST_KEY_STATUS_ROTATE_DONE  (UINT32_C(1) << 1)
#define SB_TRUST_KEY_STATUS_ERROR        (UINT32_C(1) << 2)

#define SB_TRUST_KDF_SEED                (UINT32_C(1) << 0)
#define SB_TRUST_KDF_DERIVE              (UINT32_C(1) << 1)
#define SB_TRUST_KDF_CLEAR_ERROR         (UINT32_C(1) << 2)
#define SB_TRUST_KDF_STATUS_SEEDED       (UINT32_C(1) << 0)
#define SB_TRUST_KDF_STATUS_BUSY         (UINT32_C(1) << 1)
#define SB_TRUST_KDF_STATUS_DONE         (UINT32_C(1) << 2)
#define SB_TRUST_KDF_STATUS_ERROR        (UINT32_C(1) << 3)
#define SB_TRUST_KDF_STATUS_SEED_DONE    (UINT32_C(1) << 4)
#define SB_TRUST_KDF_STATUS_DERIVE_DONE  (UINT32_C(1) << 5)

#define SB_TRUST_STATUS_ROOT_READY        (UINT32_C(1) << 5)
#define SB_TRUST_STATUS_ROOT_SEEN         (UINT32_C(1) << 6)
#define SB_TRUST_STATUS_ROOT_LOST         (UINT32_C(1) << 7)
#define SB_TRUST_STATUS_ROOT_REFRESH_CURRENT (UINT32_C(1) << 8)
#define SB_TRUST_STATUS_RUNTIME_VALID      (UINT32_C(1) << 0)
#define SB_TRUST_STATUS_DEBUG_POLICY_OK    (UINT32_C(1) << 1)
#define SB_TRUST_STATUS_ATTESTATION_AUTHORIZED (UINT32_C(1) << 2)
#define SB_TRUST_STATUS_IOPMP_LOCKED       (UINT32_C(1) << 3)
#define SB_TRUST_STATUS_EVIDENCE_ERROR      (UINT32_C(1) << 4)
#define SB_TRUST_ROOT_AUTHENTICATED       (UINT32_C(1) << 0)
#define SB_TRUST_ROOT_PRODUCTION          (UINT32_C(1) << 1)
#define SB_TRUST_ROOT_DEBUG_LOCKED        (UINT32_C(1) << 2)
#define SB_TRUST_ROOT_MANAGED_DEPLOYMENT (UINT32_C(1) << 3)
#define SB_TRUST_STATUS_MANAGED_DEPLOYMENT (UINT32_C(1) << 9)
#define SB_TRUST_ROOT_COMMIT_VALID        (UINT32_C(1) << 0)

static inline uint32_t sb_trust_iopmp_control(int enable,
                                              int allow_read,
                                              int allow_write)
{
    return (enable ? SB_TRUST_IOPMP_ENABLE : 0u) |
           (allow_read ? SB_TRUST_IOPMP_ALLOW_READ : 0u) |
           (allow_write ? SB_TRUST_IOPMP_ALLOW_WRITE : 0u);
}

#endif
