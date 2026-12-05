#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA718", func_003DA718);
#ifdef SKIP_ASM
int func_003DA718(unsigned char* map, int bit) {
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}
#endif
