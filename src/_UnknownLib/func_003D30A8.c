#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D30A8", func_003D30A8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x54];
    int Unknown54;
} tUnknown003D5290;

extern unsigned char D_0044F42C[];
extern void* D_0044F420[];
extern int D_0044F430[];

int func_003D5450(int index);
tUnknown003D5290* func_003D5290(int id);
void func_002AE768(int handle, int arg1, int arg2);

void func_003D30A8(int id, int arg1, int arg2)
{
    if (D_0044F42C[0] && !D_0044F430[0] && func_003D5450(-1)) {
        tUnknown003D5290* entry = func_003D5290(id);
        func_002AE768(entry ? entry->Unknown54 : -8, arg1, arg2);
        D_0044F430[0] = 0;
        D_0044F420[0] = 0;
    }
}
#endif
