#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5F08", UsbKbdUpdateInfo);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    char Unknown0C[0x7C];
    unsigned char Unknown88;
    char Unknown89[3];
} tUnknown00525F80Entry;

typedef struct {
    char Unknown00[8];
    char Unknown08[8];
    unsigned char Unknown10[0x80];
    int Unknown90; // the number of entries
    unsigned char Unknown94[8];
    int Unknown9C;
    char UnknownA0;
    char UnknownA1[3];
    int UnknownA4; // the current entry
    tUnknown00525F80Entry* UnknownA8;
    int UnknownAC;
    int UnknownB0;
} tUnknown00525F80;

extern tUnknown00525F80 usbkbdstate;

int func_0040C2E8(void* name);

void UsbKbdUpdateInfo()
{
    int i;
    for (i = 0; i < usbkbdstate.Unknown90; i++) {
        usbkbdstate.Unknown94[i] = usbkbdstate.Unknown10[i];
    }
    if (func_0040C2E8(usbkbdstate.Unknown08) == 0) {
        usbkbdstate.Unknown9C = 1;
        usbkbdstate.UnknownA0 = 1;
    }
}
#endif
