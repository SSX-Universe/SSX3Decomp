#include "common.h"

extern unsigned char kSJISPunctuationToAscii[]; // the full-width punctuation, from trail byte 0x40 (so index = trail - 0x40)
extern unsigned char kSjisTrailRanges[6]; // {first trail byte, ASCII of it} per range: digits, upper case, lower case

INCLUDE_ASM("_Unknown/func_002C2430", shiftJISToAscii__Fi);
#ifdef SKIP_ASM
// Converts a Shift-JIS double-byte character (lead byte in the low byte, trail byte high) to ASCII, 0 when it has
// none (DevvyDont's convertShiftJisCharToAscii, structure only). Lead 0x81 looks the trail byte up in the
// punctuation table; lead 0x82 covers digits (trail 0x4F-0x58), upper case (0x60-0x79) and lower case (0x81-0x9A)
// through the range table (a trail byte outside all three is mapped with the digits' entry).
// The parameter is an int: retail uses the register as passed, with no 16-bit extension (a short or unsigned short
// parameter gets one); the caller passes a sign-extended halfword.
unsigned char shiftJISToAscii(int character)
{
    unsigned int code = character;
    unsigned int trail = (code >> 8) & 0xFF;
    int i = 0;
    unsigned char* ascii = &kSjisTrailRanges[1];
    code &= 0xFF;
    if (code == 0x81) {
        return kSJISPunctuationToAscii[trail - 0x40];
    }
    if (code == 0x82) {
        if (trail - 0x4F < 10) {
            i = 0;
        } else if (trail - 0x60 < 26) {
            i = 1;
        } else if ((unsigned char)(trail + 0x7F) < 26) {
            i = 2;
        } else {
            i = 0;
        }
        return ascii[i * 2] + (trail - kSjisTrailRanges[i * 2]);
    }
    return 0;
}
#endif
