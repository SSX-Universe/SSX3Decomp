//Known file in project
#ifndef FE_FESTATELOAD_H
#define FE_FESTATELOAD_H

#include "common.h"
#include "ui/uistate.h"

// The front end loading screen state (the class is not in the PSP build). Only what decompiled code uses is
// declared.
class cFELoadScreen;

class cFELoadState : public cUIState {
public:
    cFELoadState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cFELoadScreen::load
    virtual ~cFELoadState();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* thing);
    void InitwidgetMultiP(int player); // descriptive name
    void widgetCreateQP(cUIThing* thing); // descriptive name; used outside multiplayer

    /* 0x48 */ cFELoadScreen* mpParentModule; // size 0x4C
};

#endif /* FE_FESTATELOAD_H */
