#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E7120", func_003E7120);
#ifdef SKIP_ASM
int func_003F4C98(void* call, int module, int command);
int func_003F4C68(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);
int sprintf(char* buffer, const char* format, ...);

extern const char D_004A4860[];

// Formats two values and sends the text with the 'gmut' module's 'advt' command.
void func_003E7120(int value, int first, int second)
{
    char text[0x100];
    int call[4];
    sprintf(text, D_004A4860, first, second);
    func_003F4C98(call, 'gmut', 'advt');
    func_003F4C68(call, 1, value, 0, (int)text, -1, 0, 0, 1, 0);
}
#endif
