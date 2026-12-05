#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DAA10", func_003DAA10);
#ifdef SKIP_ASM
typedef struct {
    char pad0[4];
    unsigned char mode; /* 0x4: low 2 bits */
} UnkMode;

int func_003DAA10(UnkMode* p, int kind) {
    unsigned int mode = p->mode & 3;

    if (mode == 1 && kind == 2) {
        return 1;
    }
    if (mode == 2 && kind != 2) {
        return 1;
    }
    return mode == 0;
}
#endif
