#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB3B8", func_003DB3B8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DB3B8(unsigned char value, unsigned char ignore, UnkKey* key) {
    int care = key->b2 & ~ignore;
    return ((key->b3 ^ value) & care) == 0;
}
#endif
