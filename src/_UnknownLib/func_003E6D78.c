#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E6D78", func_003E6D78);
#ifdef SKIP_ASM
int func_003F4C98(void* call, int module, int command);
int func_003F4C68(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

extern char D_0051EED8[];

// Sends the 'gmlk' module's 'ctrl' command with a value and returns its result.
int func_003E6D78(const int* link, int command, int value)
{
    int result;
    func_003F4C98(D_0051EED8, 'gmlk', 'ctrl');
    func_003F4C68(D_0051EED8, 1, *link, command, (int)&value, 4, 0, 0, 1, &result);
    return result;
}
#endif
