/* Sanitized buffer/error-path tests. Python check_rm_kdf.py is the independent
 * cryptographic oracle; comparisons here exercise API ownership semantics. */
#include <stdio.h>
#include <string.h>
#include "cc_rm_kdf.h"

static int fails;
#define CHECK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); ++fails; } } while (0)
int main(void)
{
    static const uint32_t ids[] = {0, 1, 2, 3, 5, 7, 10,
        0x10000, 0x10001, 0x10002, 0x10003, 0x10004, 0x10005};
    static const uint32_t invalid[] = {4, 6, 8, 9, 11, 12, 0x10006, 0x20000, UINT32_MAX};
    uint8_t master[32], key[32], alias[33], next[32], zero[32] = {0};
    for (unsigned i = 0; i < 32; ++i) master[i] = (uint8_t)i;
    for (unsigned i = 0; i < sizeof ids / sizeof *ids; ++i) {
        CHECK(cc_rm_global_key_label(ids[i]) != NULL);
        CHECK(cc_rm_derive_global_key(master, ids[i], key) == CC_OK);
        memcpy(alias, master, 32);
        CHECK(cc_rm_derive_global_key(alias, ids[i], alias + 1) == CC_OK);
        CHECK(memcmp(alias + 1, key, 32) == 0);
        CHECK(cc_rm_update_global_key(key, ids[i], next) == CC_OK);
        CHECK(cc_rm_update_global_key(key, ids[i], key) == CC_OK);
        CHECK(memcmp(key, next, 32) == 0);
        CHECK(cc_rm_update_global_key(alias + 1, ids[i], alias) == CC_OK);
        CHECK(memcmp(alias, next, 32) == 0);
    }
    for (unsigned i = 0; i < sizeof invalid / sizeof *invalid; ++i) {
        CHECK(cc_rm_global_key_label(invalid[i]) == NULL);
        memset(key, 0xa5, 32);
        CHECK(cc_rm_derive_global_key(master, invalid[i], key) == CC_ERR_UNSUPPORTED);
        CHECK(memcmp(key, zero, 32) == 0);
        memset(key, 0xa5, 32);
        CHECK(cc_rm_update_global_key(key, invalid[i], key) == CC_ERR_UNSUPPORTED);
        CHECK(memcmp(key, zero, 32) == 0);
    }
    memset(key, 0xa5, 32);
    CHECK(cc_rm_derive_global_key(NULL, 0, key) == CC_ERR_NULL);
    CHECK(memcmp(key, zero, 32) == 0);
    memset(key, 0xa5, 32);
    CHECK(cc_rm_update_global_key(NULL, 0, key) == CC_ERR_NULL);
    CHECK(memcmp(key, zero, 32) == 0);
    CHECK(cc_rm_derive_global_key(master, 0, NULL) == CC_ERR_NULL);
    CHECK(cc_rm_update_global_key(master, 0, NULL) == CC_ERR_NULL);
    printf("RM KDF buffer tests: %s\n", fails ? "FAIL" : "PASS");
    return fails != 0;
}
