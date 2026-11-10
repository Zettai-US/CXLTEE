#include "td_quote.h"
#include <assert.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    td_quote_view_t v;
    memset(&v, 0xa5, sizeof(v));
    if (td_quote_parse(data, size, &v) == TD_QUOTE_OK) {
        assert(v.signed_data == data && v.signed_len < size);
        assert(v.report >= data && v.report_len <= size - (size_t)(v.report - data));
        assert(v.pck_chain >= data && v.pck_chain_len == size - (size_t)(v.pck_chain - data));
        assert(v.qe_auth_len <= TD_QUOTE_MAX_AUTH_BYTES);
        assert(v.version == 4 || v.version == 5);
    } else {
        const unsigned char zeros[sizeof(v)] = {0};
        assert(memcmp(&v, zeros, sizeof(v)) == 0);
    }
    return 0;
}
