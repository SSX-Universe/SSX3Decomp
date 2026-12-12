#include "common.h"

// DirtySock's MD5 digest (cryptmd5; function names from Burnout 3's DirtySock symbols).

typedef struct CryptMD5T {
    unsigned int uCount;      // the bytes hashed so far
    unsigned int uState[4];   // A, B, C and D
    unsigned char strData[64]; // the block being filled
} CryptMD5T;

void _MD5Transform(CryptMD5T* pContext);
extern const char* _Crypt_strHex; // gp+0x1AA8: "0123456789abcdef"

INCLUDE_ASM("dirtysock/cryptmd5", _MD5Transform);
#ifdef SKIP_ASM
// The MD5 block functions and round steps (RFC 1321).
#define MD5_F(x, y, z) ((z) ^ (((y) ^ (z)) & (x)))
#define MD5_G(x, y, z) ((y) ^ (((x) ^ (y)) & (z)))
#define MD5_H(x, y, z) ((x) ^ (y) ^ (z))
#define MD5_I(x, y, z) ((y) ^ ((x) | ~(z)))
#define MD5_STEP(f, a, b, c, d, x, s, k)          \
    (a) += f((b), (c), (d)) + (x) + (k);          \
    (a) = ((a) << (s)) | ((a) >> (32 - (s)));     \
    (a) += (b)
#define FF(a, b, c, d, x, s, k) MD5_STEP(MD5_F, a, b, c, d, x, s, k)
#define GG(a, b, c, d, x, s, k) MD5_STEP(MD5_G, a, b, c, d, x, s, k)
#define HH(a, b, c, d, x, s, k) MD5_STEP(MD5_H, a, b, c, d, x, s, k)
#define II(a, b, c, d, x, s, k) MD5_STEP(MD5_I, a, b, c, d, x, s, k)

// Mixes the filled block into the state.
void _MD5Transform(CryptMD5T* pContext)
{
    unsigned int uBlock[16];
    unsigned int a, b, c, d;
    unsigned int* pWord = uBlock + 16;
    const unsigned char* pData;

    // the block as little-endian words (a counts and b collects, before they take the state)
    a = 16;
    pData = pContext->strData + 64;
    for (; a > 0; a--) {
        b = *--pData;
        b = (b << 8) + *--pData;
        b = (b << 8) + *--pData;
        b = (b << 8) + *--pData;
        *--pWord = b;
    }

    a = pContext->uState[0];
    b = pContext->uState[1];
    c = pContext->uState[2];
    d = pContext->uState[3];

    FF(a, b, c, d, uBlock[0], 7, 0xD76AA478);
    FF(d, a, b, c, uBlock[1], 12, 0xE8C7B756);
    FF(c, d, a, b, uBlock[2], 17, 0x242070DB);
    FF(b, c, d, a, uBlock[3], 22, 0xC1BDCEEE);
    FF(a, b, c, d, uBlock[4], 7, 0xF57C0FAF);
    FF(d, a, b, c, uBlock[5], 12, 0x4787C62A);
    FF(c, d, a, b, uBlock[6], 17, 0xA8304613);
    FF(b, c, d, a, uBlock[7], 22, 0xFD469501);
    FF(a, b, c, d, uBlock[8], 7, 0x698098D8);
    FF(d, a, b, c, uBlock[9], 12, 0x8B44F7AF);
    FF(c, d, a, b, uBlock[10], 17, 0xFFFF5BB1);
    FF(b, c, d, a, uBlock[11], 22, 0x895CD7BE);
    FF(a, b, c, d, uBlock[12], 7, 0x6B901122);
    FF(d, a, b, c, uBlock[13], 12, 0xFD987193);
    FF(c, d, a, b, uBlock[14], 17, 0xA679438E);
    FF(b, c, d, a, uBlock[15], 22, 0x49B40821);

    GG(a, b, c, d, uBlock[1], 5, 0xF61E2562);
    GG(d, a, b, c, uBlock[6], 9, 0xC040B340);
    GG(c, d, a, b, uBlock[11], 14, 0x265E5A51);
    GG(b, c, d, a, uBlock[0], 20, 0xE9B6C7AA);
    GG(a, b, c, d, uBlock[5], 5, 0xD62F105D);
    GG(d, a, b, c, uBlock[10], 9, 0x02441453);
    GG(c, d, a, b, uBlock[15], 14, 0xD8A1E681);
    GG(b, c, d, a, uBlock[4], 20, 0xE7D3FBC8);
    GG(a, b, c, d, uBlock[9], 5, 0x21E1CDE6);
    GG(d, a, b, c, uBlock[14], 9, 0xC33707D6);
    GG(c, d, a, b, uBlock[3], 14, 0xF4D50D87);
    GG(b, c, d, a, uBlock[8], 20, 0x455A14ED);
    GG(a, b, c, d, uBlock[13], 5, 0xA9E3E905);
    GG(d, a, b, c, uBlock[2], 9, 0xFCEFA3F8);
    GG(c, d, a, b, uBlock[7], 14, 0x676F02D9);
    GG(b, c, d, a, uBlock[12], 20, 0x8D2A4C8A);

    HH(a, b, c, d, uBlock[5], 4, 0xFFFA3942);
    HH(d, a, b, c, uBlock[8], 11, 0x8771F681);
    HH(c, d, a, b, uBlock[11], 16, 0x6D9D6122);
    HH(b, c, d, a, uBlock[14], 23, 0xFDE5380C);
    HH(a, b, c, d, uBlock[1], 4, 0xA4BEEA44);
    HH(d, a, b, c, uBlock[4], 11, 0x4BDECFA9);
    HH(c, d, a, b, uBlock[7], 16, 0xF6BB4B60);
    HH(b, c, d, a, uBlock[10], 23, 0xBEBFBC70);
    HH(a, b, c, d, uBlock[13], 4, 0x289B7EC6);
    HH(d, a, b, c, uBlock[0], 11, 0xEAA127FA);
    HH(c, d, a, b, uBlock[3], 16, 0xD4EF3085);
    HH(b, c, d, a, uBlock[6], 23, 0x04881D05);
    HH(a, b, c, d, uBlock[9], 4, 0xD9D4D039);
    HH(d, a, b, c, uBlock[12], 11, 0xE6DB99E5);
    HH(c, d, a, b, uBlock[15], 16, 0x1FA27CF8);
    HH(b, c, d, a, uBlock[2], 23, 0xC4AC5665);

    II(a, b, c, d, uBlock[0], 6, 0xF4292244);
    II(d, a, b, c, uBlock[7], 10, 0x432AFF97);
    II(c, d, a, b, uBlock[14], 15, 0xAB9423A7);
    II(b, c, d, a, uBlock[5], 21, 0xFC93A039);
    II(a, b, c, d, uBlock[12], 6, 0x655B59C3);
    II(d, a, b, c, uBlock[3], 10, 0x8F0CCC92);
    II(c, d, a, b, uBlock[10], 15, 0xFFEFF47D);
    II(b, c, d, a, uBlock[1], 21, 0x85845DD1);
    II(a, b, c, d, uBlock[8], 6, 0x6FA87E4F);
    II(d, a, b, c, uBlock[15], 10, 0xFE2CE6E0);
    II(c, d, a, b, uBlock[6], 15, 0xA3014314);
    II(b, c, d, a, uBlock[13], 21, 0x4E0811A1);
    II(a, b, c, d, uBlock[4], 6, 0xF7537E82);
    II(d, a, b, c, uBlock[11], 10, 0xBD3AF235);
    II(c, d, a, b, uBlock[2], 15, 0x2AD7D2BB);
    II(b, c, d, a, uBlock[9], 21, 0xEB86D391);

    pContext->uState[0] += a;
    pContext->uState[1] += b;
    pContext->uState[2] += c;
    pContext->uState[3] += d;
}
#endif

INCLUDE_ASM("dirtysock/cryptmd5", CryptMD5Init);
#ifdef SKIP_ASM
void CryptMD5Init(CryptMD5T* pContext)
{
    pContext->uCount = 0;
    pContext->uState[0] = 0x67452301;
    pContext->uState[1] = 0xEFCDAB89;
    pContext->uState[2] = 0x98BADCFE;
    pContext->uState[3] = 0x10325476;
}
#endif

INCLUDE_ASM("dirtysock/cryptmd5", CryptMD5Update);
#ifdef SKIP_ASM
// Adds iLength bytes to the digest; a negative iLength hashes pBuffer as a string, without its terminator.
void CryptMD5Update(CryptMD5T* pContext, const void* pBuffer, int iLength)
{
    const unsigned char* pData = (const unsigned char*)pBuffer;
    int iIndex;

    if (iLength < 0) {
        for (iLength = 0; pData[iLength] != 0; iLength++) {
        }
    }
    iIndex = pContext->uCount & 63;
    for (; iLength > 0; iLength--) {
        pContext->strData[iIndex++] = *pData++;
        pContext->uCount++;
        if (iIndex == 64) {
            _MD5Transform(pContext);
            iIndex = 0;
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/cryptmd5", CryptMD5Final);
#ifdef SKIP_ASM
// Pads and finishes the digest, then writes it to pBuffer: 16 raw bytes when iLength is 16, or 32 hex digits
// and a terminator when iLength is at least 33.
void CryptMD5Final(CryptMD5T* pContext, void* pBuffer, int iLength)
{
    unsigned int uWord = 0;
    unsigned char uPad = 0x80;
    unsigned int uCount;
    int iIndex;
    unsigned char* pOut = (unsigned char*)pBuffer;

    iIndex = pContext->uCount & 63;
    do {
        pContext->strData[iIndex++] = uPad;
        uPad = 0;
        if (iIndex == 64) {
            _MD5Transform(pContext);
            iIndex = 0;
        }
    } while (iIndex != 56);

    uCount = pContext->uCount;
    pContext->strData[56] = *(unsigned char*)&pContext->uCount << 3;
    pContext->strData[57] = uCount >> 5;
    pContext->strData[58] = uCount >> 13;
    pContext->strData[59] = uCount >> 21;
    pContext->strData[60] = uCount >> 29;
    pContext->strData[61] = 0;
    pContext->strData[62] = 0;
    pContext->strData[63] = 0;
    _MD5Transform(pContext);

    for (iIndex = 0; iIndex < 16; iIndex++) {
        if ((iIndex & 3) == 0) {
            uWord = pContext->uState[iIndex >> 2];
        }
        if (iLength == 16) {
            *pOut++ = uWord;
        } else if (iLength > 32) {
            *pOut++ = _Crypt_strHex[(uWord >> 4) & 15];
            *pOut++ = _Crypt_strHex[uWord & 15];
        }
        uWord >>= 8;
    }
    if (iLength > 32) {
        *pOut = 0;
    } else if (iLength != 16) {
        // Never advances iLength: a length from 1 to 32 other than 16 loops forever, as in retail.
        while (iLength > 0) {
            *pOut++ = 0;
        }
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* _Crypt_strHex = "0123456789abcdef";
#endif
