#ifndef FE_FESTATEBONUSMATERIAL_H
#define FE_FESTATEBONUSMATERIAL_H
#pragma interface

#include "fe/festate.h"

// Only the parts used by decompiled code are declared.
class cFEStateBonusMaterial : public cFEState {
public:
    cFEStateBonusMaterial() {} // never called; only #pragma implementation emits it
    cFEStateBonusMaterial(cUIEngine* engine);
    virtual ~cFEStateBonusMaterial();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
};


// Out-of-line copies in inline/festatebonusmaterial_1DE750 (#pragma implementation).

inline cFEStateBonusMaterial::~cFEStateBonusMaterial()
{
}

#endif /* FE_FESTATEBONUSMATERIAL_H */
