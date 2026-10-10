#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "nvtypes.h"
#include "nvstatus.h"
#include "uvm_cxlcc_p1_lease.h"

int main(void)
{
    cxlcc_p1_lease_t lease = {0};
    NvU8 gpu[16] = {1}, other_gpu[16] = {2};
    unsigned cases = 0;
    assert(cxlcc_p1_begin(&lease, gpu, 0, 0) == CXLCC_P1_REJECT);
    assert(!lease.seen);
    cases++;
    assert(cxlcc_p1_begin(&lease, gpu, 1, 0) == CXLCC_P1_NEW);
    assert(lease.stage == CXLCC_P1_NEW_STAGE && lease.reservations == 0);
    assert(cxlcc_p1_begin(&lease, gpu, 1, 0) == CXLCC_P1_REJECT);
    cases++;
    lease.stage = CXLCC_P1_VERIFIED;
    lease.reservations = lease.submissions = lease.verified = 1;
    cxlcc_p1_finish(&lease, NV_OK);
    assert(cxlcc_p1_begin(&lease, gpu, 1, 0) == CXLCC_P1_REPLAY);
    assert(lease.reservations == 1 && lease.submissions == 1 && lease.verified == 1);
    cases++;
    assert(cxlcc_p1_begin(&lease, gpu, 2, 0) == CXLCC_P1_NEW);
    assert(lease.reservations == 0 && lease.verified == 0);
    cxlcc_p1_finish(&lease, NV_ERR_NO_MEMORY);
    assert(!lease.poisoned);
    assert(cxlcc_p1_begin(&lease, gpu, 2, 0) == CXLCC_P1_REPLAY);
    cases++;
    assert(cxlcc_p1_begin(&lease, gpu, 1, 0) == CXLCC_P1_REJECT);
    assert(lease.request_id == 2);
    cases++;
    assert(cxlcc_p1_begin(&lease, other_gpu, 3, 0) == CXLCC_P1_REJECT);
    assert(lease.request_id == 2);
    cases++;
    assert(cxlcc_p1_begin(&lease, gpu, 3, 0) == CXLCC_P1_NEW);
    lease.stage = CXLCC_P1_RESERVED;
    cxlcc_p1_finish(&lease, NV_ERR_GENERIC);
    assert(lease.poisoned && !lease.verified);
    assert(cxlcc_p1_begin(&lease, gpu, 4, 0) == CXLCC_P1_REJECT);
    assert(cxlcc_p1_begin(&lease, gpu, 3, 0) == CXLCC_P1_REPLAY);
    cases++;
    memset(&lease, 0, sizeof(lease));
    assert(cxlcc_p1_begin(&lease, gpu, 1, 0) == CXLCC_P1_NEW);
    cxlcc_p1_finish(&lease, NV_ERR_NO_MEMORY);
    assert(cxlcc_p1_begin(&lease, gpu, 1, 1) == CXLCC_P1_REJECT);
    assert(lease.poisoned && !lease.verified);
    cases++;
    printf("PASS: %u single-lease cases (no GPU)\n", cases);
    return 0;
}
