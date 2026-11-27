#ifndef ONLINE_USBKEYBOARD_H
#define ONLINE_USBKEYBOARD_H

#include "common.h"

// The object at D_004A33F0 (created and destroyed by this unit); neither it nor its class has a known name.
// Only what decompiled code reads is declared.
struct tUnknown004A33F0 {
    /* 0x00 */ char Unknown00[0x88];
    /* 0x88 */ unsigned int Unknown88; // flags; cKeyboardPopup starts with caps on when bit 1 is set
};

#endif /* ONLINE_USBKEYBOARD_H */
