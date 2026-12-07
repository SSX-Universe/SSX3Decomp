#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C15D8", func_003C15D8);
#ifdef SKIP_ASM
// strcat without a return value.
void func_003C15D8(char* dest, const char* src)
{
    while (*dest) {
        dest++;
    }
    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
}
#endif
