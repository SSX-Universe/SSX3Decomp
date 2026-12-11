#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6138", UsbKbdSyncRead);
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

int func_0040C810(int mode, int* result);

int UsbKbdSyncRead()
{
    int result;
    int status = func_0040C810(0, &result);
    if (status != 0) {
        return status;
    }
    {
        tUnknown00525F80Entry* entry = &usbkbdstate.UnknownA8[usbkbdstate.UnknownA4];
        if (entry->Unknown08 > 0 || entry->Unknown04 != usbkbdstate.UnknownB0
            || entry->Unknown00 != usbkbdstate.UnknownAC) {
            entry->Unknown88 = 1;
        }
        usbkbdstate.UnknownA0 = 0;
        usbkbdstate.Unknown9C = 0;
    }
    return status;
}
#endif
