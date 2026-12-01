#ifndef FE_FELOADHINTSTATE_H
#define FE_FELOADHINTSTATE_H

#include "ui/uistate.h"

class cFELoadScreen;

// The hints shown while the front end loads. Only the parts used by decompiled code are declared.
class cFELoadHintState : public cUIState {
public:
    cFELoadHintState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cFELoadScreen::load
    virtual void onCreateScreen();

    /* 0x48 */ cFELoadScreen* mpParentModule;
};

#endif /* FE_FELOADHINTSTATE_H */
