#ifndef BE_BEINTECON_H
#define BE_BEINTECON_H

#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// Back-end interface to the riders' money. Only the members decompiled so far are declared.
class cBEEconInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();
    cBEEconInterface() : cBEInterface(kNoInit) {}
    static cBEEconInterface* getThis();

    static cBEEconInterface* instance;
    int func_00150960(int aiIndex); // see docs/unnamed_symbols.md
    unsigned int getTotalMoneyEarned(int rider) const;
    int getMoney(int profile, eBECharacters character) const;
    int reduceMoney(int profile, eBECharacters character, unsigned int amount);
    int getCollectableCash(eBEPeakID peak) const;
    int getMissionCash(int level) const;
    unsigned int getTotalMoneyEarned(int profile, eBECharacters character) const;
};

#endif /* BE_BEINTECON_H */
