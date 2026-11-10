#ifndef CXLTEE_TD_PEM_INTERNAL_H
#define CXLTEE_TD_PEM_INTERNAL_H
#include "td_quote.h"
#include "td_x509.h"
#define TD_PEM_WORKSPACE_BYTES (TD_QUOTE_MAX_PCK_CHAIN_BYTES / 4u * 3u)
/* Internal decoder: input, scratch and output descriptors must be disjoint.
 * Decode exactly three CERTIFICATE blocks, with canonical base64 padding.
 * This checks encoding only, not DER syntax, certificate identity or trust.
 * Descriptors are zero on failure; scratch may contain partial PUBLIC bytes. */
int td_pem_chain(td_der_t input, uint8_t *scratch, size_t capacity, td_der_t certs[3]);
#endif
