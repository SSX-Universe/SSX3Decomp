#ifndef FE_FELOADSTATEINLODGE_H
#define FE_FELOADSTATEINLODGE_H

#include "common.h"
#include "ui/uistate.h"

// The loading screen shown in the lodge (PSP name). Only what decompiled code uses is declared.
class cFELoadStateInLodge : public cUIState {
public:
    cFELoadStateInLodge(cUIEngine* engine) : cUIState(engine) {} // allocated by cFELoadScreen::load; size 0x48
    virtual ~cFELoadStateInLodge();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* widget); // July 17 name (empty in retail)
};

#endif /* FE_FELOADSTATEINLODGE_H */
