#include "common.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/strlen", strlen__FPCUs);
#ifdef SKIP_ASM
int strlen(const unsigned short* string)
{
    int length = 0;

    while (*string++) {
        length++;
    }
    return length;
}
#endif
