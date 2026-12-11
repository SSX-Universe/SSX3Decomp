#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C15D8", SNDDRV_strcat);
#ifdef SKIP_ASM
// strcat without a return value.
void SNDDRV_strcat(char* dest, const char* src)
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
