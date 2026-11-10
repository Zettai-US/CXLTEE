#include "td_enroll.h"
#include <assert.h>
#include <string.h>
int main(void)
{
    td_enroll_t empty={0};td_admission_t out;
    memset(&out,0x5a,sizeof out);
    assert(td_enroll_take_admission(&empty,&out)==TD_ENROLL_ERR_STATE);
    const uint8_t *p=(const uint8_t *)&out;
    for(size_t i=0;i<sizeof out;++i)assert(!p[i]);
    assert(td_enroll_take_admission(&empty,(td_admission_t *)(void *)&empty)==TD_ENROLL_ERR_ALIAS);
    assert(td_enroll_take_admission(NULL,&out)==TD_ENROLL_ERR_NULL);
    return 0;
}
