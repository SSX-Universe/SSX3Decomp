#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F64E0", UsbKbdFetch);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x88];
    unsigned char Unknown88;
    char Unknown89[3];
} tUnknown00525F80Entry;

typedef struct {
    char Unknown00[0xA8];
    tUnknown00525F80Entry* UnknownA8;
} tUnknown00525F80;

extern tUnknown00525F80 usbkbdstate;

tUnknown00525F80Entry* UsbKbdFetch(int index)
{
    tUnknown00525F80Entry* entry = (tUnknown00525F80Entry*)(index * sizeof(tUnknown00525F80Entry) + (int)usbkbdstate.UnknownA8);
    if (entry->Unknown88 == 1) {
        entry->Unknown88 = 0;
        return &usbkbdstate.UnknownA8[index];
    }
    return 0;
}
#endif
