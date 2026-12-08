#ifndef FE_FESTATELEGAL_H
#define FE_FESTATELEGAL_H
#pragma interface

#include "common.h"
#include "ui/uistate.h"

// The legal screen (PSP names). Only the members used by decompiled code are declared.
class cFEStateLegal : public cUIState {
public:
    cFEStateLegal() : cUIState(0) {} // never called; only #pragma implementation emits it
    cFEStateLegal(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateLegal();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual void onUpdate();

    /* 0x48 */ int mDisplayTicks;
};

#endif /* FE_FESTATELEGAL_H */
