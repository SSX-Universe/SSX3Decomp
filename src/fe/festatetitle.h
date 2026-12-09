#ifndef FE_FESTATETITLE_H
#define FE_FESTATETITLE_H
#pragma interface

#include "common.h"

class cUIMenu;
class cUIThing;
#include "fe/festate.h"

// The title screen's front-end state. Only the methods decompiled so far are declared.
class cFEStateTitle : public cFEState {
public:
    cFEStateTitle() {} // never called; only #pragma implementation emits it
    cFEStateTitle(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual ~cFEStateTitle();
    void onWidgetCreate(cUIThing* thing);
    void onPopupEvent(cUIState *, unsigned int);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    /* 0x48 */ int mNumTicksIdle;
};


// Out-of-line copies in inline/festatetitle_1DE690 (#pragma implementation).

inline cFEStateTitle::~cFEStateTitle()
{
}

#endif /* FE_FESTATETITLE_H */
