#ifndef CXLTEE_TD_QUOTE_H
#define CXLTEE_TD_QUOTE_H

#include <stddef.h>
#include <stdint.h>

#define TD_QUOTE_MAX_BYTES 16384u
#define TD_QUOTE_MAX_PCK_CHAIN_BYTES 12288u
#define TD_QUOTE_MAX_AUTH_BYTES 1024u

typedef enum {
    TD_QUOTE_OK = 0,
    TD_QUOTE_ERR_NULL,
    TD_QUOTE_ERR_LENGTH,
    TD_QUOTE_ERR_UNSUPPORTED,
    TD_QUOTE_ERR_FORMAT,
    TD_QUOTE_ERR_ALIAS,
    TD_QUOTE_ERR_SIGNATURE,
    TD_QUOTE_ERR_BINDING
} td_quote_status_t;

/* Borrowed views: syntax only, no authentication. All pointers refer to the
 * caller's immutable private input. Never parse or verify directly from host
 * writable MMIO/DMA memory. Input must outlive every use of this view. */
typedef struct {
    uint16_t version;
    uint16_t body_type; /* 2: TDX 1.0; 3: TDX 1.5. V4 implies type 2. */
    const uint8_t *signed_data;
    size_t signed_len;
    const uint8_t *report;
    size_t report_len;
    const uint8_t *quote_signature;     /* raw r||s, 64 bytes */
    const uint8_t *attestation_key;     /* raw x||y, 64 bytes */
    const uint8_t *qe_report;           /* SGX report body, 384 bytes */
    const uint8_t *qe_report_signature; /* raw r||s, 64 bytes */
    const uint8_t *qe_auth_data;
    size_t qe_auth_len;
    const uint8_t *pck_chain;           /* unvalidated type-5 PEM bytes */
    size_t pck_chain_len;
} td_quote_view_t;

/* Output is zero on failure, except NULL/overlapping output is not written.
 * Accepts v4 TDX1.0 and v5 TDX1.0/1.5 only, ECDSA-P256, Intel QE vendor,
 * certification type 6 containing type 5, exact lengths and zero reserved
 * header. Other formats must not silently be interpreted as these versions. */
td_quote_status_t td_quote_parse(const uint8_t *quote, size_t quote_len,
                                td_quote_view_t *out);

/* PARTIAL cryptographic check, NEVER a TD admission decision.
 * Re-parses immutable private quote; verifies QE signature using the supplied
 * P-256 uncompressed point, attestation-key/auth hash binding, and quote
 * signature. Requires the reserved second half of QE REPORTDATA to be zero.
 * Does NOT authenticate the supplied PCK key, PEM chain, revocations, time,
 * TCB/QE identity, TD attributes/measurements, or TD REPORTDATA freshness.
 * Even an attacker-controlled PCK key can pass these signature checks.
 * A complete internal verifier must validate ALL those requirements before
 * releasing any key. There is deliberately no runtime admission API here. */
td_quote_status_t td_quote_check_signature_links(const uint8_t *quote,
                                                size_t quote_len,
                                                const uint8_t pck_point[65]);

#endif
