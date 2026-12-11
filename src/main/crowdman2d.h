#ifndef MAIN_CROWDMAN2D_H
#define MAIN_CROWDMAN2D_H

#include "common.h"
#include "vector.h"
#include "wscript/wscriptman.h"

class cReplayFramePtr;
class cSSXAudio;
struct tUnknownCrowdAnim2D;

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

    void reset();                                  // resets the timers and flashes
    void removeAll();                                  // removes all instances
    void removeSection(unsigned int section);              // removes the instances of a world section
    void clear();                                  // restarts
    void update();                                  // advances the animation and the flashes
    void updateLevel();                                  // makes new flashes
    void addFlash(const t4Vector& position, int life); // adds a flash
    void add(tResourceID id);                    // adds an instance
    void remove(tResourceID id);                    // removes an instance
    void setCrowdMaterial(tResourceID id, int mesh, int context); // gives a mesh context the crowd material
    void setSlot(int slot, tResourceID id);          // puts an instance in a slot
    void clearSlot(int slot);                          // frees a slot
    void renderFlashes();                                  // draws the crowd (cGame::render)
    void writeToReplayFrame(cReplayFramePtr* data);             // saves to a replay frame
    void readFromReplayFrame(cReplayFramePtr* data);             // restores from a replay frame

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
