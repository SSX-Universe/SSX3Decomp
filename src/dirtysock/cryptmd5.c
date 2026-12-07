#include "common.h"

// DirtySock's MD5 digest (cryptmd5; function names from Burnout 3's DirtySock symbols).

typedef struct CryptMD5T {
    unsigned int uCount;      // the bytes hashed so far
    unsigned int uState[4];   // A, B, C and D
    unsigned char strData[64]; // the block being filled
} CryptMD5T;

void _MD5Transform(CryptMD5T* pContext);
extern const char* D_004A4B98; // gp+0x1AA8: "0123456789abcdef"

INCLUDE_ASM("dirtysock/cryptmd5", _MD5Transform);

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
// 99.4%: same behaviour, see docs/problematic_functions.md.
// Pads and finishes the digest, then writes it to pBuffer: 16 raw bytes when iLength is 16, or 32 hex digits
// and a terminator when iLength is at least 33.
void CryptMD5Final(CryptMD5T* pContext, void* pBuffer, int iLength)
{
    unsigned char* pOut = (unsigned char*)pBuffer;
    unsigned char uPad = 0x80;
    unsigned int uCount;
    int iIndex;
    unsigned int uWord = 0;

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
            *pOut++ = D_004A4B98[(uWord >> 4) & 15];
            *pOut++ = D_004A4B98[uWord & 15];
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

