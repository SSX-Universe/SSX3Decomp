#ifndef FE_FESTATEREWARDS_H
#define FE_FESTATEREWARDS_H

#include "common.h"
#include "ui/uistate.h"

// The peak room screen of the rewards menus. The PSP build derives it from cFEState; only what decompiled
// code uses is declared.
class cFEStatePeakRoom : public cUIState {
public:
    virtual void onCreateScreen();
};

// The rewards room screen (class name from the July 17 prototype's sections).
class cFEStateRewardsRoom : public cUIState {
public:
    virtual void onCreateScreen();
};

// The trophy room screen of the rewards menus, derived from cFEState in the PSP build too.
class cFEStateTrophyRoom : public cUIState {
public:
    virtual void onCreateScreen();
};

// The screen that previews one unlocked reward. Only what decompiled code uses is declared.
class cFEStatePreviewReward : public cUIState {
public:
    virtual void onCreateScreen();
};

#endif /* FE_FESTATEREWARDS_H */
