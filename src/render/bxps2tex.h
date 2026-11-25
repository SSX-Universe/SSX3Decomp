#ifndef RENDER_BXPS2TEX_H
#define RENDER_BXPS2TEX_H

#include "common.h"

// One texture slot, allocated as "BTexInfo" or "NBTexInfo". Size 0x58; no members decompiled yet.
struct tPS2TexInfo {
    /* 0x00 */ char Unknown00[0x58];
};

// The PS2 texture slot table. The class's real name is unknown (the PSP build keeps the same counts and
// array inside cPSPGraphicsMan). Only the members used by decompiled code are declared.
class cPS2TexMan {
public:
    void NewBindTexID(int id);

    /* 0x0 */ int NumBindTextures;
    /* 0x4 */ int NumNonBindTextures;
    /* 0x8 */ tPS2TexInfo* TexInfo[1]; // length unknown
};

#endif /* RENDER_BXPS2TEX_H */
