#ifndef ANIMATION_GAMEANIMMAP_H
#define ANIMATION_GAMEANIMMAP_H

#include "common.h"
#include "animation/animsequencer.h"

// Maps the game's animation slots (tGameAnimDataID) to loaded animations. The PS2 build has 518 slots
// (803 in the PSP build). Only the members used by decompiled code are declared.
class cAdfDataSource;

class cGameAnimMap {
public:
    tAnimID getMap(int id) const { return GameAnimMap[id]; }
    // Unnamed (see docs/unnamed_symbols.md).
    void func_00314F30(int sourceID, cAdfDataSource* source);
    void func_003150B0();

    /* 0x0000 */ unsigned int GameAnimHashes[518];
    /* 0x0818 */ unsigned int GameAnimSort[518];
    /* 0x1030 */ tAnimID GameAnimMap[518];

    static cGameAnimMap* TheGameAnimMap;
};

#endif /* ANIMATION_GAMEANIMMAP_H */
