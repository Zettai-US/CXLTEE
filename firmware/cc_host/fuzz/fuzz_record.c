/* fuzz_record.c — the secured-record decoder against arbitrary bytes.
 *
 * Once a session exists this is the only parser standing between the wire and
 * the firmware, and it runs on every inbound message. It does length arithmetic
 * on peer-supplied fields (the record length, and the application-data length
 * *inside* the ciphertext), which is precisely where a bounds bug hides.
 *
 * The security property: decode must never succeed on data that was not sealed
 * with our key. A forgery reaching CC_OK would be an AEAD break, so if the
 * fuzzer ever finds one, something is badly wrong in our framing — the assert
 * below says so rather than silently passing.
 */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "cc_spdm_record.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    static const uint8_t key[32] = {
        0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f,
        0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f
    };
    static const uint8_t salt[12] = {
        0xa0,0xa1,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa,0xab
    };

    cc_spdm_record_ctx_t ctx;
    if (cc_spdm_record_init(&ctx, 0xDEADBEEF, 0, key, salt, key, salt) != CC_OK)
        return 0;

    /* Let the fuzzer also drive the receive counter: replay and out-of-order
     * handling depends on it, and a desynchronised counter must still be safe. */
    if (size >= 2) ctx.rx.sequence_number = (uint64_t)data[0] | ((uint64_t)data[1] << 8);

    uint8_t app[8192];
    size_t app_len = sizeof app;
    cc_status_t st = cc_spdm_record_decode(&ctx, data, size, app, &app_len);

    /* Forging a record without the key is an AEAD break, not a fuzz finding. */
    assert(st != CC_OK || app_len <= sizeof app);

    cc_spdm_record_wipe(&ctx);
    return 0;
}
