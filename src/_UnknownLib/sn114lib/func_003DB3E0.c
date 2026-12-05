#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB3E0", func_003DB3E0);
#ifdef SKIP_ASM
typedef struct {
    char pad0[6];
    unsigned char b6; /* 0x6 */
} UnkTable;

typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned char c;
} UnkBytes3;

typedef struct {
    int a;
    int b;
    int c;
} UnkTriple;

int func_003DB3E0(UnkTable* t, unsigned int index) {
    int result = -1;
    UnkTriple e;
    unsigned char* base = (unsigned char*)t + (((t->b6 * 2 + 3) & 0x3FC) + 0xC);

    if (index < 8) {
        e.a = ((UnkBytes3*)base)[index].a;
        e.b = ((UnkBytes3*)base)[index].b;
        e.c = ((UnkBytes3*)base)[index].c;
        result = e.a;
    }
    return result;
}
#endif
