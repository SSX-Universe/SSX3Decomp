#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F63E0", UsbKbdSetUserData);
#ifdef SKIP_ASM
extern int _IopRpc_Args[];

void UsbKbdSetUserData(int value) {
    _IopRpc_Args[0] = value;
}
#endif
