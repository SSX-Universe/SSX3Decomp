#ifndef FE_FESTATEBONUSMATERIAL_H
#define FE_FESTATEBONUSMATERIAL_H

#include "fe/festate.h"

// Only the parts used by decompiled code are declared.
class cFEStateBonusMaterial : public cFEState {
public:
    cFEStateBonusMaterial(cUIEngine* engine);
    virtual ~cFEStateBonusMaterial();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
};

#endif /* FE_FESTATEBONUSMATERIAL_H */
