#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B49B0", unpacksize);
#ifdef SKIP_ASM
int unpacksizez(const void* src);

int unpacksize(const void* src)
{
    return unpacksizez(src);
}
#endif
