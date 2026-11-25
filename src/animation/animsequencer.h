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
    ~cAnimSequence() { removeAllTriggers(); }
    void removeAllTriggers();
    void fadeWeight(float target, float time);
    void fadeOutAndExpire(float time);
    void removeEndTrigger(int trigger);

    /* 0x00 */ int SequenceID;
    /* 0x04 */ char Unknown04[0x94];  // SubAnims, OrientationOffset, IsFlipped, Priority, Mask
    /* 0x98 */ float TargetWeight;
    /* 0x9C */ float WeightTimer;
    /* 0xA0 */ bool IsFadeOutExpire;
    /* 0xA4 */ char UnknownA4[0x8];  // padding to align to 0xAC
    /* 0xAC */ tTrigger* Triggers;
    /* 0xB0 */ char UnknownB0[0x18];
    /* 0xC8 */ cAnimSequence* Next; // PSP 0xC4
};

// The list of animations playing on a model. Size 0x8.
class cAnimSequencer {
public:
    void init();
    void expire(cAnimSequence* sequence);
    void expireAll();
    cAnimSequence* getSequence(int index);
    void fadeOutAndExpireAll(float time);
    void removeAllEndTriggers(int trigger);

    /* 0x0 */ int NumPlaying;
    /* 0x4 */ cAnimSequence* PlayList;
};

#endif /* ANIMATION_ANIMSEQUENCER_H */
