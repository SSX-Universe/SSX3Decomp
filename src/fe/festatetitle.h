#ifndef FE_FESTATETITLE_H
#define FE_FESTATETITLE_H

#include "common.h"

class cUIMenu;
class cUIThing;
#include "ui/uistate.h"

// The title screen's front-end state. Only the methods decompiled so far are declared.
class cFEStateTitle : public cUIState {
public:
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

#endif /* FE_FESTATETITLE_H */
