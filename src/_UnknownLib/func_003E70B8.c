#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E70B8", NetGameUtilTable);
#ifdef SKIP_ASM
int RpcBind(void* call, int module, int command);
int RpcCall(void* call, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                  int* result);

// Sends the 'gmut' module's 'stat' command with one value.
void NetGameUtilTable(int value)
{
    int call[4];
    RpcBind(call, 'gmut', 'stat');
    RpcCall(call, 1, value, 0, 0, 0, 0, 0, 1, 0);
}
#endif
