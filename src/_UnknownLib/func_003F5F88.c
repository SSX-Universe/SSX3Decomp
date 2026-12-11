#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5F88", UsbKbdCheckConnections);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x10];
    unsigned char Unknown10[0x80];
    int Unknown90; // the number of entries
    unsigned char Unknown94[8];
    int Unknown9C;
    char UnknownA0;
    char UnknownA1[0x1B];
    void (*UnknownBC)(int index, int value);
} tUnknown00525F80;

extern tUnknown00525F80 usbkbdstate;

int func_0040C810(int mode, int* status);

int UsbKbdCheckConnections(void)
{
    int status[4];
    int result = func_0040C810(1, status);
    if (result != 0) {
        return result;
    }
    {
        int i;
        for (i = 0; i < usbkbdstate.Unknown90; i++) {
            if (usbkbdstate.Unknown94[i] != usbkbdstate.Unknown10[i]) {
                usbkbdstate.UnknownBC(i, usbkbdstate.Unknown10[i]);
            }
        }
        usbkbdstate.UnknownA0 = 0;
        usbkbdstate.Unknown9C = 0;
    }
    return result;
}
#endif
