#include "common.h"

// A range of ASCII characters that map onto consecutive Shift-JIS codes: the code of base, and the character it
// starts at.
struct tUnknownSjisRange {
    unsigned short base;
    unsigned short first;
};
extern tUnknownSjisRange kSjisAsciiRanges[]; // digits, upper case, lower case
extern unsigned short kSjisPunctuation[];    // the punctuation, in ASCII order from the space

INCLUDE_ASM("_Unknown/func_002C2338", asciiToShiftJIS__FUc);
#ifdef SKIP_ASM
// The Shift-JIS full-width form of a printable ASCII character, with its bytes swapped (the lead byte first in
// memory), or 0 for any other character. cMemCard_AsciiToShiftJIS calls it for each character.
short asciiToShiftJIS(unsigned char ascii)
{
    int offset = 0;
    int range = 0;
    unsigned short code;

    if (ascii >= 0x20 && ascii <= 0x2F) {
        offset = 1;
    } else if (ascii >= 0x30 && ascii <= 0x39) {
    } else if (ascii >= 0x3A && ascii <= 0x40) {
        offset = 11;
    } else if (ascii >= 0x41 && ascii <= 0x5A) {
        range = 1;
    } else if (ascii >= 0x5B && ascii <= 0x60) {
        offset = 37;
    } else if (ascii >= 0x61 && ascii <= 0x7A) {
        range = 2;
    } else if (ascii >= 0x7B && ascii <= 0x7E) {
        offset = 0x3F;
    } else {
        return 0;
    }
    if (offset != 0) {
        code = kSjisPunctuation[(ascii - 0x20) + 1 - offset];
    } else {
        code = kSjisAsciiRanges[range].base + ascii - kSjisAsciiRanges[range].first;
    }
    return (code << 8) | (code >> 8);
}
#endif
