#ifndef FE_OVSTATEREWARDSLIST_H
#define FE_OVSTATEREWARDSLIST_H

#include "common.h"
#include "fe/ovstates.h"

// The in-game rewards list overlay. Only what decompiled code uses is declared.
class cOVStateRewardsList : public cOVState {
public:
    void onCreateScreen();
};

#endif /* FE_OVSTATEREWARDSLIST_H */
