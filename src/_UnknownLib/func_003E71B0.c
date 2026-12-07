#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E71B0", func_003E71B0);
#ifdef SKIP_ASM
int func_003F4C98(void* call, int module, int command);
int func_003F4C68(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

// Sends the 'gmut' module's 'with' command with one value.
void func_003E71B0(int value)
{
    int call[4];
    func_003F4C98(call, 'gmut', 'with');
    func_003F4C68(call, 1, value, 0, 0, 0, 0, 0, 1, 0);
}
#endif
