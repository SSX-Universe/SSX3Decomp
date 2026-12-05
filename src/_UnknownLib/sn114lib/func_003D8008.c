#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8008", func_003D8008);
#ifdef SKIP_ASM
typedef struct {
    unsigned short c;
    unsigned char b;
    unsigned char a;
} UnkPacked;

int func_003D8008(int a, int b, int c) {
    UnkPacked p;

    p.a = a;
    p.b = b;
    p.c = c;
    return *(int*)&p;
}
#endif
