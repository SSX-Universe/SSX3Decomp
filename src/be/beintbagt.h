#ifndef BE_BEINTBAGT_H
#define BE_BEINTBAGT_H

#pragma interface
#include "common.h"
#include "be/belibrary.h"
#include "be/beintplayer.h"
#include "ai/ridermetrix.h"
#include "ai/rideranim.h"

// One variant of a grab's uber tricks.
struct tBEUber {
    /* 0x0 */ unsigned short Anim;      // a tAIAnimID
    /* 0x2 */ unsigned short CycleAnim; // a tAIAnimID
    /* 0x4 */ unsigned short Name;      // an eTrickNameGrab
    /* 0x6 */ unsigned short Cost;      // the price shown on the uber trick screen
};

// One entry per grab slot (PSP names and layout; seven in the PSP build, which has a second table for the other
// stance).
struct tBEGrabDB {
    /* 0x00 */ unsigned short grabAnim; // a tAIAnimID
    /* 0x02 */ unsigned short grabCycleAnim;
    /* 0x04 */ unsigned short grabID; // the grab's eTrickNameGrab (getGrabName)
    /* 0x06 */ unsigned short tweakAnim; // a tAIAnimID
    /* 0x08 */ unsigned short tweakCycleAnim;
    /* 0x0A */ unsigned short tweakID; // getTweakName
    /* 0x0C */ unsigned short numUbers;
    /* 0x0E */ unsigned short Unknown0E;
    /* 0x10 */ tBEUber* ubers;
};
// The grab table (name from a July 17 assert, "kGrabDB[i].numUbers < 8 * sizeof(ubers[i].canBuyMask)").
extern const tBEGrabDB kGrabDB[];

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
    tAIAnimID getUberAnim(int isBoard, int iInput, bool var) const;
    tAIAnimID getUberCycleAnim(int isBoard, int iInput, bool var) const;
    eTrickNameGrab getUberName(int isBoard, int iInput, bool var) const;
    // The variant the rider's career picked for the grab's first or second uber, or -1 if it has none.
    int chooseUberVar(int rider, int grab, bool secondUber) const;
    int setSecondUber(int rider, int grab, int variant); // sets the second uber's variant; returns 1
    int clearUberVariantNew(int rider, int grab, int variant);  // clears the variant's canBuyMask bit; returns 1
    int isUberVariantNew(int rider, int grab, int variant) const; // the variant's canBuyMask bit
    int isUberVariantAvailable(int rider, int grab, int variant) const; // the variant's canSelectMask bit
    // The grab's uber variant table; *count gets its length.
    tBEUber* getUberVariants(int rider, int grab, int* count) const;
    int getGrabPoints(eTrickNameGrab grabEnum) const;
    int getGrabPointsPerSec(eTrickNameGrab grabEnum) const;

    static cBEBAGTInterface* instance;
    static void purgeInterface();
    static void setBAGTActive(bool value);
    int getGrabCycleAnim(int aiIndex, int grab) const;
    int getGrabName(int aiIndex, int grab) const;
    int getTweakCycleAnim(int aiIndex, int grab) const;
    int getTweakName(int aiIndex, int grab) const;
};

// Sets up a character's default uber variant choices (unnamed).
void initDefaultUberVariants(int charID, tBEBAGTData* data);


// Out-of-line copies in inline/beintbagt_15C6E8 (#pragma implementation).

inline void cBEBAGTInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBEBAGTInterface::setBAGTActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTBAGT_H */
