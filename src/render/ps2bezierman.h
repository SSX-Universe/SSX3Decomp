#ifndef RENDER_PS2BEZIERMAN_H
#define RENDER_PS2BEZIERMAN_H

#include "render/bezierman.h"

// One 256-byte entry of the VIF packet cache.
struct tUnknownVifCacheEntry {
    char Unknown00[0x100];
};

// The PS2 patch renderer (the PSP's cPSPBezierMan). Size 0x9C90. Only the members used by decompiled code are
// declared.
class cPS2BezierMan : public cBezierMan {
public:
    cPS2BezierMan();
    tUnknownVifCacheEntry* GetVifCache(int entry, int buffer);

    /* 0x008 */ char Unknown008[0x444];
    /* 0x44C */ tUnknownVifCacheEntry* VifCache[2]; // the array length is not confirmed
    /* 0x454 */ char Unknown454[0x983C];
};

#endif /* RENDER_PS2BEZIERMAN_H */
