#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6AB8", func_003F6AB8);
#ifdef SKIP_ASM
int func_003F6960(int command, int arg1, int arg2, void* buffer, int size);
extern char D_00526140[];

void func_003F6AB8(int value, int low, int high)
{
    func_003F6960(2, value, (low & 0xFFFF) | (high << 16), D_00526140, 0x80);
}
#endif
