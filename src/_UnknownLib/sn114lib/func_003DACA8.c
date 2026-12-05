#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DACA8", func_003DACA8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    short id;           /* 0x0 */
    char pad2[2];
    unsigned char base; /* 0x4 */
    unsigned char kind; /* 0x5 */
    unsigned char value; /* 0x6 */
} UnkRoll;

int func_003DACA8(UnkRoll* p) {
    p->value = p->base + func_003DB5C0(p->kind, p->id);
    return 1;
}
#endif
