#ifndef FE_OVSTATEPAUSE_H
#define FE_OVSTATEPAUSE_H

#include "common.h"

#include "_Unknown/cOVTemplate_PauseMenu.h"

// The pause menus. Each one fills in its option list and menu type, then runs the template's setup.
class cOVState_PAUSE_COMPETE : public cOVTemplate_PauseMenu {
public:
    void onCreateScreen();
};

class cOVState_PAUSE_BIGCHAL : public cOVTemplate_PauseMenu {
public:
    void onCreateScreen();
};

class cOVState_PAUSE_FREERIDE : public cOVTemplate_PauseMenu {
public:
    void onCreateScreen();
};

class cOVState_PAUSE_SPOKE : public cOVTemplate_PauseMenu {
public:
    void onCreateScreen();
};

class cOVState_PAUSE_ONLINE : public cOVTemplate_PauseMenu {
public:
    void onCreateScreen();
};

class cUIPair;
class cUIListBox;

class cOVState_PAUSE_OPTIONS : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_OPTIONS();
    virtual void onUpdate();
    void onPreRender2D();
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    int onWidgetPair(cUIPair* pair, unsigned int event);
    int onWidgetListBox(cUIListBox* listBox, unsigned int event);
};

class cOVState_PAUSE_ONLINE_ERROR : public cOVTemplate_PauseMenu {
public:
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onMenuGainFocus(cUIGroup* group);
    void doContinueCancel(cUIThing* widget, unsigned int event);
    void setContinueHighLight(bool highlight);
    void setCancelHighLight(bool highlight);
    void setContinueOptionVisible(bool visible);
    bool onGainTransition(bool bFirstTime);
};

class cOVState_PAUSE_QUICKPLAY : public cOVTemplate_PauseMenu {
public:
    void onCreateScreen();
};


// Greys out a text widget (the body is still asm).
void DisableTextWidget(cUIThing* widget);

#endif /* FE_OVSTATEPAUSE_H */
