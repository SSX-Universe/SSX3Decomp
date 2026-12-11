#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F60B8", UsbKbdRequestRead);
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

int UsbKbdNextSlot(int start);
int func_0040C390(int index, tUnknown00525F80Entry* entry);

void UsbKbdRequestRead()
{
    int index = UsbKbdNextSlot(usbkbdstate.UnknownA4 + 1);
    if (index != -1) {
        tUnknown00525F80Entry* entry;
        usbkbdstate.UnknownA4 = index;
        entry = &usbkbdstate.UnknownA8[index];
        usbkbdstate.UnknownAC = entry->Unknown00;
        usbkbdstate.UnknownB0 = entry->Unknown04;
        if (func_0040C390(index, entry) == 0) {
            usbkbdstate.Unknown9C = 2;
            usbkbdstate.UnknownA0 = 1;
        }
    }
}
#endif
