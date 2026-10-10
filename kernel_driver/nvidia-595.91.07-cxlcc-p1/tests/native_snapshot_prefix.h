/* Synthetic-context harness; actual NVIDIA types and CSL functions are used. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include "nvtypes.h"
#include "nvstatus.h"
typedef struct MEMORY_DESCRIPTOR MEMORY_DESCRIPTOR;
#include "gpu/conf_compute/ccsl_context.h"
#include "conf_compute/cc_keystore.h"

#define CCSL_DIR_HOST_TO_DEVICE 0
#define CCSL_DIR_DEVICE_TO_HOST 1
static const char *test_rejection;
static unsigned test_rejection_count;
static void test_log(const char *format, ...)
{
    if (strncmp(format, "CXLCC_P1_REJECT ", sizeof("CXLCC_P1_REJECT ") - 1) == 0) {
        test_rejection = format;
        ++test_rejection_count;
    }
}
#define NV_PRINTF(level, ...) test_log(__VA_ARGS__)
#define portMemCopy(dst, capacity, src, size) memcpy((dst), (src), (size))
#define ccslIncrementCounter ccslIncrementCounter_IMPL
#define ccslQueryMessagePool ccslQueryMessagePool_IMPL
#define ccslLogEncryption ccslLogEncryption_IMPL
#define portMemSet memset
#define portMemCmp memcmp
#define ccslRotationChecksDecrypt(...) NV_ERR_NOT_SUPPORTED
#define USE_LKCA_SPDM_APIS 0
/* Platform manager inputs are injected below; the real RM predicate executes. */

static int libspdm_aead_aes_gcm_encrypt(const NvU8 *key, size_t key_size,
                                       const NvU8 *iv, size_t iv_size,
                                       const NvU8 *aad, size_t aad_size,
                                       const NvU8 *plain, size_t size,
                                       NvU8 *tag, size_t tag_size,
                                       NvU8 *cipher, size_t *output_size)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    int count = 0, tail = 0;
    int ok;
    assert(key_size == 32 && iv_size == 12 && tag_size == 16);
    assert(*output_size >= size && ctx);
    ok = EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, key, iv);
    if (aad_size)
        ok &= EVP_EncryptUpdate(ctx, NULL, &count, aad, (int)aad_size);
    ok &= EVP_EncryptUpdate(ctx, cipher, &count, plain, (int)size);
    ok &= EVP_EncryptFinal_ex(ctx, cipher + count, &tail);
    ok &= EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag);
    *output_size = (size_t)(count + tail);
    EVP_CIPHER_CTX_free(ctx);
    return ok;
}
