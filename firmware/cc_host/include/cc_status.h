/* cc_status.h — status codes for the CC-session engine (WS-6a).
 *
 * Same discipline as the GPU-Verifier: every call returns a status, never a
 * bool; CC_OK == 0 so `if (st)` reads as "failed". Fail-closed everywhere.
 */
#ifndef CC_STATUS_H
#define CC_STATUS_H

typedef enum {
    CC_OK = 0,
    CC_ERR_NULL,          /* null argument */
    CC_ERR_SIZE,          /* bad length / buffer too small */
    CC_ERR_IV_OVERFLOW,   /* message counter exhausted — MUST NOT wrap (IV reuse) */
    CC_ERR_AUTH,          /* GCM tag mismatch — ciphertext not authentic */
    CC_ERR_WEAK_KEY,      /* derived key is all-zero (LCEs reject; treat as fatal) */
    CC_ERR_UNSUPPORTED,   /* unsupported parameter / algorithm not offered */
    CC_ERR_RESP_CODE,     /* wrong SPDM response code for the request sent */
    CC_ERR_TRAILING,      /* unexpected trailing bytes — refuse rather than guess */
    CC_ERR_SPDM_ERROR,    /* peer returned an SPDM ERROR response */
    CC_ERR_STATE,         /* operation attempted in the wrong session state */
    CC_ERR_VERIFY,        /* signature or HMAC over the transcript did not verify */
    CC_ERR_INTERNAL       /* invariant violated */
} cc_status_t;

const char *cc_status_str(cc_status_t s);

#endif /* CC_STATUS_H */
