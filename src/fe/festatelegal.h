#ifndef FE_FESTATELEGAL_H
#define FE_FESTATELEGAL_H

#include "common.h"
#include "fe/festate.h"

// The legal screen (PSP names). Only the members used by decompiled code are declared.
class cFEStateLegal : public cFEState {
public:
    cFEStateLegal(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateLegal();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual void onUpdate();

    /* 0x48 */ int mDisplayTicks;
};

#endif /* FE_FESTATELEGAL_H */
