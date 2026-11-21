#ifndef UI_UISTATE_H
#define UI_UISTATE_H

#include "common.h"

class cUIInput;
class cUIThing;

class cUIState {
public:
    void onInputAlways(cUIInput *);
    void onLoseFocus(cUIState *);
    void onPopupEvent(cUIState *, unsigned int);
    void onPreRender2D();
    void onWidgetCreate(cUIThing *);
    void onWidgetEvent(cUIThing *, unsigned int);
};

#endif /* UI_UISTATE_H */
