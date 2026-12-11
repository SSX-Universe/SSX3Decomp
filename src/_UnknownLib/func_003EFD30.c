#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003EFD30", LobbyUtilHashMemory);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x60];
} tUnknownMD5Context;

extern unsigned int D_004A17B4; // the lowest address a range may start at
extern unsigned int D_004A17B8; // the address a range must end below
void CryptMD5Init(tUnknownMD5Context* context);
void CryptMD5Update(tUnknownMD5Context* context, const void* buffer, int length);
void CryptMD5Final(tUnknownMD5Context* context, void* buffer, int length);
char* LobbyUtilParseHexRange(char* rangeText, unsigned int* lo, unsigned int* hi); // parses one "lo:hi" range

// Hashes the range list text and the memory ranges it names (devvy LobbyUtil_hashMemoryRanges): every "lo:hi" range
// inside the allowed addresses is fed to the MD5, then the text again, and the digest is written to the output.
void LobbyUtilHashMemory(char* rangeText, int textLength, void* digest, int digestLength)
{
    tUnknownMD5Context context;
    unsigned int lo;
    unsigned int hi;
    char* text;
    CryptMD5Init(&context);
    text = rangeText;
    CryptMD5Update(&context, text, textLength);
    if (text != 0) {
        do {
            rangeText = LobbyUtilParseHexRange(rangeText, &lo, &hi);
            if (lo == 0 || hi == 0) {
                break;
            }
            if (lo >= D_004A17B4 && hi < D_004A17B8 && lo < hi) {
                CryptMD5Update(&context, (void*)lo, hi - lo);
            }
        } while (rangeText != 0);
    }
    CryptMD5Update(&context, text, textLength);
    CryptMD5Final(&context, digest, digestLength);
}
#endif
