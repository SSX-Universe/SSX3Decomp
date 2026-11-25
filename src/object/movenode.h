#ifndef OBJECT_MOVENODE_H
#define OBJECT_MOVENODE_H

#include "common.h"

struct tModifierBlock;

// A moving object in the world. Only the members used by decompiled code are declared (PS2 offsets; the PSP
// build has ModifierBlock at 0x18).
class cMoveNode {
public:
    void addModifierBlock();

    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ tModifierBlock* ModifierBlock;
};

#endif /* OBJECT_MOVENODE_H */
