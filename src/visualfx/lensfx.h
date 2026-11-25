#ifndef VISUALFX_LENSFX_H
#define VISUALFX_LENSFX_H

#include "common.h"

// Draws the lens halos. Only the members used by decompiled code are declared.
class cLensFxMan {
public:
    void Reset(int view);

    /* 0x00 */ char Unknown00[0x60]; // mViewInfo
    /* 0x60 */ int mNumHalo[2];      // halos queued per view; a single int in the PSP build
};

#endif /* VISUALFX_LENSFX_H */
