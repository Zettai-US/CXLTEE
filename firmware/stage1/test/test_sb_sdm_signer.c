#include <stdio.h>
#include <string.h>

#include "sb_sdm_signer.h"
#include "bearssl.h"
#include "../../tests/fcs_key_object_fixture.h"

#define MAX_CALLS 8u
#define MAX_WORDS 100u

typedef struct {
    unsigned call;
    int fail_call;
    size_t short_sign_words;
    uint32_t requests[MAX_CALLS][MAX_WORDS];
    size_t request_counts[MAX_CALLS];
    uint16_t commands[MAX_CALLS];
    sb_sdm_mailbox_mode_t modes[MAX_CALLS];
    int sign_with_test_key;
} fake_t;

static fake_t *active_fake;
static uint8_t test_private_key[48];

static void require(int condition, const char *label)
{
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", label);
        __builtin_trap();
    }
    printf("PASS: %s\n", label);
}

sb_sdm_mailbox_status_t sb_sdm_mailbox_command_mode(
    sb_sdm_mailbox_t *mailbox, uint16_t command,
    sb_sdm_mailbox_mode_t mode,
    const uint32_t *request_words, size_t request_word_count,
    uint32_t *response_words, size_t response_capacity_words,
    size_t *response_word_count)
{
    fake_t *fake = active_fake;
    unsigned call = fake->call++;
    (void)mailbox;
    require(call < MAX_CALLS, "fake command capacity not exceeded");
    require(request_word_count <= MAX_WORDS,
            "fake request capacity not exceeded");
    fake->commands[call] = command;
    fake->modes[call] = mode;
    fake->request_counts[call] = request_word_count;
    if (request_word_count != 0u)
        memcpy(fake->requests[call], request_words,
               request_word_count * sizeof request_words[0]);
    *response_word_count = 0u;
    if ((int)(call + 1u) == fake->fail_call)
        return SB_SDM_MAILBOX_RESPONSE_ERROR;
    if (command == 0x0a0u) {
        require(response_capacity_words == 1u, "open capacity is one word");
        response_words[0] = UINT32_C(0x11223344);
        *response_word_count = 1u;
    } else if (command == 0x084u) {
        size_t words = fake->short_sign_words != 0u ?
                       fake->short_sign_words : 24u;
        require(response_capacity_words == 24u,
                "P-384 response capacity is exactly 24 words");
        if (fake->sign_with_test_key && words == 24u) {
            uint8_t digest[48];
            uint8_t raw[96];
            br_ec_private_key key = {
                BR_EC_secp384r1, test_private_key, sizeof test_private_key
            };
            for (size_t word = 0u; word < 12u; ++word) {
                uint32_t value = request_words[5u + word];
                digest[word * 4u] = (uint8_t)value;
                digest[word * 4u + 1u] = (uint8_t)(value >> 8);
                digest[word * 4u + 2u] = (uint8_t)(value >> 16);
                digest[word * 4u + 3u] = (uint8_t)(value >> 24);
            }
            require(br_ecdsa_i31_sign_raw(&br_ec_prime_i31,
                                           &br_sha384_vtable, digest,
                                           &key, raw) == sizeof raw,
                    "test identity signature generated");
            for (size_t word = 0u; word < 24u; ++word)
                response_words[word] =
                    (uint32_t)raw[word * 4u] |
                    ((uint32_t)raw[word * 4u + 1u] << 8) |
                    ((uint32_t)raw[word * 4u + 2u] << 16) |
                    ((uint32_t)raw[word * 4u + 3u] << 24);
        } else {
            for (size_t word = 0u; word < words; ++word)
                response_words[word] = UINT32_C(0x03020100) +
                    (uint32_t)(word * UINT32_C(0x04040404));
        }
        *response_word_count = words;
    }
    return SB_SDM_MAILBOX_OK;
}

static void reset_fake(fake_t *fake, sb_sdm_mailbox_t *mailbox)
{
    memset(fake, 0, sizeof *fake);
    memset(mailbox, 0, sizeof *mailbox);
    active_fake = fake;
}

static cc_status_t open_signer(sb_sdm_signer_t *signer,
                               sb_sdm_mailbox_t *mailbox,
                               fake_t *fake, const uint8_t key_object[TEST_FCS_OBJECT_BYTES])
{
    reset_fake(fake, mailbox);
    memset(signer, 0xa5, sizeof *signer);
    return sb_sdm_signer_open(signer, mailbox, key_object, TEST_FCS_OBJECT_BYTES,
                              UINT32_C(0xa5a55a5a),
                              UINT32_C(0x55667788));
}

static int all_zero(const uint8_t *bytes, size_t length)
{
    uint8_t combined = 0u;
    for (size_t i = 0u; i < length; ++i)
        combined |= bytes[i];
    return combined == 0u;
}

int main(void)
{
    sb_sdm_signer_t signer;
    sb_sdm_mailbox_t mailbox;
    fake_t fake;
    uint8_t key_object[TEST_FCS_OBJECT_BYTES];
    uint8_t hash[48];
    uint8_t signature[128];
    uint8_t public_key[97];
    size_t signature_len;

    test_fcs_object(key_object, UINT32_C(0xa5a55a5a));
    key_object[20] = 0u;
    require(open_signer(&signer, &mailbox, &fake, key_object) != CC_OK &&
            fake.call == 0u && !signer.ready,
            "native plaintext object rejected before any SDM command");
    key_object[20] = 1u;
    for (size_t i = 0u; i < sizeof hash; ++i)
        hash[i] = (uint8_t)i;
    for (size_t i = 0u; i < sizeof test_private_key; ++i)
        test_private_key[i] = (uint8_t)(i + 3u);
    {
        br_ec_private_key secret = {
            BR_EC_secp384r1, test_private_key, sizeof test_private_key
        };
        br_ec_public_key public;
        require(br_ec_compute_pub(&br_ec_prime_i31, &public, public_key,
                                  &secret) == sizeof public_key,
                "matching test identity public key generated");
    }

    require(open_signer(&signer, &mailbox, &fake, key_object) == CC_OK,
            "wrapped identity key imports into one owned session");
    require(fake.call == 2u && fake.commands[0] == 0x0a0u &&
            fake.modes[0] == SB_SDM_MAILBOX_DIRECT &&
            fake.commands[1] == 0x0a5u &&
            fake.modes[1] == SB_SDM_MAILBOX_INDIRECT,
            "open is direct and import sets the indirect header bit");
    require(fake.request_counts[1] == 43u &&
            fake.requests[1][0] == UINT32_C(0x11223344) &&
            fake.requests[1][1] == 0u && fake.requests[1][2] == 0u &&
            fake.requests[1][3] == UINT32_C(0x43736b4f) &&
            fake.requests[1][42] == UINT32_C(0xa5a5a5a5),
            "import is session header plus byte-exact wrapped object");

    memset(signature, 0xa5, sizeof signature);
    signature_len = sizeof signature;
    require(sb_sdm_signer_sign(&signer, hash, sizeof hash,
                               signature, &signature_len) == CC_OK,
            "SDM signer reuses the imported session");
    require(signature_len == 96u && signature[0] == 0u &&
            signature[95] == 95u,
            "signature response is byte-exact raw r||s");
    require(fake.request_counts[2] == 17u &&
            fake.requests[2][0] == UINT32_C(0x11223344) &&
            fake.requests[2][1] == UINT32_C(0x55667788) &&
            fake.requests[2][2] == UINT32_C(0x07000004) &&
            fake.requests[2][3] == UINT32_C(0xa5a55a5a) &&
            fake.requests[2][4] == 2u &&
            fake.requests[2][5] == UINT32_C(0x03020100) &&
            fake.requests[2][16] == UINT32_C(0x2f2e2d2c),
            "FCS sign request is exact for SHA-384 and NIST P-384");
    require(sb_sdm_signer_close(&signer) == CC_OK && fake.call == 4u &&
            fake.commands[3] == 0x0a1u && !signer.ready,
            "close targets and wipes the owned session");

    reset_fake(&fake, &mailbox);
    memset(&signer, 0xa5, sizeof signer);
    fake.fail_call = 2;
    require(sb_sdm_signer_open(&signer, &mailbox, key_object, sizeof key_object,
                               UINT32_C(0xa5a55a5a), 1u) == CC_ERR_INTERNAL &&
            fake.call == 3u && fake.commands[2] == 0x0a1u && !signer.ready,
            "failed import closes and wipes the session");

    require(open_signer(&signer, &mailbox, &fake, key_object) == CC_OK,
            "signer reopens for malformed-response test");
    fake.short_sign_words = 23u;
    signature_len = 96u;
    memset(signature, 0xa5, sizeof signature);
    require(sb_sdm_signer_sign(&signer, hash, sizeof hash,
                               signature, &signature_len) == CC_ERR_INTERNAL &&
            signature_len == 0u && all_zero(signature, 96u) && !signer.ready,
            "short signature wipes output and invalidates the session");

    require(open_signer(&signer, &mailbox, &fake, key_object) == CC_OK,
            "signer reopens for certificate binding");
    fake.sign_with_test_key = 1;
    require(sb_sdm_signer_verify_identity(&signer, public_key,
                                           sizeof public_key) == CC_OK &&
            signer.ready,
            "challenge proves imported key matches the leaf certificate");
    public_key[1] ^= 1u;
    require(sb_sdm_signer_verify_identity(&signer, public_key,
                                           sizeof public_key) ==
                CC_ERR_VERIFY && !signer.ready &&
            fake.commands[fake.call - 1u] == 0x0a1u,
            "leaf-key mismatch closes and wipes the FCS session");

    reset_fake(&fake, &mailbox);
    memset(&signer, 0xa5, sizeof signer);
    require(sb_sdm_signer_open(&signer, &mailbox, key_object, 15u,
                               9u, 1u) == CC_ERR_SIZE && fake.call == 0u &&
            !signer.ready,
            "unaligned wrapped object fails before session open");

    puts("ALL sb_sdm_signer TESTS PASSED");
    return 0;
}
