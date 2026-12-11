#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F62F8", UsbKbdShutdown);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
} tUnknown00525F80;

extern tUnknown00525F80 usbkbdstate[];
void func_0040C220();
int UsbKbdUnloadModule(int id, int kind);

int UsbKbdShutdown(void)
{
    int first;
    func_0040C220();
    first = UsbKbdUnloadModule(usbkbdstate[0].Unknown4, 1);
    return first | UsbKbdUnloadModule(usbkbdstate[0].Unknown0, 2);
}
#endif
