#ifndef VISUALFX_SNOWFALL_H
#define VISUALFX_SNOWFALL_H

#include "common.h"
#include "object/objnode.h"
#include "vector.h"

class cBxReplayFrame;

// One box of falling snow. Only the members used by decompiled code are declared.
class cSnowBox {
public:
    ~cSnowBox();
    void resetWind();
    void updateForCameraPosition(const t4Vector& cameraPos);

    /* 0x00 */ char Unknown00[0x0C];
    /* 0x0C */ float mBoxScale;
    /* 0x10 */ char Unknown10[0x10];
    /* 0x20 */ t4Vector mOffset;
    /* 0x30 */ char Unknown30[0x60];
    /* 0x90 */ float mCurrentTimeToWindChange;
    /* 0x94 */ float mTotalTimeToWindChange;
    /* 0x98 */ char Unknown98[0x18];
    /* 0xB0 */ bool mResetWind;
};

class cSnowFall : public cObjNode {
public:
    cSnowFall(const int id);
    virtual ~cSnowFall();
    void writeToReplayFrame(cBxReplayFrame *);
    void readFromReplayFrame(cBxReplayFrame *);

    /* 0x10 */ cSnowBox* mSnowBoxes[12]; // PSP 0xC
    /* 0x40 */ char Unknown40[0x20]; // size 0x60 (cGame::load allocates it)
};

#endif /* VISUALFX_SNOWFALL_H */
