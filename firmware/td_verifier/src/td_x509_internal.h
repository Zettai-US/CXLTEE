#ifndef CXLTEE_TD_X509_INTERNAL_H
#define CXLTEE_TD_X509_INTERNAL_H
#include "td_der.h"

typedef struct {
    td_der_t tbs, signature, serial, issuer, subject, cn, point;
    td_der_t aki, ski, sgx;
    uint64_t not_before, not_after;
    unsigned ca, path_len, has_path_len, key_usage;
} td_cert_t;

int td_cert_parse(td_der_t der, td_cert_t *out);
int td_sgx_extension(td_der_t value, td_pck_identity_t *out);
int td_x509_signature(td_der_t tbs, td_der_t signature, td_der_t point);
int td_x509_algorithm(td_der_t *reader);
int td_x509_signature_value(td_der_t *reader, td_der_t *signature);
int td_x509_serial(td_der_t *reader, td_der_t *serial);
td_x509_status_t td_crl_verify(td_der_t der, const td_cert_t *issuer,
                               td_der_t serial, uint64_t now, uint64_t *number);
#endif
