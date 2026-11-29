#ifndef OBJECT_ANIMOBJECT_H
#define OBJECT_ANIMOBJECT_H

#include "common.h"
#include "object/animnode.h"
#include "bx/appman.h"

// A per-second rate as a per-timer-tick one (a global inline in the PSP build).
inline float ticks2secs(float ticks)
{
    return ticks / cAppMan::getAppMan()->getTimerHz();
}

// The saved state of an animated object node (PSP base class and names; the PS2 bools are 4 bytes).
class cAnimObjectNodeState {
public:
    /* 0x00 */ short AnimType;
    /* 0x04 */ bool AnimActive;
    /* 0x08 */ bool AnimComplete;
    /* 0x0C */ int Delay;
    /* 0x10 */ float AnimSpeed;
    /* 0x14 */ float FromTime;
    /* 0x18 */ float ToTime;
};

// What a script asks for to animate an object (PSP layout). Times are in frames at 30 a second.
struct tMakeAnimObjectData {
    /* 0x00 */ tResourceID InstId;
    /* 0x04 */ int Type;
    /* 0x08 */ int Dir;
    /* 0x0C */ float FromTime; // negative: the animation's start
    /* 0x10 */ float ToTime;   // negative: the model's animation length
    /* 0x14 */ float Speed;
    /* 0x18 */ float SpeedRange; // non-zero: a random speed
    /* 0x1C */ float StartTime;  // negative: FromTime
    /* 0x20 */ int RandomStart;
    /* 0x24 */ int ForceVisible;
};

// An animated node driven by an object animation. Only what decompiled code uses is declared.
class cAnimObjectNode : public cAnimObjectNodeState, public cAnimNode {
public:
    cAnimObjectNode(int id, tObjNodeType type, tInstanceRecord* instance, const tMakeAnimObjectData* data);
    cAnimObjectNode(const int id, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void* getNodeState();
    virtual int getAnimDir() const;
    // 0 once the animation is complete. A virtual in retail (slot 53); the slots before it aren't declared yet.
    float getAnimSpeed();
    virtual void expire(const bool runScript);
    virtual bool isComplete();
    virtual bool updateNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float value);
    void updateCycle();
    void updateOscillate();
    void updateOnce();
};

#endif /* OBJECT_ANIMOBJECT_H */
