#ifndef BE_BEINTBAGT_H
#define BE_BEINTBAGT_H

#include "common.h"
#include "be/beintplayer.h"
#include "ai/ridermetrix.h"
#include "ai/rideranim.h"

// Back-end interface to the BAGT trick tables. Only the members decompiled so far are declared.
class cBEBAGTInterface : public cBEInterface {
public:
    cBEBAGTInterface() : cBEInterface(kNoInit) {}
    virtual void submit();
    virtual void discard();
    static cBEBAGTInterface* getThis();
    tAIAnimID getGrabAnim(int aiIndex, int grab) const;
    // 0x1B6 means the grab has no tweak, or no uber.
    tAIAnimID getTweakAnim(int aiIndex, int grab) const;
    tAIAnimID getUberAnim(int aiIndex, int grab, bool secondUber) const;
    int getGrabPoints(eTrickNameGrab grab) const;
    int getGrabPointsPerSec(eTrickNameGrab grab) const;

    static cBEBAGTInterface* instance;
    static void purgeInterface();
    static void setBAGTActive(bool value);
};

#endif /* BE_BEINTBAGT_H */
