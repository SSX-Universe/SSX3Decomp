#ifndef DIRTYSOCK_LOBBYUTF8_H
#define DIRTYSOCK_LOBBYUTF8_H

#ifdef __cplusplus
extern "C" {
#endif

// DirtySock's UTF-8 helpers (lobbyutf8). The output functions return the bytes or characters written,
// terminator included.

// One range of a translation table: the 8-bit codes of characters uRangeStart to uRangeEnd. A uRangeEnd of 0
// ends the table.
typedef struct Utf8TransTblT {
    unsigned int uRangeStart;
    unsigned int uRangeEnd;
    unsigned char* pCodeTbl;
} Utf8TransTblT;

int Utf8Strip(char* pOut, int iLen, const char* pIn);
int Utf8Replace(char* pOut, int iLen, const char* pIn, char cReplace);
int Utf8StrLen(const char* pStr);
int Utf8EncodeFromUCS2(char* pOut, int iLen, const unsigned short* pIn);
int Utf8DecodeToUCS2(unsigned short* pOut, int iLen, const char* pIn);
int Utf8EncodeFrom8Bit(char* pOut, int iLen, const char* pIn, const unsigned short* pCodeTbl);
int Utf8TranslateTo8Bit(char* pOut, int iLen, const char* pIn, char cReplace, const Utf8TransTblT* pTable);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_LOBBYUTF8_H */
