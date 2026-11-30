#ifndef BE_BEINTECON_H
#define BE_BEINTECON_H

#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// Back-end interface to the riders' money. Only the members decompiled so far are declared.
class cBEEconInterface : public cBEInterface {
public:
    int func_00150E50(int level); // see docs/unnamed_symbols.md
    // Sets, adds to and adds to the current rider's money (players 0 and 1 only).
    int func_00151040(int medal, int location, int gameEvent); // the cash for a medal, by its use
    void func_00150A58(int profile, int character, int money);
    int func_00150A90(int profile, int character, int amount);
    int func_00150AE0(int rider, int amount);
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

#endif /* BE_BEINTECON_H */
