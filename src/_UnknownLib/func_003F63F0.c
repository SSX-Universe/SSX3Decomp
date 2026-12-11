#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F63F0", UsbKbdUpdate);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x9C];
    unsigned int Unknown9C;
    char UnknownA0[0x14];
    int UnknownB4;
    int UnknownB8;
    int UnknownBC;
    int (*UnknownC0)(int value);
} tUnknown00525F80;

extern tUnknown00525F80 usbkbdstate;

int UsbKbdCheckConnections(void);
int UsbKbdSyncRead(void);
void UsbKbdUpdateInfo(void);
void UsbKbdRequestRead(void);

void UsbKbdUpdate(void)
{
    switch (usbkbdstate.Unknown9C) {
    case 0:
        break;
    case 1:
        UsbKbdCheckConnections();
        break;
    case 2:
        UsbKbdSyncRead();
        break;
    case 3:
        if (usbkbdstate.UnknownC0(1)) {
            usbkbdstate.Unknown9C = 0;
        }
        break;
    }
    if (usbkbdstate.Unknown9C == 0) {
        if (usbkbdstate.UnknownC0(0)) {
            usbkbdstate.Unknown9C = 3;
        }
        if (usbkbdstate.Unknown9C == 0) {
            usbkbdstate.UnknownB4++;
            if (usbkbdstate.UnknownB4 > usbkbdstate.UnknownB8) {
                usbkbdstate.UnknownB4 = 0;
                UsbKbdUpdateInfo();
            } else {
                UsbKbdRequestRead();
            }
        }
    }
}
#endif
