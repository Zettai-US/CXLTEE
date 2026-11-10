/* Restricted JSON parser only: no signature, trust or admission claims. */
#include "td_json.h"
#include "td_collateral.h"
#include <stdint.h>
#include <stddef.h>

static void visit(td_der_t input, unsigned depth)
{
    static const char *const keys[] = {
        "tcbInfo","enclaveIdentity","signature","tcb","tcbLevels","tdxModule",
        "tdxModuleIdentities","sgxtcbcomponents","tdxtcbcomponents","svn","id",
        "issueDate","nextUpdate","tcbDate","isvsvn","attributes","miscselect",
        "pcesvn","mrsigner","tcbStatus","advisoryIDs","tcbEvaluationDataNumber",
        "pceId","fmspc","version","attributesMask","miscselectMask","isvprodid",
        "tcbType","category","type"
    };
    td_der_t fields[31], list, item, text;
    uint8_t hex[64];
    uint64_t date;
    uint32_t integer;
    if (depth >= 12) return;
    (void)td_json_valid(input);
    (void)td_json_uint(input, UINT32_MAX, &integer);
    (void)td_json_date(input, &date);
    (void)td_json_hex(input, hex, sizeof(hex));
    (void)td_json_string(input, &text);
    if (td_json_map(input, keys, 31, fields))
        for (unsigned i = 0; i < 31; ++i)
            if (fields[i].len) visit(fields[i], depth+1);
    if (td_json_array(input, &list))
        while (td_json_next(&list, &item) > 0) visit(item, depth+1);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size <= TD_COLLATERAL_MAX_JSON) visit((td_der_t){data,size},0);
    return 0;
}
