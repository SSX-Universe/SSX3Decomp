#ifndef FE_FESTATESELECTMULTIPLAYERMODE_H
#define FE_FESTATESELECTMULTIPLAYERMODE_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cFEStateSelectMultiplayerMode : public cFEState {
public:
    cFEStateSelectMultiplayerMode() {} // never called; only #pragma implementation emits it
    cFEStateSelectMultiplayerMode(cUIEngine* engine);
    virtual ~cFEStateSelectMultiplayerMode();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
};


// Out-of-line copies in inline/festateselectmultiplayermode_1E07C0 (#pragma implementation).

inline cFEStateSelectMultiplayerMode::~cFEStateSelectMultiplayerMode()
{
}

#endif /* FE_FESTATESELECTMULTIPLAYERMODE_H */
