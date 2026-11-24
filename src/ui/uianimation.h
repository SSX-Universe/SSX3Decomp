#ifndef UI_UIANIMATION_H
#define UI_UIANIMATION_H

#include "common.h"

// A UI keyframe animation. Only the members decompiled so far are declared.
class cUIThing;

class cUIAnimation {
public:
    void start(unsigned char status, unsigned short frame);
    void updateThing(cUIThing* pThing, unsigned char playback, unsigned short FrameNum);
    void updateFrame(unsigned char playback);
};

class tUIAnimChannel;

class cUIAnimationChannel {
public:
    /* 0x000 */ tUIAnimChannel* mpAnimChan;
    
    void setAnimChanData(tUIAnimChannel* pAnimChan);
};

#endif /* UI_UIANIMATION_H */
