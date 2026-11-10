#ifndef CXLTEE_TD_X509_TEST_H
#define CXLTEE_TD_X509_TEST_H
#include "td_x509.h"
#ifndef TD_X509_TEST_ROOT
#error "Alternate root API is restricted to a separate test build"
#endif
td_x509_status_t td_x509_test_pck(td_der_t root, td_der_t leaf, td_der_t ca,
                                 td_der_t root_crl, td_der_t pck_crl,
                                 uint64_t now, td_pck_identity_t *out);
td_x509_status_t td_x509_test_signer(td_der_t root, td_der_t leaf,
                                    td_der_t crl, uint64_t now, uint8_t out[65]);
#endif
