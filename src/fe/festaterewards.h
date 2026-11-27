#ifndef FE_FESTATEREWARDS_H
#define FE_FESTATEREWARDS_H

#include "common.h"
#include "ui/uistate.h"

class cUIText;

// The peak room screen of the rewards menus. The PSP build derives it from cFEState; only what decompiled
// code uses is declared.
class cFEStatePeakRoom : public cUIState {
public:
    virtual void onCreateScreen();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D3EC8(int trophy);

    /* 0x048 */ char Unknown048[0x88];
    /* 0x0D0 */ cUIText* mpHelpText;
    /* 0x0D4 */ char Unknown0D4[0x8];
    /* 0x0DC */ int mCharID;
    /* 0x0E0 */ int mPeakNum;
};

// The mountain room screen (peak passes), derived from cFEState in the PSP build.
class cFEStateMountainRoom : public cUIState {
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

// One reward icon (PSP layout). Size 0xC.
struct tIconInfo {
    /* 0x0 */ char mName[5];
    /* 0x8 */ int mID;
};

// The base of the reward gallery screens. Only what decompiled code uses is declared.
class cFEStateRewardGalleryBase : public cUIState {
public:
    virtual void onCreateScreen();
    // Unnamed; see docs/unnamed_symbols.md.
    void func_001D0180();
    void func_001CFE60();

    /* 0x048 */ int mLoadingState;
    /* 0x04C */ char Unknown04C[0x2C];
    /* 0x078 */ int mNumIcons;
    /* 0x07C */ tIconInfo mIcons[180];
};

#endif /* FE_FESTATEREWARDS_H */
