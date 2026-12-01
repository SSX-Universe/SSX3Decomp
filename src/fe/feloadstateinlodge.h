#ifndef FE_FELOADSTATEINLODGE_H
#define FE_FELOADSTATEINLODGE_H

#include "common.h"
#include "ui/uistate.h"

// The loading screen shown in the lodge (PSP name). Only what decompiled code uses is declared.
class cFELoadStateInLodge : public cUIState {
public:
    cFELoadStateInLodge(cUIEngine* engine) : cUIState(engine) {} // allocated by cFELoadScreen::load; size 0x48
    virtual void onCreateScreen();
};

#endif /* FE_FELOADSTATEINLODGE_H */
