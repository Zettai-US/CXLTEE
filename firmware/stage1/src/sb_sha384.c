#include "sb_stage1.h"

static const uint64_t round_constants[80] = {
    UINT64_C(0x428a2f98d728ae22), UINT64_C(0x7137449123ef65cd),
    UINT64_C(0xb5c0fbcfec4d3b2f), UINT64_C(0xe9b5dba58189dbbc),
    UINT64_C(0x3956c25bf348b538), UINT64_C(0x59f111f1b605d019),
    UINT64_C(0x923f82a4af194f9b), UINT64_C(0xab1c5ed5da6d8118),
    UINT64_C(0xd807aa98a3030242), UINT64_C(0x12835b0145706fbe),
    UINT64_C(0x243185be4ee4b28c), UINT64_C(0x550c7dc3d5ffb4e2),
    UINT64_C(0x72be5d74f27b896f), UINT64_C(0x80deb1fe3b1696b1),
    UINT64_C(0x9bdc06a725c71235), UINT64_C(0xc19bf174cf692694),
    UINT64_C(0xe49b69c19ef14ad2), UINT64_C(0xefbe4786384f25e3),
    UINT64_C(0x0fc19dc68b8cd5b5), UINT64_C(0x240ca1cc77ac9c65),
    UINT64_C(0x2de92c6f592b0275), UINT64_C(0x4a7484aa6ea6e483),
    UINT64_C(0x5cb0a9dcbd41fbd4), UINT64_C(0x76f988da831153b5),
    UINT64_C(0x983e5152ee66dfab), UINT64_C(0xa831c66d2db43210),
    UINT64_C(0xb00327c898fb213f), UINT64_C(0xbf597fc7beef0ee4),
    UINT64_C(0xc6e00bf33da88fc2), UINT64_C(0xd5a79147930aa725),
    UINT64_C(0x06ca6351e003826f), UINT64_C(0x142929670a0e6e70),
    UINT64_C(0x27b70a8546d22ffc), UINT64_C(0x2e1b21385c26c926),
    UINT64_C(0x4d2c6dfc5ac42aed), UINT64_C(0x53380d139d95b3df),
    UINT64_C(0x650a73548baf63de), UINT64_C(0x766a0abb3c77b2a8),
    UINT64_C(0x81c2c92e47edaee6), UINT64_C(0x92722c851482353b),
    UINT64_C(0xa2bfe8a14cf10364), UINT64_C(0xa81a664bbc423001),
    UINT64_C(0xc24b8b70d0f89791), UINT64_C(0xc76c51a30654be30),
    UINT64_C(0xd192e819d6ef5218), UINT64_C(0xd69906245565a910),
    UINT64_C(0xf40e35855771202a), UINT64_C(0x106aa07032bbd1b8),
    UINT64_C(0x19a4c116b8d2d0c8), UINT64_C(0x1e376c085141ab53),
    UINT64_C(0x2748774cdf8eeb99), UINT64_C(0x34b0bcb5e19b48a8),
    UINT64_C(0x391c0cb3c5c95a63), UINT64_C(0x4ed8aa4ae3418acb),
    UINT64_C(0x5b9cca4f7763e373), UINT64_C(0x682e6ff3d6b2b8a3),
    UINT64_C(0x748f82ee5defb2fc), UINT64_C(0x78a5636f43172f60),
    UINT64_C(0x84c87814a1f0ab72), UINT64_C(0x8cc702081a6439ec),
    UINT64_C(0x90befffa23631e28), UINT64_C(0xa4506cebde82bde9),
    UINT64_C(0xbef9a3f7b2c67915), UINT64_C(0xc67178f2e372532b),
    UINT64_C(0xca273eceea26619c), UINT64_C(0xd186b8c721c0c207),
    UINT64_C(0xeada7dd6cde0eb1e), UINT64_C(0xf57d4f7fee6ed178),
    UINT64_C(0x06f067aa72176fba), UINT64_C(0x0a637dc5a2c898a6),
    UINT64_C(0x113f9804bef90dae), UINT64_C(0x1b710b35131c471b),
    UINT64_C(0x28db77f523047d84), UINT64_C(0x32caab7b40c72493),
    UINT64_C(0x3c9ebe0a15c9bebc), UINT64_C(0x431d67c49c100d4c),
    UINT64_C(0x4cc5d4becb3e42b6), UINT64_C(0x597f299cfc657e2a),
    UINT64_C(0x5fcb6fab3ad6faec), UINT64_C(0x6c44198c4a475817)
};

static uint64_t rotate_right(uint64_t value, unsigned shift)
{
    return (value >> shift) | (value << (64u - shift));
}

static uint64_t load_be64(const uint8_t *bytes)
{
    uint64_t value = 0;
    for (unsigned i = 0; i < 8; ++i)
        value = (value << 8) | bytes[i];
    return value;
}

static void store_be64(uint8_t *bytes, uint64_t value)
{
    for (unsigned i = 0; i < 8; ++i)
        bytes[7u - i] = (uint8_t)(value >> (8u * i));
}

static void compress(sb_sha384_ctx_t *ctx, const uint8_t block[128])
{
    uint64_t words[80];
    uint64_t a, b, c, d, e, f, g, h;

    for (unsigned i = 0; i < 16; ++i)
        words[i] = load_be64(block + 8u * i);
    for (unsigned i = 16; i < 80; ++i) {
        const uint64_t s0 = rotate_right(words[i - 15], 1) ^
                            rotate_right(words[i - 15], 8) ^
                            (words[i - 15] >> 7);
        const uint64_t s1 = rotate_right(words[i - 2], 19) ^
                            rotate_right(words[i - 2], 61) ^
                            (words[i - 2] >> 6);
        words[i] = words[i - 16] + s0 + words[i - 7] + s1;
    }

    a = ctx->state[0]; b = ctx->state[1]; c = ctx->state[2]; d = ctx->state[3];
    e = ctx->state[4]; f = ctx->state[5]; g = ctx->state[6]; h = ctx->state[7];
    for (unsigned i = 0; i < 80; ++i) {
        const uint64_t sum1 = rotate_right(e, 14) ^ rotate_right(e, 18) ^
                              rotate_right(e, 41);
        const uint64_t choose = (e & f) ^ ((~e) & g);
        const uint64_t temp1 = h + sum1 + choose + round_constants[i] + words[i];
        const uint64_t sum0 = rotate_right(a, 28) ^ rotate_right(a, 34) ^
                              rotate_right(a, 39);
        const uint64_t majority = (a & b) ^ (a & c) ^ (b & c);
        const uint64_t temp2 = sum0 + majority;
        h = g; g = f; f = e; e = d + temp1;
        d = c; c = b; b = a; a = temp1 + temp2;
    }
    ctx->state[0] += a; ctx->state[1] += b;
    ctx->state[2] += c; ctx->state[3] += d;
    ctx->state[4] += e; ctx->state[5] += f;
    ctx->state[6] += g; ctx->state[7] += h;
}

void sb_sha384_init(sb_sha384_ctx_t *ctx)
{
    static const uint64_t initial[8] = {
        UINT64_C(0xcbbb9d5dc1059ed8), UINT64_C(0x629a292a367cd507),
        UINT64_C(0x9159015a3070dd17), UINT64_C(0x152fecd8f70e5939),
        UINT64_C(0x67332667ffc00b31), UINT64_C(0x8eb44a8768581511),
        UINT64_C(0xdb0c2e0d64f98fa7), UINT64_C(0x47b5481dbefa4fa4)
    };
    for (unsigned i = 0; i < 8; ++i)
        ctx->state[i] = initial[i];
    ctx->total_bytes = 0;
    ctx->block_used = 0;
}

void sb_sha384_update(sb_sha384_ctx_t *ctx, const uint8_t *data, size_t length)
{
    ctx->total_bytes += (uint64_t)length;
    while (length != 0) {
        size_t take = 128u - ctx->block_used;
        if (take > length)
            take = length;
        for (size_t i = 0; i < take; ++i)
            ctx->block[ctx->block_used + i] = data[i];
        ctx->block_used += (uint32_t)take;
        data += take;
        length -= take;
        if (ctx->block_used == 128u) {
            compress(ctx, ctx->block);
            ctx->block_used = 0;
        }
    }
}

void sb_sha384_final(sb_sha384_ctx_t *ctx, uint8_t digest[48])
{
    const uint64_t bit_length = ctx->total_bytes << 3;
    ctx->block[ctx->block_used++] = 0x80;
    if (ctx->block_used > 112u) {
        while (ctx->block_used < 128u)
            ctx->block[ctx->block_used++] = 0;
        compress(ctx, ctx->block);
        ctx->block_used = 0;
    }
    while (ctx->block_used < 112u)
        ctx->block[ctx->block_used++] = 0;
    store_be64(ctx->block + 112, 0);
    store_be64(ctx->block + 120, bit_length);
    compress(ctx, ctx->block);
    for (unsigned i = 0; i < 6; ++i)
        store_be64(digest + 8u * i, ctx->state[i]);
}
