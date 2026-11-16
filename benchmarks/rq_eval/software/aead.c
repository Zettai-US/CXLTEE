/* TD-private software K1 storage. CUDA's vendor driver owns K2.
 * No FPGA claims or keys. Output is never submitted before all tags verify.
 * Layout: independent AES-256-GCM records, fresh 96-bit IV per record.
 */
#include <openssl/evp.h>
#include <openssl/crypto.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <limits.h>

static void be64(unsigned char *p, uint64_t n) {
    for (int j = 7; j >= 0; --j) { p[j] = n & 255; n >>= 8; }
}

int rq_crypt_rows(const unsigned char key[32], const unsigned char prefix[4],
        uint64_t first, const unsigned char session[16], uint64_t object,
        const unsigned char *src, size_t spitch, unsigned char *dst,
        size_t dpitch, size_t width, size_t rows, size_t record,
        unsigned char *tags, int encrypt) {
    if (!width || !rows || !record || record > INT_MAX ||
        width > spitch || width > dpitch || (encrypt != 0 && encrypt != 1)) return -1;
    size_t chunks = (width - 1) / record + 1;
    if (rows > SIZE_MAX / chunks || rows * chunks > UINT64_MAX - first) return -1;
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return -1;
    int rc = -1, n, tail;
    for (size_t row = 0; row < rows; ++row) {
        for (size_t j = 0; j < chunks; ++j) {
            size_t offset = j * record, len = width - offset;
            if (len > record) len = record;
            size_t index = row * chunks + j;
            unsigned char iv[12], aad[48];
            memcpy(iv, prefix, 4); be64(iv + 4, first + index);
            memcpy(aad, session, 16); be64(aad + 16, object);
            be64(aad + 24, row); be64(aad + 32, j); be64(aad + 40, len);
            if (EVP_CipherInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL, encrypt) != 1 ||
                EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, 12, NULL) != 1 ||
                EVP_CipherInit_ex(ctx, NULL, NULL, key, iv, encrypt) != 1 ||
                EVP_CipherUpdate(ctx, NULL, &n, aad, sizeof aad) != 1 ||
                EVP_CipherUpdate(ctx, dst + row * dpitch + offset, &n,
                    src + row * spitch + offset, (int)len) != 1 || n != (int)len) goto done;
            if (!encrypt && EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, tags + 16 * index) != 1) goto done;
            if (EVP_CipherFinal_ex(ctx, dst + row * dpitch + offset + len, &tail) != 1) {
                rc = 1; goto done;
            }
            if (tail != 0) goto done;
            if (encrypt && EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tags + 16 * index) != 1) goto done;
        }
    }
    rc = 0;
done:
    if (rc) for (size_t row = 0; row < rows; ++row) OPENSSL_cleanse(dst + row * dpitch, width);
    EVP_CIPHER_CTX_free(ctx);
    return rc;
}
