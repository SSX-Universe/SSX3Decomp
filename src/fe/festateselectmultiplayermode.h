#ifndef FE_FESTATESELECTMULTIPLAYERMODE_H
#define FE_FESTATESELECTMULTIPLAYERMODE_H

#include "common.h"
#include "fe/festate.h"

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cFEStateSelectMultiplayerMode : public cFEState {
public:
    virtual ~cFEStateSelectMultiplayerMode();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
};

#endif /* FE_FESTATESELECTMULTIPLAYERMODE_H */
