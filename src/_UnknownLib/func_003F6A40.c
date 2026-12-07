#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6A40", func_003F6A40);
#ifdef SKIP_ASM
void func_003F6960(int command, int arg1, int arg2, void* buffer, int size);
int func_00426B48(void* client, int number, int mode);

extern char D_00526100[];
extern char D_00526140[];
extern char D_005261C0[];
extern char D_004A5B14;
extern unsigned int D_004A5B18;

void func_003F6A40()
{
    D_004A5B14 = 1;
    func_00426B48(D_00526100, 0x237, 0);
    D_004A5B18 = ((unsigned int)D_005261C0 & 0x0FFFFFFF) | 0x20000000; // the uncached address
    func_003F6960(0, D_004A5B18, 0, D_00526140, 0x80);
}
#endif
