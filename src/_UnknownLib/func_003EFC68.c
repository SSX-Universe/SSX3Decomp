#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003EFC68", LobbyUtilParseHex);
#ifdef SKIP_ASM
// Parses a hexadecimal number (0-9, a-f, A-F) and stores it in *out; returns the position after the digits
// (LobbyUtil_parseHex).
char* LobbyUtilParseHex(char* cursor, int* out)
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
