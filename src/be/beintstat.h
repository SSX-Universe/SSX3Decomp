#ifndef BE_BEINTSTAT_H
#define BE_BEINTSTAT_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// One rider set of attribute levels (PSP layout). Size 0x7.
struct tBEStatDB {
    /* 0x0 */ signed char cSpeed;
    /* 0x1 */ signed char cAccel;
    /* 0x2 */ signed char cTrick;
    /* 0x3 */ signed char cEdging;
    /* 0x4 */ signed char cSpin;
    /* 0x5 */ signed char cToughness;
    /* 0x6 */ signed char cStability;
};

// The back end's statistics interface. Size 0x10. Only what decompiled code uses is declared.
class cBEStatInterface : public cBEInterface {
public:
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
    virtual void submit();
    virtual void discard();

    static cBEStatInterface* getThis();

    int getSpeed(int rider) const;
    int getAccel(int rider) const;
    int getTrick(int rider) const;
    int getEdging(int rider) const;

    static cBEStatInterface* instance;
    static tBEStatDB currentStat[2][10]; // [profile][character] on the PS2 (currentStat[4] in the PSP build)
};

#endif /* BE_BEINTSTAT_H */
