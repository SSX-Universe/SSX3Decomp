#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E7038", NetGameUtilStatus);
#ifdef SKIP_ASM
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

// Sends the 'gmut' module's 'stat' command with two values and returns its result.
int NetGameUtilStatus(int value, int value2)
{
    int call[4];
    int result;
    RpcBind(call, 'gmut', 'stat');
    RpcCall(call, 1, value, value2, 0, 0, 0, 0, 1, &result);
    return result;
}
#endif
