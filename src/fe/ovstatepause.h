#ifndef FE_OVSTATEPAUSE_H
#define FE_OVSTATEPAUSE_H
#pragma interface

#include "common.h"

#include "_Unknown/cOVTemplate_PauseMenu.h"

// The pause menus. Each one fills in its option list and menu type, then runs the template's setup.
class cOVState_PAUSE_COMPETE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_COMPETE();
    cOVState_PAUSE_COMPETE() : cOVTemplate_PauseMenu(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_COMPETE(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_PauseMenu(engine, id) {}
    void onCreateScreen();
};

class cOVState_PAUSE_BIGCHAL : public cOVTemplate_PauseMenu {
public:
    cOVState_PAUSE_BIGCHAL() : cOVTemplate_PauseMenu(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_BIGCHAL(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_PauseMenu(engine, id) {}
    virtual ~cOVState_PAUSE_BIGCHAL();
    void onCreateScreen();
};

class cOVState_PAUSE_FREERIDE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_FREERIDE();
    cOVState_PAUSE_FREERIDE() : cOVTemplate_PauseMenu(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_FREERIDE(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_PauseMenu(engine, id) {}
    void onCreateScreen();
};

class cOVState_PAUSE_SPOKE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_SPOKE();
    cOVState_PAUSE_SPOKE() : cOVTemplate_PauseMenu(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_SPOKE(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_PauseMenu(engine, id) {}
    void onCreateScreen();
};

class cOVState_PAUSE_ONLINE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_ONLINE();
    cOVState_PAUSE_ONLINE() : cOVTemplate_PauseMenu(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_ONLINE(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_PauseMenu(engine, id) {}
    void onCreateScreen();
};

class cUIPair;
class cUIListBox;

class cOVState_PAUSE_OPTIONS : public cOVState {
public:
    cOVState_PAUSE_OPTIONS(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_PAUSE_OPTIONS();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onUpdate();
    void onPreRender2D();
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    int onWidgetPair(cUIPair* pair, unsigned int event);
    int onWidgetListBox(cUIListBox* listBox, unsigned int event);
};

// PSP layout: derives from cOVState directly (members 0xC further on in the PS2; PS2 bools are 4 bytes).
class cOVState_PAUSE_ONLINE_ERROR : public cOVState {
public:
    cOVState_PAUSE_ONLINE_ERROR() : cOVState(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_ONLINE_ERROR(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) { mbShouldDisplayAuxInfo = true; miStartPingTick = 0; }
    virtual ~cOVState_PAUSE_ONLINE_ERROR();
    virtual void onCreateScreen();
    void displayPingTimedOut();
    void displayPingReceived();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onUpdate();
    virtual void onMenuGainFocus(cUIGroup* group);
    void doContinueCancel(cUIThing* widget, unsigned int event);
    void setContinueHighLight(bool highlight);
    void setCancelHighLight(bool highlight);
    void setContinueOptionVisible(bool visible);
    void enableCancelButton(bool enable);
    bool onGainTransition(bool bFirstTime);

    /* 0x9C */ unsigned int miStartPingTick;
    /* 0xA0 */ bool mbShouldDisplayAuxInfo;
};

class cOVState_PAUSE_QUICKPLAY : public cOVTemplate_PauseMenu {
public:
    cOVState_PAUSE_QUICKPLAY() : cOVTemplate_PauseMenu(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_QUICKPLAY(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_PauseMenu(engine, id) {}
    virtual ~cOVState_PAUSE_QUICKPLAY();
    void onCreateScreen();
};


// Greys out a text widget (the body is still asm).
void DisableTextWidget(cUIThing* widget);


// Out-of-line copies in inline/ovstatepause_2215F0 (#pragma implementation).

inline cOVState_PAUSE_COMPETE::~cOVState_PAUSE_COMPETE()
{
}

inline cOVState_PAUSE_BIGCHAL::~cOVState_PAUSE_BIGCHAL()
{
}

inline cOVState_PAUSE_FREERIDE::~cOVState_PAUSE_FREERIDE()
{
}

inline cOVState_PAUSE_SPOKE::~cOVState_PAUSE_SPOKE()
{
}

inline cOVState_PAUSE_QUICKPLAY::~cOVState_PAUSE_QUICKPLAY()
{
}

inline cOVState_PAUSE_ONLINE::~cOVState_PAUSE_ONLINE()
{
}

inline cOVState_PAUSE_OPTIONS::~cOVState_PAUSE_OPTIONS()
{
}

inline cOVState_PAUSE_ONLINE_ERROR::~cOVState_PAUSE_ONLINE_ERROR()
{
}

inline void cOVState_PAUSE_ONLINE_ERROR::onMenuGainFocus(cUIGroup *) {}

#endif /* FE_OVSTATEPAUSE_H */
