#ifndef CXLTEE_TD_DER_INTERNAL_H
#define CXLTEE_TD_DER_INTERNAL_H
#include "td_x509.h"

/* One canonical definite-length single-byte-tag DER element. */
int td_der_take(td_der_t *reader, uint8_t tag, td_der_t *value, td_der_t *encoded);
int td_der_one(td_der_t encoded, uint8_t tag, td_der_t *value);
int td_der_uint(td_der_t encoded_value, uint64_t *value);
int td_der_positive(td_der_t encoded_value, td_der_t *normalized);
int td_der_time(td_der_t *reader, uint64_t *unix_seconds);
int td_der_equal(td_der_t a, td_der_t b);
int td_der_overlap(td_der_t a, const void *out, size_t out_len);
#endif
