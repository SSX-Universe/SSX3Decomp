#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB008", func_003DB008);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    char pad0;
    unsigned char level; /* 0x1 */
} UnkLevel;

int func_003DB008(UnkLevel* p) {
    return func_003DB5C0(100, -1) < p->level;
}
#endif
