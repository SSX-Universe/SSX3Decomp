#include "common.h"

// DirtySock's SSC2 stream cipher (cryptssc2; function names from Burnout 3's DirtySock symbols).

typedef struct CryptSSC2T {
    unsigned char aState[256];
    unsigned char uIndex;
    unsigned int uWalk;
} CryptSSC2T;

extern const unsigned int D_00496C08[256]; // the CRC-32 table the key walk steps through

extern int _CryptSSC2_bKeyed;              // gp+0x1AAC: set once the shared state has been keyed
extern CryptSSC2T _CryptSSC2_State;       // the shared state StringEncrypt fills unused characters from
extern const char D_00497008[];     // the shared state's first key
extern const char D_00497018[];     // its second key

void CryptSSC2Init(CryptSSC2T* pState, const char* pKey, int iKeyLen, int iIter);
void CryptSSC2Apply(CryptSSC2T* pState, unsigned char* pBuffer, int iLength);

INCLUDE_ASM("dirtysock/cryptssc2", CryptSSC2Init);
#ifdef SKIP_ASM
// Keys the cipher: iIter rounds of 256 swaps driven by the key (a negative iKeyLen takes the key as a string).
// A negative iIter mixes the key into the existing state instead of starting from the identity.
void CryptSSC2Init(CryptSSC2T* pState, const char* pKey, int iKeyLen, int iIter)
{
    int iIndex;
    unsigned int uWalk;
    unsigned char uSwap;

    if (_CryptSSC2_bKeyed == 0) {
        _CryptSSC2_bKeyed = 1;
        CryptSSC2Init(&_CryptSSC2_State, D_00497008, -1, 10);
    }
    if (iIter < 0) {
        iIter = -iIter;
    } else {
        unsigned char* pFill;
        iIndex = 255;
        pFill = &pState->aState[255];
        for (; iIndex >= 0; iIndex--) {
            *pFill-- = iIndex;
        }
        pState->uIndex = 0;
        pState->uWalk = 0;
    }
    if (iKeyLen < 0) {
        for (iKeyLen = 0; ((const unsigned char*)pKey)[iKeyLen] != 0; iKeyLen++) {
        }
    }
    if (iKeyLen > 0) {
        uWalk = 0;
        for (iIndex = 0; iIndex < iIter * 256; iIndex++) {
            uSwap = pState->aState[iIndex & 0xFF];
            uWalk = (uWalk >> 8) ^ D_00496C08[(uWalk & 0xFF) ^ ((const unsigned char*)pKey)[iIndex % iKeyLen]];
            uWalk = (uWalk >> 8) ^ D_00496C08[(uWalk & 0xFF) ^ uSwap];
            pState->aState[iIndex & 0xFF] = pState->aState[uWalk & 0xFF];
            pState->aState[uWalk & 0xFF] = uSwap;
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/cryptssc2", CryptSSC2Apply);
#ifdef SKIP_ASM
// Encrypts or decrypts iLength bytes in place.
void CryptSSC2Apply(CryptSSC2T* pState, unsigned char* pBuffer, int iLength)
{
    unsigned char uIndex = pState->uIndex;
    unsigned int uWalk = pState->uWalk;
    unsigned char uSwapA, uSwapB;

    for (; iLength > 0; iLength--) {
        uWalk = (uWalk >> 8) ^ D_00496C08[(uWalk & 0xFF) ^ pState->aState[uIndex++]];
        uSwapA = pState->aState[uIndex];
        uSwapB = pState->aState[uWalk & 0xFF];
        pState->aState[uIndex] = uSwapB;
        pState->aState[uWalk & 0xFF] = uSwapA;
        *pBuffer++ ^= pState->aState[(unsigned char)(uSwapA - uSwapB)];
    }
    pState->uIndex = uIndex;
    pState->uWalk = uWalk;
}
#endif

INCLUDE_ASM("dirtysock/cryptssc2", CryptSSC2StringEncrypt);
#ifdef SKIP_ASM
// Encrypts pSrc into printable characters (0x20-0x7F); once pSrc ends the rest of pDst is filled with random
// printable characters from the shared state. Always returns 0.
int CryptSSC2StringEncrypt(char* pDst, int iDstLen, const char* pSrc, const char* pKey, int iKeyLen, int iIter)
{
    CryptSSC2T State;
    unsigned char aChar[2];
    int iRand;

    aChar[1] = 0;
    CryptSSC2Init(&State, pKey, iKeyLen, iIter);
    CryptSSC2Init(&_CryptSSC2_State, pKey, iKeyLen, -iIter);
    CryptSSC2Init(&_CryptSSC2_State, D_00497018, -1, -1);
    for (; iDstLen > 1; iDstLen--) {
        if (pSrc == 0) {
            CryptSSC2Apply(&_CryptSSC2_State, &aChar[0], 1);
            aChar[0] = (aChar[0] & 0x3F) + 0x20;
        } else {
            aChar[0] = *pSrc++;
            if (aChar[0] == 0) {
                pSrc = 0;
            }
        }
        if ((unsigned char)(aChar[0] - 0x20) >= 0x5F) {
            aChar[0] = 0x7F;
        }
        CryptSSC2Apply(&State, &aChar[1], 1);
        iRand = aChar[1] % 0x60 + 0x40;
        *pDst++ = ((aChar[0] + iRand) % 0x60) + 0x20;
    }
    if (iDstLen > 0) {
        *pDst = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/cryptssc2", CryptSSC2StringDecrypt);
#ifdef SKIP_ASM
// Decrypts a string made by CryptSSC2StringEncrypt; stops at the 0x7F that marks its end. Always returns 0.
int CryptSSC2StringDecrypt(char* pDst, int iDstLen, const char* pSrc, const char* pKey, int iKeyLen, int iIter)
{
    CryptSSC2T State;
    unsigned char uRand;
    unsigned char uChar;
    int iRand;
    int iIndex = 0;

    uRand = 0;
    CryptSSC2Init(&State, pKey, iKeyLen, iIter);
    while (iIndex < iDstLen - 1) {
        uChar = pSrc[iIndex++];
        if (uChar == 0) {
            break;
        }
        CryptSSC2Apply(&State, &uRand, 1);
        iRand = uRand % 0x60 - 0x40;
        *pDst = ((uChar - iRand) % 0x60) + 0x20;
        if (*pDst == 0x7F) {
            break;
        }
        pDst++;
    }
    if (iIndex < iDstLen) {
        *pDst = 0;
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int _CryptSSC2_bKeyed = 0;
#endif
