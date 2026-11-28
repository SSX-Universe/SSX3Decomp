#include "common.h"
#include "huff.h"

INCLUDE_ASM("_Unknown/HUFF_decode", HUFF_decode);

#ifdef SKIP_ASM
int HUFF_decode(const void* source, int unknown, void* dest)
{
    return func_002C76C0(source, dest);
}
#endif
