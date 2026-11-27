#ifndef FE_FESTATEOPTIONS_H
#define FE_FESTATEOPTIONS_H

#include "common.h"
#include "ui/uistate.h"
#include "fe/festate.h"

// The save and load options screen. The PSP build derives it from cFEState; only what decompiled code uses
// is declared.
class cFEStateOptionsSaveLoad : public cUIState {
public:
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
};

// The options screen (retail vtable D_0046C7C0). Only the members used by decompiled code are declared.
class cFEStateOptions : public cFEState {
public:
    virtual void onCreateScreen();

    /* 0x48 */ bool mbToSaveOptionScreen;
    /* 0x4C */ bool mbLetFrameGo;
};

#endif /* FE_FESTATEOPTIONS_H */
