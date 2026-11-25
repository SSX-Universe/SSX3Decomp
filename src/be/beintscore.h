#ifndef BE_BEINTSCORE_H
#define BE_BEINTSCORE_H

#include "common.h"

class cReplayFramePtr;
struct tRiderStats;

// The back end's view of the current score. Virtual order from the retail vtable (D_0045ACA8).
// Only what decompiled code uses is declared.
class cBEScoreInterface {
public:
    cBEScoreInterface();
    virtual ~cBEScoreInterface();
    virtual void discard();
    static void processRiderStats(int iRider, const tRiderStats* riderStat);
    static void processRiderBest(int iRider, const tRiderStats* riderStat, int iEvent, int iLocation);
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);
    int getCurrentHighlightLevel(int highlight);

    /* 0x0 */ char Unknown0[0xC];
    // vtable pointer at 0xC
};

#endif /* BE_BEINTSCORE_H */
