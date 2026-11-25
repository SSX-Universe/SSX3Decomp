#ifndef BE_BEINTECON_H
#define BE_BEINTECON_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// Back-end interface to the riders' money. Only the members decompiled so far are declared.
class cBEEconInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();
    static cBEEconInterface* getThis();

    static cBEEconInterface* instance;
    unsigned int getTotalMoneyEarned(int rider) const;
};

#endif /* BE_BEINTECON_H */
