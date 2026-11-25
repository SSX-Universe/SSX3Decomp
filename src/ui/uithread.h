#ifndef UI_UITHREAD_H
#define UI_UITHREAD_H

#include "common.h"
#include "ui/uithing.h"

// An animation thread of a UI screen. Size 0x14, same layout as the PSP build.
class cUIThread : public cListNode {
public:
    enum tType {
        kTHREAD_PRIMARY = 0,
        kTHREAD_NORMAL = 1,
    };

    void deleteThread();
    bool isPrimary() const { return mIsPrimary; }
    bool isActive() const { return mIsActive; }
    unsigned short getCurrentFrameNumber() const { return mCurrentFrameNumber; }
    unsigned short getLastFrameNumber() const { return mLastFrameNumber; }

    /* 0x0C */ unsigned short mCurrentFrameNumber;
    /* 0x0E */ unsigned short mLastFrameNumber;
    /* 0x10 */ unsigned short mStopFrameNumber;
    /* 0x12 */ signed char mFrameIncrement;
    /* 0x13 */ unsigned char mIsActive : 1;
    /* 0x13 */ unsigned char mIsPrimary : 1;
};

#endif /* UI_UITHREAD_H */
