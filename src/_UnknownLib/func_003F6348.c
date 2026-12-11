#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6348", UsbKbdGetState);
#ifdef SKIP_ASM
extern int _IopRpc_Data[];

int UsbKbdGetState(void) {
    return _IopRpc_Data[0];
}
#endif
