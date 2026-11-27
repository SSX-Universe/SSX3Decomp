#ifndef FE_FESTATECREDITS_H
#define FE_FESTATECREDITS_H

#include "common.h"
#include "fe/festate.h"

class cUIIcon;
class cUITextScroll;

// The credits screen. PSP names; only the members used by decompiled code are declared.
class cFEStateCredits : public cFEState {
public:
    virtual void onCreateScreen();

    /* 0x48 */ cUIThing* mpWidget;
    /* 0x4C */ float mYpos;
    /* 0x50 */ float mDeltaY;
    /* 0x54 */ int mMaxLines;
    /* 0x58 */ cUIIcon* mpDolbyIcon;
};

#endif /* FE_FESTATECREDITS_H */
