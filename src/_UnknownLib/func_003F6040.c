#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6040", UsbKbdNextSlot);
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

// The next entry from start (wrapping) that is present and not marked, or -1.
int UsbKbdNextSlot(int start)
{
    int i;
    for (i = 0; i < usbkbdstate.Unknown90; i++, start++) {
        if (start >= usbkbdstate.Unknown90) {
            start = 0;
        }
        if (usbkbdstate.Unknown10[start] && !usbkbdstate.UnknownA8[start].Unknown88) {
            return start;
        }
    }
    return -1;
}
#endif
