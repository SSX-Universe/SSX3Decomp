#ifndef FE_FEMEMCARD_H
#define FE_FEMEMCARD_H

#include "common.h"

// The front end's memory card screen. Offsets are the PS2 ones: PS2 bool is 4 bytes, so they're further
// apart than in the PSP build. Only the members used by decompiled code are declared.
class cFEMemCard {
public:
    void exitSave();

    /* 0x000 */ char Unknown000[0x1A8];
    /* 0x1A8 */ bool mIsProcessing;
    /* 0x1AC */ char Unknown1AC[0x14];
    /* 0x1C0 */ int mState;
    /* 0x1C4 */ char Unknown1C4[0x18];
    /* 0x1DC */ bool mIsSavePressed;
};

#endif /* FE_FEMEMCARD_H */
