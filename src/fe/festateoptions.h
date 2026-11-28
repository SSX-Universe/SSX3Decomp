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
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    /* 0x48 */ char mCurrentCtrl; // PSP name (it hides cUIState's)
};

// The sound options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsSound : public cUIState {
public:
    virtual void onCreateScreen();
    void updateWidget();
};

// 1 when the on-game group of the options is shown (unnamed; see docs/unnamed_symbols.md).
extern int D_004A1A70;

// The options screen (retail vtable D_0046C7C0). Only the members used by decompiled code are declared.
class cFEStateOptions : public cFEState {
public:
    virtual void onCreateScreen();

    /* 0x48 */ bool mbToSaveOptionScreen;
    /* 0x4C */ bool mbLetFrameGo;
};

#endif /* FE_FESTATEOPTIONS_H */
