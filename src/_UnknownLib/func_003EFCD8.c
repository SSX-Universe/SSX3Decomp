#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003EFCD8", LobbyUtilParseHexRange);
#ifdef SKIP_ASM
char* LobbyUtilParseHex(char* cursor, int* out); // parses one hexadecimal number

// Parses one "lo:hi" hexadecimal range from a list, skipping a following comma (LobbyUtil_parseHexRange). Returns the
// position after the range, or 0 when the colon is missing.
char* LobbyUtilParseHexRange(char* rangeText, int* lo, int* hi)
{
    rangeText = LobbyUtilParseHex(rangeText, lo);
    if (*rangeText++ != ':')
        return 0;
    rangeText = LobbyUtilParseHex(rangeText, hi);
    if (*rangeText == ',')
        rangeText++;
    return rangeText;
}
#endif
