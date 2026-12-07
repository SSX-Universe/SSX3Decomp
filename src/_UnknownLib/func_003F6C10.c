#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6C10", func_003F6C10);
#ifdef SKIP_ASM
int func_003F6960(int command, int arg1, int arg2, void* buffer, int size);
extern char D_00526140[];

void func_003F6C10(int value1, int value2)
{
    func_003F6960(6, value1, value2, D_00526140, 0x80);
}
#endif
