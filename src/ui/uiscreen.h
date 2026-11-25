#ifndef UI_UISCREEN_H
#define UI_UISCREEN_H

#include "common.h"
#include "ui/uithread.h"

#include "ui/uistate.h"

// The keyframe block of a UI screen: a count, then that many variable-size frames.
struct tUIKeyframeBlock {
    /* 0x0 */ unsigned int mNumFrames;
};

// One keyframe's header; mByteSize is the size of the whole frame record.
struct tUIFrameHeader {
    /* 0x0 */ unsigned int mHashID;
    /* 0x4 */ unsigned int mByteSize;
    /* 0x8 */ unsigned short mFrameNumber;
    /* 0xA */ unsigned short mNumKCP;
};

// A loaded UI screen. Only the members used by decompiled code are declared.
class cUIScreen {
public:
    unsigned short getFrameByLabel(unsigned int hashname);
    cUIEngine* getEngine() { return mpState->getEngine(); }
    cUIThread* getPrimaryThread();
    void playFrame(unsigned short frame, cUIThread::tType type);
    void jumpToFrame(unsigned short frame);

    /* 0x00 */ char Unknown00[0x34];
    /* 0x34 */ tUIKeyframeBlock* mpKeyframeBlock;
    /* 0x38 */ char Unknown38[0x98];
    /* 0xD0 */ cUIState* mpState; // 0xE0 in the PSP build
};

#endif /* UI_UISCREEN_H */
