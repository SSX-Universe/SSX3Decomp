#include "common.h"

INCLUDE_ASM("_Unknown/func_002C2868", strToLower__FPc);
#ifdef SKIP_ASM
// Makes the string's ASCII letters lower case.
void strToLower(char* string)
{
    while (*string) {
        if (*string >= 'A' && *string <= 'Z') {
            *string += 'a' - 'A';
        }
        string++;
    }
}
#endif
