#include "common.h"

// DirtySock's MD5 digest (cryptmd5; function names from Burnout 3's DirtySock symbols).

typedef struct CryptMD5T {
    unsigned int uCount;      // the bytes hashed so far
    unsigned int uState[4];   // A, B, C and D
    unsigned char strData[64]; // the block being filled
} CryptMD5T;

void _MD5Transform(CryptMD5T* pContext);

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

