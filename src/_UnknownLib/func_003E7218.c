#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E7218", NetGameUtilLocate);
#ifdef SKIP_ASM
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

extern const char D_004A4868[]; // the default text

// Sends the 'gmut' module's 'loca' command with a text and returns its result.
int NetGameUtilLocate(int value, int unknown, const char* text)
{
    int call[4];
    int result;
    if (text == 0) {
        text = D_004A4868;
    }
    RpcBind(call, 'gmut', 'loca');
    RpcCall(call, 1, value, 0, (int)text, -1, 0, 0, 1, &result);
    return result;
}
#endif
