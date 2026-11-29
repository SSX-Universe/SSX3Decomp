#ifndef BE_BEINTBAGT_H
#define BE_BEINTBAGT_H

#include "common.h"
#include "be/beintplayer.h"
#include "ai/ridermetrix.h"
#include "ai/rideranim.h"

// One entry per grab slot (seven in the PSP build, which has a second table for the other stance). Only the
// animations are known.
struct tUnknownGrabAnimEntry {
    /* 0x00 */ unsigned short Anim; // a tAIAnimID
    /* 0x02 */ unsigned short Unknown02;
    /* 0x04 */ unsigned short Unknown04;
    /* 0x06 */ unsigned short TweakAnim; // a tAIAnimID
    /* 0x08 */ unsigned short Unknown08;
    /* 0x0A */ unsigned short Unknown0A;
    /* 0x0C */ unsigned short Unknown0C;
    /* 0x0E */ unsigned short Unknown0E;
    /* 0x10 */ int Unknown10;
};
extern tUnknownGrabAnimEntry D_0045AEB8[];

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
    int func_001500F8(int aiIndex, int grab) const;
    int func_00150118(int aiIndex, int grab) const;
    int func_00150158(int aiIndex, int grab) const;
    int func_00150178(int aiIndex, int grab) const;
};

#endif /* BE_BEINTBAGT_H */
