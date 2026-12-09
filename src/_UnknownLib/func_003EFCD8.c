#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003EFCD8", func_003EFCD8);
#ifdef SKIP_ASM
char* func_003EFC68(char* cursor, int* out); // parses one hexadecimal number

// Parses one "lo:hi" hexadecimal range from a list, skipping a following comma (LobbyUtil_parseHexRange). Returns the
// position after the range, or 0 when the colon is missing.
char* func_003EFCD8(char* rangeText, int* lo, int* hi)
{
    rangeText = func_003EFC68(rangeText, lo);
    if (*rangeText++ != ':')
        return 0;
    rangeText = func_003EFC68(rangeText, hi);
    if (*rangeText == ',')
        rangeText++;
    return rangeText;
}
#endif
