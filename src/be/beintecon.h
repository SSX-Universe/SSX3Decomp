#ifndef BE_BEINTECON_H
#define BE_BEINTECON_H

#pragma interface

#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// The price of each attribute level (no source name).
struct tUnknownAttributeCost {
    /* 0x0 */ int Level;
    /* 0x4 */ int Cost;
};

// What each medal is worth at a location, in hundreds (no source name). Size 0x14.
struct tUnknownMedalCash {
    /* 0x00 */ int Location;
    /* 0x04 */ int Cash[4];
};

extern tUnknownAttributeCost kAttributeCostTable[10];
extern tUnknownMedalCash kEventMedalCashTable[17];

// Back-end interface to the riders' money. Only the members decompiled so far are declared.
class cBEEconInterface : public cBEInterface {
public:
    bool getPeakPass(int profile, eBECharacters character, eBEPeakID peak, bool pass);
    bool buyAttribute(int profile, eBECharacters character, int attribute); // attribute: a tBEStatDB index
    int getAttribCost(int level);
    // Unnamed (devvy: getCostForNextIncrement): the price of the character's next level of the attribute, from the
    // table at (level + 1) / 5 (buyAttribute charges the entry below the level's own); 0 for a profile of 2 or more.
    int getCostForNextIncrement(int profile, eBECharacters character, unsigned int attribute);
    bool sellAttribute(int profile, eBECharacters character, int attribute);
    int getCashReward(int medal, int location, int gameEvent);
    // Sets, adds to and adds to the current rider's money (players 0 and 1 only).
    void setMoney(int profile, int character, int money);
    int addMoney(int profile, int character, int amount); // descriptive name
    int addMoney(int rider, int amount); // descriptive name
    virtual void submit();
    virtual void discard();
    cBEEconInterface() : cBEInterface(kNoInit) {}
    static cBEEconInterface* getThis();

    static cBEEconInterface* instance;
    int getMoney(int aiIndex) const;
    unsigned int getTotalMoneyEarned(int rider) const;
    int getMoney(int profile, eBECharacters character) const;
    int reduceMoney(int profile, eBECharacters character, unsigned int amount);
    int getCollectableCash(eBEPeakID peak) const;
    int getMissionCash(int level) const;
    unsigned int getTotalMoneyEarned(int profile, eBECharacters character) const;
};


// Out-of-line copies in inline/beintecon_15C7D0 (#pragma implementation).

inline void cBEEconInterface::submit() {}

inline void cBEEconInterface::discard() {}

#endif /* BE_BEINTECON_H */
