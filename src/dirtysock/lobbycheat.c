// DirtySock's lobbycheat object (Burnout 3 PS2 debug symbols: _CheatParseHex, _CheatParseRange, CheatCalcResponse).
#include "common.h"

#ifdef SKIP_ASM
// The MD5 state (dirtysock/cryptmd5; only its size is used here).
typedef struct {
    char Unknown00[0x60];
} tMD5Context;

extern unsigned int _MemPoolBase; // gp+0x19A8: the lowest address a range may start at
extern unsigned int _MemPoolSize; // gp+0x19AC: the address a range must end below

void CryptMD5Init(tMD5Context* context);
void CryptMD5Update(tMD5Context* context, const void* buffer, int length);
void CryptMD5Final(tMD5Context* context, void* buffer, int length);
#endif

INCLUDE_ASM("dirtysock/lobbycheat", _CheatParseHex);
#ifdef SKIP_ASM
// Parses a hexadecimal number (0-9, a-f, A-F) and stores it in *out; returns the position after the digits
// (LobbyUtil_parseHex).
char* _CheatParseHex(char* cursor, unsigned int* out)
{
    int value = 0;
    int digit;
    for (;; cursor++) {
        if ((unsigned char)(*(unsigned char*)cursor - '0') < 10 || (unsigned char)(*(unsigned char*)cursor - 'a') < 6
            || (unsigned char)(*(unsigned char*)cursor - 'A') < 6) {
            digit = *cursor;
            if (digit >= ':') {
                digit = (char)(digit + 9);
            }
            value = (value << 4) | (digit & 0xF);
            continue;
        }
        break;
    }
    *out = value;
    return cursor;
}
#endif

INCLUDE_ASM("dirtysock/lobbycheat", _CheatParseRange);
#ifdef SKIP_ASM
// Parses one "lo:hi" hexadecimal range from a list, skipping a following comma (LobbyUtil_parseHexRange). Returns the
// position after the range, or 0 when the colon is missing.
char* _CheatParseRange(char* rangeText, unsigned int* lo, unsigned int* hi)
{
    rangeText = _CheatParseHex(rangeText, lo);
    if (*rangeText++ != ':')
        return 0;
    rangeText = _CheatParseHex(rangeText, hi);
    if (*rangeText == ',')
        rangeText++;
    return rangeText;
}
#endif

INCLUDE_ASM("dirtysock/lobbycheat", CheatCalcResponse);
#ifdef SKIP_ASM
// Hashes the range list text and the memory ranges it names (devvy LobbyUtil_hashMemoryRanges): every "lo:hi" range
// inside the allowed addresses is fed to the MD5, then the text again, and the digest is written to the output.
void CheatCalcResponse(char* rangeText, int textLength, void* digest, int digestLength)
{
    tMD5Context context;
    unsigned int lo;
    unsigned int hi;
    char* text;
    CryptMD5Init(&context);
    text = rangeText;
    CryptMD5Update(&context, text, textLength);
    if (text != 0) {
        do {
            rangeText = _CheatParseRange(rangeText, &lo, &hi);
            if (lo == 0 || hi == 0) {
                break;
            }
            if (lo >= _MemPoolBase && hi < _MemPoolSize && lo < hi) {
                CryptMD5Update(&context, (void*)lo, hi - lo);
            }
        } while (rangeText != 0);
    }
    CryptMD5Update(&context, text, textLength);
    CryptMD5Final(&context, digest, digestLength);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int _MemPoolBase = 0x100000;
unsigned int _MemPoolSize = 0x2000000;
#endif
