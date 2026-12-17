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
    float getAccelerationAttrib(int iRider, int overrideAttribLevel) const;
    float getStrikingAttrib(int iRider, int overrideAttribLevel) const;
    float getLandingAttrib(int iRider, int overrideAttribLevel) const;
    float getBalanceAttrib(int iRider, int overrideAttribLevel) const;
    float getRecoveryAttrib(int rider, int level) const;
    char getStatFromProfile(int profile, int stat);
    float getSpeedAttrib(int iRider, int overrideAttribLevel) const;
    bool shouldCelebrateTrick(int iRider, int iPoints) const;
    int getStatLevel(int iRider) const;
    void setStatLevel(int iRider, int iLevel);
    void setSpeed(int iRider, int var);
    void setAccel(int iRider, int var);
    void setTrick(int iRider, int var);
    void setEdging(int iRider, int var);
    int getSpin(int iRider) const;
    void setSpin(int iRider, int var);
    int getToughness(int iRider) const;
    void setToughness(int iRider, int var);
    int getStability(int iRider) const;
    void setStability(int iRider, int var);
    float getTrickAttrib(int iRider, int overrideAttribLevel) const;
    // The Attrib getters return a level (the rider's own when level is 0) as a fraction of the character's best.
    float getBrakingAttrib(int iRider, int overrideAttribLevel) const;
    float getEdgingAttrib(int iRider, int overrideAttribLevel) const;
    float getCollisionAttrib(int iRider, int overrideAttribLevel) const; // from the toughness level
    float getSpinAttrib(int iRider, int overrideAttribLevel) const;
    cBEStatInterface() : cBEInterface(kNoInit) {} // PSP name
    virtual void submit();
    virtual void discard();

    static cBEStatInterface* getThis();

    int getSpeed(int iRider) const;
    int getAccel(int iRider) const;
    int getTrick(int iRider) const;
    int getEdging(int iRider) const;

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
