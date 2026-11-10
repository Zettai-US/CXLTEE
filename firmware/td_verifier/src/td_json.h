#ifndef CXLTEE_TD_JSON_INTERNAL_H
#define CXLTEE_TD_JSON_INTERNAL_H
#include "td_der.h"
/* Restricted Intel JSON grammar: objects, arrays, strings and unsigned integer
 * values. UTF-8 non-ASCII bytes are unsupported; JSON escapes are validated.
 * Security fields/keys below use exact unescaped spellings. */
int td_json_valid(td_der_t input);
int td_json_map(td_der_t object, const char *const *keys, size_t count, td_der_t *values);
int td_json_array(td_der_t input, td_der_t *contents);
int td_json_next(td_der_t *contents, td_der_t *item); /* 1 item, 0 end, -1 malformed */
int td_json_string(td_der_t input, td_der_t *value);
int td_json_equal(td_der_t input, const char *text);
int td_json_uint(td_der_t input, uint32_t limit, uint32_t *value);
int td_json_hex(td_der_t input, uint8_t *out, size_t len);
int td_json_date(td_der_t input, uint64_t *unix_time);
#endif
