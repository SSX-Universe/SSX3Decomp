#ifndef UI_UIANIMATION_H
#define UI_UIANIMATION_H

#include "common.h"

// A UI keyframe animation. Only the members decompiled so far are declared.
class cUIThing;

// The vtable pointer follows 0x10 bytes of members.
class cUIAnimation {
public:
    virtual ~cUIAnimation();
    void start(unsigned char status, unsigned short frame);
    void updateThing(cUIThing* pThing, unsigned char playback, unsigned short FrameNum);
    void updateFrame(unsigned char playback);

    /* 0x00 */ char Unknown00[0x10];
    // vtable pointer at 0x10
};

// A channel's data in the animation file. Only the members used by decompiled code are declared.
class tUIAnimChannel {
public:
    /* 0x0 */ char Unknown0[0x2];
    /* 0x2 */ unsigned short mType;
};

class cUIAnimationChannel {
public:
    unsigned short getAnimChanType() const;

    /* 0x000 */ tUIAnimChannel* mpAnimChan;
    
    void setAnimChanData(tUIAnimChannel* pAnimChan);
};

#endif /* UI_UIANIMATION_H */
