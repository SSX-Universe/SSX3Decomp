#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6538", UsbKbdPoll);
#ifdef SKIP_ASM
void UsbKbdUpdate();
int UsbKbdGetState(void);
int UsbKbdIsConnected(int index);

int UsbKbdPoll()
{
    int i;
    UsbKbdUpdate();
    for (i = 0; i < UsbKbdGetState(); i++) {
        if (UsbKbdIsConnected(i) == 1) {
            return 1;
        }
    }
    return 0;
}
#endif
