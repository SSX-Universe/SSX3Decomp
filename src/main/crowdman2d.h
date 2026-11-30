#ifndef MAIN_CROWDMAN2D_H
#define MAIN_CROWDMAN2D_H

#include "common.h"
#include "vector.h"
#include "wscript/wscriptman.h"

class cReplayFramePtr;
class cSSXAudio;
struct tUnknownCrowdAnim2D;

// The crowd intensity of one view (sound/crowdsys, unnamed); the 2D crowd manager takes its size as the level.
int func_002A77C8(cSSXAudio* audio, int view);

// The ID of one crowd instance, invalid when the slot is free (no source name).
struct tUnknownCrowd2DSlot {
    tUnknownCrowd2DSlot() { Id.m_ID = 0xFFFFFFFF; }

    /* 0x0 */ tResourceID Id;
};

// The part of a crowd instance that camera flashes appear in: a point and two edges of its quad, and the
// time until its next flash (no source name). Size 0x40.
struct tUnknownCrowd2DArea {
    /* 0x00 */ t4Vector Center;
    /* 0x10 */ t4Vector AxisX;
    /* 0x20 */ t4Vector AxisY;
    /* 0x30 */ int Timer;
};

// A camera flash (no source name). Size 0x20.
struct tUnknownCrowd2DFlash {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ int Life;
};

// The 2D crowd manager. The name is from the July 17 prototype's "!TheCrowdMan2d" assert and
// getCrowdMan2d__C5cGame; its methods are unnamed (see docs/unnamed_symbols.md). Size 0x2720.
class cCrowdMan2d {
public:
    cCrowdMan2d();
    ~cCrowdMan2d();

    void func_002292E0();                                  // resets the timers and flashes
    void func_00229398();                                  // removes all instances
    void func_00229408(unsigned int section);              // removes the instances of a world section
    void func_00229498();                                  // restarts
    void func_002294C8();                                  // advances the animation and the flashes
    void func_00229530();                                  // makes new flashes
    void func_00229738(const t4Vector& position, int life); // adds a flash
    void func_00229788(tResourceID id);                    // adds an instance
    void func_002297D8(tResourceID id);                    // removes an instance
    void func_00229820(tResourceID id, int mesh, int context); // gives a mesh context the crowd material
    void func_00229910(int slot, tResourceID id);          // puts an instance in a slot
    void func_00229B90(int slot);                          // frees a slot
    void func_00229E20(cReplayFramePtr* data);             // saves to a replay frame
    void func_00229E58(cReplayFramePtr* data);             // restores from a replay frame

    /* 0x0000 */ void* mRender; // the 2D crowd renderer (visualfx/crowdrender2d)
    /* 0x0004 */ tUnknownCrowdAnim2D* mAnim;
    /* 0x0008 */ tUnknownCrowd2DSlot mSlots[128];
    /* 0x0210 */ tUnknownCrowd2DArea mAreas[128];
    /* 0x2210 */ int mLevel;
    /* 0x2214 */ int mNextFlash;
    /* 0x2220 */ tUnknownCrowd2DFlash mFlashes[40];
};

extern cCrowdMan2d* TheCrowdMan2d;

#endif /* MAIN_CROWDMAN2D_H */
