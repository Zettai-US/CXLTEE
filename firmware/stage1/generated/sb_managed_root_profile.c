#include "sb_managed_root.h"
/* No board is admitted without an explicit deployment build profile. */
int sb_managed_root_load_uid(uint8_t uid_le[8]) {
    if(uid_le)for(unsigned i=0;i<8;i++)uid_le[i]=0;
    return 0;
}
