#ifndef BE_BEINTECON_H
#define BE_BEINTECON_H

#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// Back-end interface to the riders' money. Only the members decompiled so far are declared.
class cBEEconInterface : public cBEInterface {
public:
    unsigned int getTotalMoneyEarned(int rider) const;
    unsigned int getTotalMoneyEarned(int profile, eBECharacters character) const;
};

#endif /* BE_BEINTECON_H */
