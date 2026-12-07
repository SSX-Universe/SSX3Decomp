#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E6FC8", NetGameUtilComplete);
#ifdef SKIP_ASM
int func_003F4C98(void* call, int module, int command);
int func_003F4C68(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

// Sends the 'gmut' module's 'comp' command and returns its result: the comm ref once the connection is up.
int NetGameUtilComplete(int value)
{
    int call[4];
    int result;
    func_003F4C98(call, 'gmut', 'comp');
    func_003F4C68(call, 1, value, 0, 0, 0, 0, 0, 1, &result);
    return result;
}
#endif
