#ifndef UI_UISTATE_H
#define UI_UISTATE_H

#include "common.h"
#include "ui/uithing.h"

class cUIGroup;
class cUIInput;
class cUIListBox;
class cUIPair;
class cUIMenu;
class cUIScreen;
class cUIThing;
class cUIEngine;

// A front-end state. Virtual order from the retail vtable: slots 2 and 3 are cListNode's traverseFlat and
// traverseRecurse. Only the members used by decompiled code are declared.
class cUIState : public cListNode {
public:
    cUIEngine* getEngine() { return mpEngine; }

    virtual ~cUIState();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState*);
    virtual bool onGainTransition(bool);
    virtual bool onInputBegin(cUIInput *);
    virtual void onInputAlways(cUIInput *);
    virtual bool onLoseTransition();
    virtual void onLoseFocus(cUIState *);
    virtual void onUpdate();
    virtual void onMenuGainFocus(cUIGroup*);
    virtual void onPreRender2D();
    virtual void onRender2D();
    virtual bool onScreenEvent(cUIScreen *, unsigned int);
    virtual void onPopupEvent(cUIState *, unsigned int);
    virtual void onWidgetCreate(cUIThing *);
    virtual void onWidgetEvent(cUIThing *, unsigned int);
    virtual int onWidgetMenu(cUIMenu *, unsigned int, unsigned int);
    virtual int onWidgetPair(cUIPair *, unsigned int);
    virtual int onWidgetListBox(cUIListBox *, unsigned int);
    virtual void* getData(int);
    virtual int handleEvent(int, void *);

    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ cUIEngine* mpEngine;
};

#endif /* UI_UISTATE_H */
