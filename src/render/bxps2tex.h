#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "common.h"

// One texture slot, allocated as "BTexInfo" or "NBTexInfo". Size 0x58; no members decompiled yet.
struct tPS2TexInfo {
    /* 0x00 */ char Unknown00[0x58];
};

// One entry of the texture slot table. A free slot holds the link to the next free one.
union tPS2TexSlot {
    tPS2TexInfo* Info;
    tPS2TexSlot* NextFree;
};

// The PS2 texture slot table. The class's real name is unknown (the PSP build keeps the same counts and
// array inside cPSPGraphicsMan). Only the members used by decompiled code are declared.
class cPS2TexMan {
public:
    void NewBindTexID(int id);
    int NewNonBindTexID();

    /* 0x0 */ int NumBindTextures;
    /* 0x4 */ int NumNonBindTextures;
    /* 0x0008 */ tPS2TexSlot TexSlots[2000];
    /* 0x1F48 */ tPS2TexSlot* FreeNonBindSlot; // the head of the free list
};

#endif /* RENDER_BXPS2TEX_H */
