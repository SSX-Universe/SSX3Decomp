#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6BA0", func_003F6BA0);
#ifdef SKIP_ASM
void func_003F6960(int command, int arg1, int arg2, void* buffer, int size);

extern int D_00526140[];

void func_003F6BA0(int* first, int* second)
{
    func_003F6960(7, 0, 0, D_00526140, 0x80);
    *first = D_00526140[0];
    *second = D_00526140[1];
}
#endif
