#include "common.h"

// DirtySock's SSC2 stream cipher (cryptssc2; function names from Burnout 3's DirtySock symbols).

typedef struct CryptSSC2T {
    unsigned char aState[256];
    unsigned char uIndex;
    unsigned int uWalk;
} CryptSSC2T;

extern const unsigned int D_00496C08[256]; // the CRC-32 table the key walk steps through

INCLUDE_ASM("dirtysock/cryptssc2", CryptSSC2Init);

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

INCLUDE_ASM("dirtysock/cryptssc2", CryptSSC2StringDecrypt);

