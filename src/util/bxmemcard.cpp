// cMemCard's platform-independent part (PSP util/bxmemcard.cpp; July 17 has the file too): the ASCII/Shift-JIS
// conversions, CreateInstance and DeleteInstance. cPS2MemCard follows in util/bxps2memcard.
#include "common.h"
#include "bx/memman.h"
#include "util/bxps2memcard.h"
#include "main/memcard.h"

#ifdef SKIP_ASM
// The two per-character helpers, defined at the end of the file.
short asciiToShiftJIS(unsigned char ascii);
unsigned char shiftJISToAscii(int character);
#endif

// A range of ASCII characters that map onto consecutive Shift-JIS codes: the code of base, and the character it
// starts at.
struct tSjisRange {
    unsigned short base;
    unsigned short first;
};

// This unit's .data: the tables asciiToShiftJIS and shiftJISToAscii read.
tSjisRange kSjisAsciiRanges[4] = {
    { 0x824F, 0x30 }, { 0x8260, 0x41 }, { 0x8281, 0x61 }, { 0, 0 },
};
unsigned short kSjisPunctuation[36] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196, 0x817B,
    0x8143, 0x817C, 0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816D,
    0x818F, 0x816E, 0x814F, 0x8151, 0x8165, 0x816F, 0x8162, 0x8170, 0x8150, 0x0000, 0x0000, 0x0000,
};
unsigned char kSJISPunctuationToAscii[88] = {
    0x20, 0x00, 0x00, 0x2C, 0x2E, 0x00, 0x3A, 0x3B, 0x3F, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E,
    0x7E, 0x5F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2F, 0x00,
    0x00, 0x00, 0x7C, 0x00, 0x00, 0x60, 0x27, 0x00, 0x22, 0x28, 0x29, 0x00, 0x00, 0x5B, 0x5D, 0x7B,
    0x7D, 0x3C, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2B, 0x2D, 0x00, 0x00, 0x00,
    0x00, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5C,
    0x24, 0x00, 0x00, 0x25, 0x23, 0x26, 0x2A, 0x40,
};

INCLUDE_ASM("util/bxmemcard", AsciiToShiftJIS__FPvPUsPCc);
#ifdef SKIP_ASM
// Converts a NUL-terminated byte string to 16-bit characters through asciiToShiftJIS (the first argument is unused).
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src)
{
    while (*src) {
        *dest++ = asciiToShiftJIS(*src++);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("util/bxmemcard", ShiftJISToAscii__FPvPcPCs);
#ifdef SKIP_ASM
// Unnamed (devvy: cMemCard::ShiftJISToAscii; the first argument is an unused this): converts a zero-terminated
// string of 16-bit Shift-JIS characters to ASCII, ending the output with a 0.
void ShiftJISToAscii(void* self, char* dst, const short* src)
{
    for (; *src != 0; src++, dst++) {
        *dst = shiftJISToAscii(*src);
    }
    *dst = 0;
}
#endif

INCLUDE_ASM("util/bxmemcard", CreateInstance__8cMemCard);
#ifdef SKIP_ASM
cMemCard* cMemCard::CreateInstance()
{
    return new ("cPS2MemCard", 0x100, 0) cPS2MemCard;
}
#endif

INCLUDE_ASM("util/bxmemcard", DeleteInstance__8cMemCardP8cMemCard);
#ifdef SKIP_ASM
void cMemCard::DeleteInstance(cMemCard* pMemCard)
{
    delete pMemCard;
}
#endif

extern tSjisRange kSjisAsciiRanges[]; // digits, upper case, lower case
extern unsigned short kSjisPunctuation[];    // the punctuation, in ASCII order from the space

INCLUDE_ASM("util/bxmemcard", asciiToShiftJIS__FUc);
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

extern unsigned char kSJISPunctuationToAscii[]; // the full-width punctuation, from trail byte 0x40 (so index = trail - 0x40)
extern unsigned char kSjisTrailRanges[6]; // {first trail byte, ASCII of it} per range: digits, upper case, lower case

INCLUDE_ASM("util/bxmemcard", shiftJISToAscii__Fi);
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
