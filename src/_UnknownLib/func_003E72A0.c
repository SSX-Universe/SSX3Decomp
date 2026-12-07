#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E72A0", func_003E72A0);
#ifdef SKIP_ASM
int func_003F4C98(void* call, int module, int command);
int func_003F4C68(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

extern const char D_004A4868[]; // the default text

// Sends the 'gmut' module's 'quer' command and returns its result.
int func_003E72A0(int value, const char* text, int arg2, int arg3)
{
    int call[4];
    int result;
    if (text == 0) {
        text = D_004A4868;
    }
    func_003F4C98(call, 'gmut', 'quer');
    func_003F4C68(call, 5, value, 0, (int)text, -1, arg2, arg3, 1, &result);
    return result;
}
#endif
