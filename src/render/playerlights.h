#ifndef RENDER_PLAYERLIGHTS_H
#define RENDER_PLAYERLIGHTS_H

#include "common.h"
#include "argb.h"

// The lights that only affect one rider. Size 0xB0; names from the PSP debug info (its bools are 1 byte).
class cPlayerLights {
public:
    void Clear();

    /* 0x00 */ tRGB mExtraAmbientLight;
    /* 0x0C */ int mNumDirectionalLights;
    /* 0x10 */ char Unknown10[0x90]; // the directional lights' colours and directions
    /* 0xA0 */ bool mPlayerIsAdditive;
    /* 0xA4 */ bool mBoardIsAdditive;
    /* 0xA8 */ char UnknownA8[0x8];
};

#endif /* RENDER_PLAYERLIGHTS_H */
