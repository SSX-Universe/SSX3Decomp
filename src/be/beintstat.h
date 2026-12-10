#ifndef BE_BEINTSTAT_H
#define BE_BEINTSTAT_H

#pragma interface
#include "common.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// The back end's statistics interface. Size 0x10. Only what decompiled code uses is declared.
class cBEStatInterface : public cBEInterface {
public:
    // PSP names.
    float getAccelerationAttrib(int rider, int unknown) const;
    float getStrikingAttrib(int rider, int unknown) const;
    float getLandingAttrib(int rider, int level) const;
    float getBalanceAttrib(int rider, int level) const;
    float getRecoveryAttrib(int rider, int level) const;
    char getStatFromProfile(int profile, int stat);
    float getSpeedAttrib(int rider, int unknown) const;
    bool shouldCelebrateTrick(int rider, int trick) const;
    int getStatLevel(int rider) const;
    void setStatLevel(int rider, int level);
    void setSpeed(int rider, int value);
    void setAccel(int rider, int value);
    void setTrick(int rider, int value);
    void setEdging(int rider, int value);
    int getSpin(int rider) const;
    void setSpin(int rider, int value);
    int getToughness(int rider) const;
    void setToughness(int rider, int value);
    int getStability(int rider) const;
    void setStability(int rider, int value);
    float getTrickAttrib(int rider, int level) const;
    // The Attrib getters return a level (the rider's own when level is 0) as a fraction of the character's best.
    float getBrakingAttrib(int rider, int level) const;
    float getEdgingAttrib(int rider, int level) const;
    float getCollisionAttrib(int rider, int level) const; // from the toughness level
    float getSpinAttrib(int rider, int level) const;
    cBEStatInterface() : cBEInterface(kNoInit) {} // PSP name
    virtual void submit();
    virtual void discard();

    static cBEStatInterface* getThis();

    int getSpeed(int rider) const;
    int getAccel(int rider) const;
    int getTrick(int rider) const;
    int getEdging(int rider) const;

    static cBEStatInterface* instance;
    static tBEStatDB currentStat[3][10]; // [profile][character] on the PS2 (currentStat[4] in the PSP build)
    static void purgeInterface();
    static void setStatActive(bool value);
    tBEStatDefault getStatDefault(int character) const; // descriptive name
    tBEStatDefault getRiderStatDefault(int rider) const; // descriptive name
    void setHumanSpeed(int profile, int value, int character);
    int getHumanSpeed(int profile, int character) const;
    void setHumanAccel(int profile, int value, int character);
    int getHumanAccel(int profile, int character) const;
    void setHumanTrick(int profile, int value, int character);
    int getHumanTrick(int profile, int character) const;
    void setHumanEdging(int profile, int value, int character);
    int getHumanEdging(int profile, int character) const;
    void setHumanSpin(int profile, int value, int character);
    int getHumanSpin(int profile, int character) const;
    void setHumanToughness(int profile, int value, int character);
    int getHumanToughness(int profile, int character) const;
    void setHumanStability(int profile, int value, int character);
    int getHumanStability(int profile, int character) const;
};


// Out-of-line copies in inline/beintstat_15C678 (#pragma implementation).

inline void cBEStatInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBEStatInterface::setStatActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTSTAT_H */
