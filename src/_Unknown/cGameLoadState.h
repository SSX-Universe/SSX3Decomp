#ifndef _UNKNOWN_CGAMELOADSTATE_H
#define _UNKNOWN_CGAMELOADSTATE_H

#include "common.h"
#include "ui/uistate.h"

// The quick-play event load screen. Only what decompiled code uses is declared (its base class isn't confirmed).
class cGameLoadState : public cUIState {
public:
    virtual void onWidgetCreate(cUIThing* widget);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_00246278(cUIThing* widget);
    void func_002464E8(cUIThing* widget);
};

#endif /* _UNKNOWN_CGAMELOADSTATE_H */
