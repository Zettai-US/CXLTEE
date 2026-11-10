#ifndef CXLTEE_TD_X509_H
#define CXLTEE_TD_X509_H
#include <stddef.h>
#include <stdint.h>

#define TD_X509_MAX_CERT_BYTES 4096u
#define TD_X509_MAX_CRL_BYTES 16384u
#define TD_X509_MAX_REVOKED 1024u

typedef struct { const uint8_t *data; size_t len; } td_der_t;
typedef enum {
    TD_X509_OK = 0, TD_X509_ERR_NULL, TD_X509_ERR_FORMAT,
    TD_X509_ERR_TIME, TD_X509_ERR_CHAIN, TD_X509_ERR_SIGNATURE,
    TD_X509_ERR_REVOKED, TD_X509_ERR_PROFILE, TD_X509_ERR_ALIAS
} td_x509_status_t;

typedef struct {
    uint8_t point[65];
    uint8_t ppid[16], cpu_svn[16], component_svn[16];
    uint8_t fmspc[6], pce_id[2];
    uint16_t pce_svn;
    uint8_t sgx_type; /* 0 processor, 1 platform */
    uint8_t platform_instance_id[16];
    uint8_t dynamic_platform, cached_keys, smt_enabled;
    uint64_t root_crl_number, pck_crl_number;
} td_pck_identity_t;

/* Strict Intel profile, compiled production root only. All DER inputs must be
 * bounded IMMUTABLE PRIVATE snapshots for the entire call. Input pointer/length
 * descriptors themselves are trusted firmware objects, never wire pointers.
 * now_unix must come from a trusted firmware time provider. There is currently
 * no deployed provider or runtime wiring; a host timestamp is NOT sufficient.
 * These functions authenticate certificate/CRL data, NOT a complete TD quote,
 * software identity, TCB status, control session, or admission decision.
 * Output is zero on error except NULL/overlapping output is never written. */
td_x509_status_t td_x509_verify_pck_ca(td_der_t ca, td_der_t root_crl,
                                      td_der_t pck_crl, uint64_t now_unix);
td_x509_status_t td_x509_verify_pck(td_der_t leaf, td_der_t ca,
                                   td_der_t root_crl, td_der_t pck_crl,
                                   uint64_t now_unix, td_pck_identity_t *out);
td_x509_status_t td_x509_verify_tcb_signer(td_der_t leaf, td_der_t root_crl,
                                          uint64_t now_unix, uint8_t point[65]);
#endif
