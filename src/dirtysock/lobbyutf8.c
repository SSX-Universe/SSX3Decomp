#include "common.h"
#include "dirtysock/lobbyutf8.h"

// DirtySock's UTF-8 conversions (lobbyutf8; function names from Burnout 3's DirtySock symbols).

INCLUDE_ASM("dirtysock/lobbyutf8", _Utf8GetNumBytes);
#ifdef SKIP_ASM
// How many bytes the UTF-8 sequence that starts with cLead takes (at most 7).
int _Utf8GetNumBytes(unsigned char cLead)
{
    int iNumBytes = 1;
    if (cLead & 0x80) {
        do {
            cLead <<= 1;
            iNumBytes++;
        } while ((iNumBytes < 7) && (cLead & 0x80));
    }
    return iNumBytes;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", _Utf8DecodeToUCS2);
#ifdef SKIP_ASM
// Decodes one character; returns the bytes it took. Sequences longer than 3 bytes are skipped.
int _Utf8DecodeToUCS2(unsigned short* pOut, const unsigned char* pIn)
{
    int iNumBytes;
    if (!(pIn[0] & 0x80)) {
        *pOut = pIn[0];
        iNumBytes = 1;
    } else if ((pIn[0] & 0xE0) == 0xC0) {
        iNumBytes = 2;
        *pOut = ((pIn[0] & ~0xE0) << 6) | (pIn[1] & ~0xC0);
    } else if ((pIn[0] & 0xF0) == 0xE0) {
        iNumBytes = 3;
        *pOut = ((pIn[0] & ~0xF0) << 12) | ((pIn[1] & ~0xC0) << 6) | (pIn[2] & ~0xC0);
    } else {
        iNumBytes = _Utf8GetNumBytes(pIn[0]);
    }
    return iNumBytes;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", _Utf8EncodeFromUCS2);
#ifdef SKIP_ASM
// Encodes one character; returns the bytes written.
int _Utf8EncodeFromUCS2(unsigned char* pOut, unsigned short uChar)
{
    int iNumBytes;
    if (uChar < 0x80) {
        pOut[0] = uChar;
        iNumBytes = 1;
    } else if (uChar < 0x800) {
        iNumBytes = 2;
        pOut[0] = 0xC0 | (uChar >> 6);
        pOut[1] = 0x80 | (uChar & 0x3F);
    } else {
        iNumBytes = 3;
        pOut[0] = 0xE0 | (uChar >> 12);
        pOut[1] = 0x80 | ((uChar >> 6) & 0x3F);
        pOut[2] = 0x80 | (uChar & 0x3F);
    }
    return iNumBytes;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", _Utf8Translate);
#ifdef SKIP_ASM
// Looks a character up in the translation ranges; writes its 8-bit code (or cReplace for a code of 0xFF or a
// character in no range, when cReplace isn't 0) and returns the bytes written.
int _Utf8Translate(char* pOut, const Utf8TransTblT* pTable, unsigned short uChar, char cReplace)
{
    char* pStart = pOut;
    int bFound = 0;
    for (; pTable->uRangeEnd != 0; pTable++) {
        if (uChar >= pTable->uRangeStart && uChar <= pTable->uRangeEnd) {
            unsigned char uCode;
            uChar -= pTable->uRangeStart;
            uCode = pTable->pCodeTbl[uChar];
            if (uCode == 0xFF && cReplace != 0) {
                *pOut = cReplace;
            } else {
                *pOut = uCode;
            }
            pOut++;
            bFound = 1;
            break;
        }
    }
    if (!bFound && cReplace != 0) {
        *pOut++ = cReplace;
    }
    return pOut - pStart;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8Strip);
#ifdef SKIP_ASM
int Utf8Strip(char* pOut, int iLen, const char* pIn)
{
    return Utf8Replace(pOut, iLen, pIn, 0);
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8Replace);
#ifdef SKIP_ASM
// Copies the 7-bit characters, replacing every multi-byte one with cReplace (or dropping it when that is 0).
// Returns the bytes written, terminator included, or 0 for a string with no multi-byte characters.
int Utf8Replace(char* pOut, int iLen, const char* pIn, char cReplace)
{
    int iOut = 0;
    int iIn = 0;
    while (!(pIn[iIn] & 0x80) && (pIn[iIn] != 0)) {
        iIn++;
    }
    if (pIn[iIn] != 0) {
        for (iOut = iIn; (pIn[iIn] != 0) && (iOut < iLen);) {
            if (pIn[iIn] & 0x80) {
                iIn += _Utf8GetNumBytes(pIn[iIn]);
                if (cReplace != 0) {
                    pOut[iOut++] = cReplace;
                }
            } else {
                pOut[iOut++] = pIn[iIn++];
            }
        }
        pOut[iOut++] = 0;
    }
    return iOut;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8StrLen);
#ifdef SKIP_ASM
// The number of characters in the string.
int Utf8StrLen(const char* pStr)
{
    int iIndex = 0;
    int iLen = 0;
    while (pStr[iIndex] != 0) {
        if (pStr[iIndex] & 0x80) {
            iIndex += _Utf8GetNumBytes(pStr[iIndex]);
        } else {
            iIndex++;
        }
        iLen++;
    }
    return iLen;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8EncodeFromUCS2);
#ifdef SKIP_ASM
int Utf8EncodeFromUCS2(char* pOut, int iLen, const unsigned short* pIn)
{
    int iOut = 0;
    iLen -= 2;
    while (*pIn != 0 && iOut < iLen) {
        iOut += _Utf8EncodeFromUCS2((unsigned char*)pOut + iOut, *pIn++);
    }
    pOut[iOut] = 0;
    return iOut + 1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8DecodeToUCS2);
#ifdef SKIP_ASM
// Characters of more than 3 bytes are skipped.
int Utf8DecodeToUCS2(unsigned short* pOut, int iLen, const char* pIn)
{
    int iOut = 0;
    int iIn = 0;
    int iNumBytes;
    iLen -= 1;
    while (pIn[iIn] != 0 && iOut < iLen) {
        iNumBytes = _Utf8DecodeToUCS2(pOut + iOut, (const unsigned char*)pIn + iIn);
        iIn += iNumBytes;
        if (iNumBytes <= 3) {
            iOut++;
        }
    }
    pOut[iOut] = 0;
    return iOut + 1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8EncodeFrom8Bit);
#ifdef SKIP_ASM
int Utf8EncodeFrom8Bit(char* pOut, int iLen, const char* pIn, const unsigned short* pCodeTbl)
{
    int iOut = 0;
    iLen -= 2;
    while (*pIn != 0 && iOut < iLen) {
        // The table is indexed by byte offset; plain pCodeTbl[...] swaps the addu operands.
        iOut += _Utf8EncodeFromUCS2((unsigned char*)pOut + iOut, *(const unsigned short*)((const char*)pCodeTbl + (*(const unsigned char*)pIn++ << 1)));
    }
    pOut[iOut] = 0;
    return iOut + 1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyutf8", Utf8TranslateTo8Bit);
#ifdef SKIP_ASM
int Utf8TranslateTo8Bit(char* pOut, int iLen, const char* pIn, char cReplace, const Utf8TransTblT* pTable)
{
    int iOut = 0;
    int iIn = 0;
    unsigned short uChar;
    iLen -= 1;
    while (pIn[iIn] != 0 && iOut < iLen) {
        iIn += _Utf8DecodeToUCS2(&uChar, (const unsigned char*)pIn + iIn);
        iOut += _Utf8Translate(pOut + iOut, pTable, uChar, cReplace);
    }
    pOut[iOut] = 0;
    return iOut + 1;
}
#endif
