#ifndef VISUALFX_LENSFX_H
#define VISUALFX_LENSFX_H

#include "common.h"

struct tHaloRecord;

// The clip flags of a primitive; its values are not known yet.
enum GMClipCodes { kGMClipCodes_Unknown = 0 };

// One queued halo. Size 0x30 on the PS2 (the PSP cHalo is 0x38, with two more words at the end).
struct cLightHalo {
    /* 0x00 */ char Unknown00[0x20]; // mZRect, mZSRect
    /* 0x20 */ tHaloRecord* mpHalo;
    /* 0x24 */ float mZDist;
    /* 0x28 */ float mAngle;
    /* 0x2C */ unsigned short mbOnScreen;
    /* 0x2E */ unsigned short mbRequestZSample;
};

// Draws the lens halos. Only the members used by decompiled code are declared.
class cLensFxMan {
public:
    static cLensFxMan* construct(); // the platform's lens effect manager

    void Reset(int view);
    void AddHalo(tHaloRecord* halo, int view);
    void AddLightHalos(const tHaloRecord** halos, int numHalos, GMClipCodes clipCodes, int view);

    /* 0x00 */ char Unknown00[0x60]; // mViewInfo
    /* 0x60 */ int mNumHalo[2];      // halos queued per view; a single int in the PSP build
    /* 0x68 */ cLightHalo mLightHalo[2][256]; // [view][halo]
};

// The PS2 implementation (the PSP build's cPSPLensFxMan). Size 0x6820.
class cPS2LensFxMan : public cLensFxMan {
public:
    cPS2LensFxMan();

    char Unknown6068[0x7B8];
};

#endif /* VISUALFX_LENSFX_H */
