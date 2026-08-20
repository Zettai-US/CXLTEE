/* fuzz_report.c — libFuzzer entry for the report parser.
 *
 * The report is attacker-influenced (untrusted host courier) and the deploy
 * target is MMU-less RV64, so the parser MUST never read out of bounds on ANY
 * input. This harness feeds arbitrary bytes; ASan/UBSan must stay silent and
 * the parser must always terminate with a status (never crash/hang).
 *
 *   clang -Iinclude -O1 -g -fsanitize=address,undefined,fuzzer \
 *       src/gv_reader.c src/gv_report.c src/gv_settings.c src/gv_status.c \
 *       fuzz/fuzz_report.c -o fuzz_report
 *   ./fuzz_report -max_len=8192 corpus/
 */
#include <stddef.h>
#include <stdint.h>
#include "gv_report.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    gv_report_t rep;
    gv_status_t st = gv_report_parse(data, size, &GV_SETTINGS_HOPPER, &rep);

    /* On success, every exposed pointer must lie within [data, data+size). */
    if (st == GV_OK) {
        if (rep.signed_len > size) __builtin_trap();
        if (rep.signed_data != data) __builtin_trap();
        const uint8_t *lo = data, *hi = data + size;
        if (rep.signature < lo || rep.signature + rep.signature_len > hi) __builtin_trap();
        if (rep.req_nonce < lo || rep.req_nonce + 32 > hi) __builtin_trap();
        for (unsigned i = 0; i < rep.num_blocks; i++) {
            const uint8_t *v = rep.blocks[i].value;
            if (v < lo || v + rep.blocks[i].value_size > hi) __builtin_trap();
        }
    }
    return 0;
}
