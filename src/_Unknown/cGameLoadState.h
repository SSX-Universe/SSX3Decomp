#ifndef _UNKNOWN_CGAMELOADSTATE_H
#define _UNKNOWN_CGAMELOADSTATE_H

#include "common.h"
#include "ui/uistate.h"

// The quick-play event load screen. Only what decompiled code uses is declared (its base class isn't confirmed).
class cGameLoadScreen;

class cGameLoadState : public cUIState {
public:
    cGameLoadState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cGameLoadScreen::load
    virtual void onWidgetCreate(cUIThing* widget);
    // Unnamed (see docs/unnamed_symbols.md).
    void widgetCreateQP(cUIThing* widget);
    void func_002464E8(cUIThing* widget);

    /* 0x48 */ cGameLoadScreen* mpParentModule; // size 0x4C
};

#endif /* _UNKNOWN_CGAMELOADSTATE_H */
