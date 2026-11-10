#include "td_pem.h"
#include <assert.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data,size_t size)
{
    uint8_t workspace[TD_PEM_WORKSPACE_BYTES];
    td_der_t certs[3];
    size_t capacity=size?((size_t)data[0]*37)%sizeof(workspace):0;
    for (unsigned trial=0;trial<2;++trial) {
        int ok=td_pem_chain((td_der_t){data,size},workspace,trial?capacity:sizeof(workspace),certs);
        if (ok) {
            for (unsigned i=0;i<3;++i) {
                assert(certs[i].len && certs[i].len<=TD_X509_MAX_CERT_BYTES);
                assert(certs[i].data>=workspace && certs[i].data+certs[i].len<=workspace+sizeof(workspace));
            }
        } else {
            const uint8_t zero[sizeof(certs)]={0};
            assert(!memcmp(certs,zero,sizeof(certs)));
        }
    }
    return 0;
}
