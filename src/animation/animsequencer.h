#ifndef ANIMATION_ANIMSEQUENCER_H
#define ANIMATION_ANIMSEQUENCER_H

#include "common.h"

// A callback point in an animation. Size 0x10.
struct tTrigger {
    /* 0x0 */ int ID;
    /* 0x4 */ bool IsEndTrigger;
    /* 0x8 */ float TriggerTime;
    /* 0xC */ tTrigger* Next;
};

// One playing animation (up to three blended sub-animations). Size 0xD0 on PSP.
// Only the members used by decompiled code are declared so far; offsets are confirmed on PS2.
class cAnimSequence {
public:
    void removeAllTriggers();

    /* 0x00 */ int SequenceID;
    /* 0x04 */ char Unknown04[0xA8];  // SubAnims, OrientationOffset, IsFlipped, Priority, Mask, weights, fade times
    /* 0xAC */ tTrigger* Triggers;
};

// The list of animations playing on a model. Size 0x8.
class cAnimSequencer {
public:
    void init();

    /* 0x0 */ int NumPlaying;
    /* 0x4 */ cAnimSequence* PlayList;
};

#endif /* ANIMATION_ANIMSEQUENCER_H */
