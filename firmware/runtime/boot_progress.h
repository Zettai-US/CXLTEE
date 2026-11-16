#ifndef CXLTEE_RUNTIME_BOOT_PROGRESS_H
#define CXLTEE_RUNTIME_BOOT_PROGRESS_H

/* Public diagnostic milestones, never an admission or authentication result.
 * Only literal phase numbers are exported through the existing read-only JTAG
 * observation. No key material, peer input or secret-dependent error details.
 */
enum {
    CXLTEE_RUNTIME_ENTER = 1,
    CXLTEE_RUNTIME_GPU_POLICY,
    CXLTEE_RUNTIME_IDENTITY_OPEN,
    CXLTEE_RUNTIME_IDENTITY_OPENED,
    CXLTEE_RUNTIME_WAIT_TD,
    CXLTEE_RUNTIME_TD_READY,
    CXLTEE_RUNTIME_CLOCK_READY,
    CXLTEE_RUNTIME_TD_ADMITTED,
    CXLTEE_RUNTIME_GPU_SESSION,
    CXLTEE_RUNTIME_GPU_VERIFIED,
    CXLTEE_RUNTIME_RM_KEYS,
    CXLTEE_RUNTIME_RM_READY,
    /* Explicit values preserve existing externally decoded phase numbers. */
    CXLTEE_RUNTIME_GPU_KEYED = 0x20,
    CXLTEE_RUNTIME_GPU_CERT_PARSE,
    CXLTEE_RUNTIME_GPU_CERT_VERIFY,
    CXLTEE_RUNTIME_GPU_PEER_AUTH,
    CXLTEE_RUNTIME_GPU_ATTEST,
    CXLTEE_RUNTIME_GPU_REPORT_VERIFY,
    CXLTEE_RUNTIME_GPU_BOOT_KEYS,
    CXLTEE_RUNTIME_GPU_BOOT_CERT_VERIFY
};

#endif
