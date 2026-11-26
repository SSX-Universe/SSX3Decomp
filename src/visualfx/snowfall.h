#ifndef VISUALFX_SNOWFALL_H
#define VISUALFX_SNOWFALL_H

#include "common.h"
#include "object/objnode.h"

class cBxReplayFrame;

// One box of falling snow. Only the members used by decompiled code are declared.
class cSnowBox {
public:
    ~cSnowBox();
    void resetWind();

    /* 0x00 */ char Unknown00[0x90];
    /* 0x90 */ float mCurrentTimeToWindChange;
    /* 0x94 */ float mTotalTimeToWindChange;
    /* 0x98 */ char Unknown98[0x18];
    /* 0xB0 */ bool mResetWind;
};

class cSnowFall : public cObjNode {
public:
    virtual ~cSnowFall();
    void writeToReplayFrame(cBxReplayFrame *);
    void readFromReplayFrame(cBxReplayFrame *);

    /* 0x10 */ cSnowBox* mSnowBoxes[12]; // PSP 0xC
};

#endif /* VISUALFX_SNOWFALL_H */
