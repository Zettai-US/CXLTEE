/* Independent empty-AAD AES-256-GCM consumer for PUBLIC SYNTHETIC fixtures.
 * Exit 2 means authentication rejection; other failures must not be counted
 * as successful negative tests. This is not a GPU or kernel-driver emulator.
 */
#include <openssl/evp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int decode_hex(const char *text, unsigned char *out, size_t size)
{
    if (strlen(text) != size * 2) return 0;
    for (size_t i = 0; i < size; ++i) {
        unsigned value;
        char tail;
        if (sscanf(text + i * 2, "%2x%c", &value, &tail) < 1) return 0;
        /* sscanf's width limits the numeric field, but reject nonhex pairs. */
        for (size_t j = 0; j < 2; ++j) {
            const char c = text[i * 2 + j];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') ||
                  (c >= 'A' && c <= 'F'))) return 0;
        }
        out[i] = (unsigned char)value;
    }
    return 1;
}

static int read_exact(const char *name, unsigned char *out, size_t size)
{
    FILE *file = fopen(name, "rb");
    if (!file) return 0;
    const size_t count = fread(out, 1, size, file);
    const int extra = fgetc(file);
    const int good = count == size && extra == EOF && !ferror(file);
    return fclose(file) == 0 && good;
}

int main(int argc, char **argv)
{
    unsigned char key[32], nonce[12], record[4112], expected[4096];
    unsigned char plaintext[4096 + EVP_MAX_BLOCK_LENGTH];
    int written = 0, final_written = 0;
    if (argc != 5 || !decode_hex(argv[1], key, sizeof key) ||
        !decode_hex(argv[2], nonce, sizeof nonce) ||
        !read_exact(argv[3], record, sizeof record) ||
        !read_exact(argv[4], expected, sizeof expected)) {
        fprintf(stderr, "ERROR: expected public key/nonce hex and exact 4112/4096-byte files\n");
        return 1;
    }
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return 1;
    int good = EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, NULL, NULL) == 1 &&
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, sizeof nonce, NULL) == 1 &&
        EVP_DecryptInit_ex(ctx, NULL, NULL, key, nonce) == 1 &&
        /* Intentionally no AAD update: the inspected native P1 uses adlen=0. */
        EVP_DecryptUpdate(ctx, plaintext, &written, record, 4096) == 1 &&
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, record + 4096) == 1;
    if (!good) {
        EVP_CIPHER_CTX_free(ctx);
        OPENSSL_cleanse(plaintext, sizeof plaintext);
        fprintf(stderr, "ERROR: EVP setup or update failed\n");
        return 1;
    }
    good = EVP_DecryptFinal_ex(ctx, plaintext + written, &final_written) == 1;
    EVP_CIPHER_CTX_free(ctx);
    if (!good) {
        OPENSSL_cleanse(plaintext, sizeof plaintext);
        puts("REJECT: AES-GCM authentication failed; plaintext not published");
        return 2;
    }
    good = written + final_written == 4096 &&
        CRYPTO_memcmp(plaintext, expected, sizeof expected) == 0;
    OPENSSL_cleanse(plaintext, sizeof plaintext);
    if (!good) {
        fprintf(stderr, "ERROR: authenticated plaintext differs\n");
        return 3;
    }
    puts("PASS: OpenSSL empty-AAD authenticated all 4096 expected bytes");
    return 0;
}
