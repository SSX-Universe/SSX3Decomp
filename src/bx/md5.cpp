#include "md5.h"
#include <string.h>

// Static in the original md5.c; it has a global symbol here because the linked build still uses
// the assembly version.
extern "C" void md5_process(md5_state_t* pms, const md5_byte_t* data);

#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

// The four MD5 round functions.
#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))

#define STEP(f, a, b, c, d, k, s, Ti) \
    t = a + f(b, c, d) + X[k] + (Ti); \
    a = ROTATE_LEFT(t, s) + b

INCLUDE_ASM("bx/md5", md5_process);
#ifdef SKIP_ASM
// Runs one 64-byte block through the MD5 compression function.
void md5_process(md5_state_t* pms, const md5_byte_t* data)
{
    md5_word_t a = pms->abcd[0];
    md5_word_t b = pms->abcd[1];
    md5_word_t c = pms->abcd[2];
    md5_word_t d = pms->abcd[3];
    md5_word_t t;
    md5_word_t xbuf[16];
    const md5_word_t* X;

    // The EE is little-endian, so the block can be read as words directly when it is aligned.
    if (!((data - (const md5_byte_t*)0) & 3)) {
        X = (const md5_word_t*)data;
    } else {
        memcpy(xbuf, data, sizeof(xbuf));
        X = xbuf;
    }

    // Round 1
    STEP(F, a, b, c, d,  0,  7, 0xD76AA478);
    STEP(F, d, a, b, c,  1, 12, 0xE8C7B756);
    STEP(F, c, d, a, b,  2, 17, 0x242070DB);
    STEP(F, b, c, d, a,  3, 22, 0xC1BDCEEE);
    STEP(F, a, b, c, d,  4,  7, 0xF57C0FAF);
    STEP(F, d, a, b, c,  5, 12, 0x4787C62A);
    STEP(F, c, d, a, b,  6, 17, 0xA8304613);
    STEP(F, b, c, d, a,  7, 22, 0xFD469501);
    STEP(F, a, b, c, d,  8,  7, 0x698098D8);
    STEP(F, d, a, b, c,  9, 12, 0x8B44F7AF);
    STEP(F, c, d, a, b, 10, 17, 0xFFFF5BB1);
    STEP(F, b, c, d, a, 11, 22, 0x895CD7BE);
    STEP(F, a, b, c, d, 12,  7, 0x6B901122);
    STEP(F, d, a, b, c, 13, 12, 0xFD987193);
    STEP(F, c, d, a, b, 14, 17, 0xA679438E);
    STEP(F, b, c, d, a, 15, 22, 0x49B40821);

    // Round 2
    STEP(G, a, b, c, d,  1,  5, 0xF61E2562);
    STEP(G, d, a, b, c,  6,  9, 0xC040B340);
    STEP(G, c, d, a, b, 11, 14, 0x265E5A51);
    STEP(G, b, c, d, a,  0, 20, 0xE9B6C7AA);
    STEP(G, a, b, c, d,  5,  5, 0xD62F105D);
    STEP(G, d, a, b, c, 10,  9, 0x02441453);
    STEP(G, c, d, a, b, 15, 14, 0xD8A1E681);
    STEP(G, b, c, d, a,  4, 20, 0xE7D3FBC8);
    STEP(G, a, b, c, d,  9,  5, 0x21E1CDE6);
    STEP(G, d, a, b, c, 14,  9, 0xC33707D6);
    STEP(G, c, d, a, b,  3, 14, 0xF4D50D87);
    STEP(G, b, c, d, a,  8, 20, 0x455A14ED);
    STEP(G, a, b, c, d, 13,  5, 0xA9E3E905);
    STEP(G, d, a, b, c,  2,  9, 0xFCEFA3F8);
    STEP(G, c, d, a, b,  7, 14, 0x676F02D9);
    STEP(G, b, c, d, a, 12, 20, 0x8D2A4C8A);

    // Round 3
    STEP(H, a, b, c, d,  5,  4, 0xFFFA3942);
    STEP(H, d, a, b, c,  8, 11, 0x8771F681);
    STEP(H, c, d, a, b, 11, 16, 0x6D9D6122);
    STEP(H, b, c, d, a, 14, 23, 0xFDE5380C);
    STEP(H, a, b, c, d,  1,  4, 0xA4BEEA44);
    STEP(H, d, a, b, c,  4, 11, 0x4BDECFA9);
    STEP(H, c, d, a, b,  7, 16, 0xF6BB4B60);
    STEP(H, b, c, d, a, 10, 23, 0xBEBFBC70);
    STEP(H, a, b, c, d, 13,  4, 0x289B7EC6);
    STEP(H, d, a, b, c,  0, 11, 0xEAA127FA);
    STEP(H, c, d, a, b,  3, 16, 0xD4EF3085);
    STEP(H, b, c, d, a,  6, 23, 0x04881D05);
    STEP(H, a, b, c, d,  9,  4, 0xD9D4D039);
    STEP(H, d, a, b, c, 12, 11, 0xE6DB99E5);
    STEP(H, c, d, a, b, 15, 16, 0x1FA27CF8);
    STEP(H, b, c, d, a,  2, 23, 0xC4AC5665);

    // Round 4
    STEP(I, a, b, c, d,  0,  6, 0xF4292244);
    STEP(I, d, a, b, c,  7, 10, 0x432AFF97);
    STEP(I, c, d, a, b, 14, 15, 0xAB9423A7);
    STEP(I, b, c, d, a,  5, 21, 0xFC93A039);
    STEP(I, a, b, c, d, 12,  6, 0x655B59C3);
    STEP(I, d, a, b, c,  3, 10, 0x8F0CCC92);
    STEP(I, c, d, a, b, 10, 15, 0xFFEFF47D);
    STEP(I, b, c, d, a,  1, 21, 0x85845DD1);
    STEP(I, a, b, c, d,  8,  6, 0x6FA87E4F);
    STEP(I, d, a, b, c, 15, 10, 0xFE2CE6E0);
    STEP(I, c, d, a, b,  6, 15, 0xA3014314);
    STEP(I, b, c, d, a, 13, 21, 0x4E0811A1);
    STEP(I, a, b, c, d,  4,  6, 0xF7537E82);
    STEP(I, d, a, b, c, 11, 10, 0xBD3AF235);
    STEP(I, c, d, a, b,  2, 15, 0x2AD7D2BB);
    STEP(I, b, c, d, a,  9, 21, 0xEB86D391);

    // Add this block's result into the running digest.
    pms->abcd[0] += a;
    pms->abcd[1] += b;
    pms->abcd[2] += c;
    pms->abcd[3] += d;
}
#endif

INCLUDE_ASM("bx/md5", md5_init);
#ifdef SKIP_ASM
void md5_init(md5_state_t* pms)
{
    pms->count[0] = pms->count[1] = 0;
    pms->abcd[0] = 0x67452301;
    pms->abcd[1] = 0xEFCDAB89;
    pms->abcd[2] = 0x98BADCFE;
    pms->abcd[3] = 0x10325476;
}
#endif

INCLUDE_ASM("bx/md5", md5_append);
#ifdef SKIP_ASM
void md5_append(md5_state_t* pms, const md5_byte_t* data, int nbytes)
{
    const md5_byte_t* p = data;
    int left = nbytes;
    int offset = (pms->count[0] >> 3) & 63;
    md5_word_t nbits = (md5_word_t)(nbytes << 3);

    if (nbytes <= 0) {
        return;
    }

    // Update the message length.
    pms->count[1] += nbytes >> 29;
    pms->count[0] += nbits;
    if (pms->count[0] < nbits) {
        pms->count[1]++;
    }

    // Finish off a partial block left from the previous call.
    if (offset) {
        int copy = (offset + nbytes > 64 ? 64 - offset : nbytes);

        memcpy(pms->buf + offset, p, copy);
        if (offset + copy < 64) {
            return;
        }
        p += copy;
        left -= copy;
        md5_process(pms, pms->buf);
    }

    // Process whole blocks straight from the input.
    for (; left >= 64; p += 64, left -= 64) {
        md5_process(pms, p);
    }

    // Keep the remainder for next time.
    if (left) {
        memcpy(pms->buf, p, left);
    }
}
#endif

INCLUDE_ASM("bx/md5", md5_finish);
#ifdef SKIP_ASM
void md5_finish(md5_state_t* pms, md5_byte_t digest[16])
{
    static const md5_byte_t pad[64] = {
        0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };
    md5_byte_t data[8];
    int i;

    // Save the length before padding.
    for (i = 0; i < 8; ++i) {
        data[i] = (md5_byte_t)(pms->count[i >> 2] >> ((i & 3) << 3));
    }
    // Pad to 56 bytes mod 64.
    md5_append(pms, pad, ((55 - (pms->count[0] >> 3)) & 63) + 1);
    // Append the length.
    md5_append(pms, data, 8);
    for (i = 0; i < 16; ++i) {
        digest[i] = (md5_byte_t)(pms->abcd[i >> 2] >> ((i & 3) << 3));
    }
}
#endif

INCLUDE_RODATA("bx/md5", D_0048DAF8);

