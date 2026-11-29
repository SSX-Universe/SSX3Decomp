//Known file in project
#ifndef FE_FESTATELOAD_H
#define FE_FESTATELOAD_H

#include "common.h"
#include "ui/uistate.h"

// The front end loading screen state (the class is not in the PSP build). Only what decompiled code uses is
// declared.
class cFELoadState : public cUIState {
public:
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* thing);
    void InitwidgetMultiP(int player); // descriptive name
    void widgetCreateQP(cUIThing* thing); // descriptive name; used outside multiplayer
};

#endif /* FE_FESTATELOAD_H */
