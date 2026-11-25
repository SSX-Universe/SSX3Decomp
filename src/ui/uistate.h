#ifndef UI_UISTATE_H
#define UI_UISTATE_H

#include "common.h"

class cUIInput;
class cUIListBox;
class cUIPair;
class cUIMenu;
class cUIScreen;
class cUIThing;
class cUIEngine;

class cUIState {
public:
    bool onGainTransition(bool);
    bool onInputBegin(cUIInput *);
    bool onLoseTransition();
    bool onScreenEvent(cUIScreen *, unsigned int);
    int onWidgetMenu(cUIMenu *, unsigned int, unsigned int);
    int onWidgetPair(cUIPair *, unsigned int);
    int onWidgetListBox(cUIListBox *, unsigned int);
    void* getData(int);
    int handleEvent(int, void *);
    void onInputAlways(cUIInput *);
    void onLoseFocus(cUIState *);
    void onPopupEvent(cUIState *, unsigned int);
    void onPreRender2D();
    void onWidgetCreate(cUIThing *);
    void onWidgetEvent(cUIThing *, unsigned int);

    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ cUIEngine* mpEngine;
};

#endif /* UI_UISTATE_H */
