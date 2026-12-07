#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4918", func_003C4918);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    char Unknown4[0xC];
} tUnknown0050AD00Entry;

typedef struct {
    char Unknown000[0xCC0];
    volatile unsigned char UnknownCC0;
    char UnknownCC1;
    volatile char UnknownCC2;
    char UnknownCC3[5];
    tUnknown0050AD00Entry UnknownCC8[0x1C];
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;
void func_003C45E8(int value);

void func_003C4918(int id)
{
    int i;
    for (i = 0; i < 0x1C; i++) {
        if (D_0050AD00.UnknownCC8[i].Unknown0 == id) {
            D_0050AD00.UnknownCC2 = 0;
            D_0050AD00.UnknownCC0--;
            D_0050AD00.UnknownCC8[i].Unknown0 = 0;
            func_003C45E8(1);
            return;
        }
    }
}
#endif
