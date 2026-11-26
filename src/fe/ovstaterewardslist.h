#ifndef FE_OVSTATEREWARDSLIST_H
#define FE_OVSTATEREWARDSLIST_H

#include "common.h"
#include "fe/ovstates.h"

// The in-game rewards list overlay. Only what decompiled code uses is declared.
class cOVStateRewardsList : public cOVState {
public:
    void onCreateScreen();
};

// The rewards list screen. Only what decompiled code uses is declared.
class cOVState_REWARDS : public cOVState {
public:
    virtual void onGainFocus(cUIState* previous);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    void updateMenu(int selection);
};

#endif /* FE_OVSTATEREWARDSLIST_H */
