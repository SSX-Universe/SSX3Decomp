#ifndef ONLINE_USBKEYBOARD_H
#define ONLINE_USBKEYBOARD_H

#include "common.h"

// The USB keyboard (the class name is retail's allocation tag; July 17 has online/usbkeyboard.{h,cpp}).
// Only what decompiled code reads is declared. Size 0x464.
class cUsbKeyboard {
public:
    cUsbKeyboard();
    ~cUsbKeyboard();

    /* 0x000 */ char Unknown00[0x88];
    /* 0x088 */ unsigned int Unknown88; // flags; cKeyboardPopup starts with caps on when bit 1 is set
    /* 0x08C */ char Unknown8C[0x3D4];
    /* 0x460 */ int mbInitialised; // the library started; the destructor shuts it down
};

// The one keyboard (small data).
extern cUsbKeyboard* D_004A33F0;

// Create and destroy D_004A33F0 (unnamed; see docs/unnamed_symbols.md).
void func_00266788();
void func_002667C0();
// The library's per-keyboard callback (unnamed; see docs/unnamed_symbols.md).
void func_002668A8(int keyboard, int unknown);

#endif /* ONLINE_USBKEYBOARD_H */
