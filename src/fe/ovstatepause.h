#ifndef FE_OVSTATEPAUSE_H
#define FE_OVSTATEPAUSE_H
#pragma interface

#include "common.h"

#include "fe/ovtemplatepausemenu.h"

// The pause menus. Each one fills in its option list and menu type, then runs the template's setup.
class cOVState_PAUSE_COMPETE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_COMPETE();
    cOVState_PAUSE_COMPETE() : cOVTemplate_PauseMenu(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_COMPETE(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_PauseMenu(pEngine, id) {}
    void onCreateScreen();
};

class cOVState_PAUSE_BIGCHAL : public cOVTemplate_PauseMenu {
public:
    cOVState_PAUSE_BIGCHAL() : cOVTemplate_PauseMenu(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_BIGCHAL(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_PauseMenu(pEngine, id) {}
    virtual ~cOVState_PAUSE_BIGCHAL();
    void onCreateScreen();
};

class cOVState_PAUSE_FREERIDE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_FREERIDE();
    cOVState_PAUSE_FREERIDE() : cOVTemplate_PauseMenu(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_FREERIDE(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_PauseMenu(pEngine, id) {}
    void onCreateScreen();
};

class cOVState_PAUSE_SPOKE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_SPOKE();
    cOVState_PAUSE_SPOKE() : cOVTemplate_PauseMenu(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_SPOKE(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_PauseMenu(pEngine, id) {}
    void onCreateScreen();
};

class cOVState_PAUSE_ONLINE : public cOVTemplate_PauseMenu {
public:
    virtual ~cOVState_PAUSE_ONLINE();
    cOVState_PAUSE_ONLINE() : cOVTemplate_PauseMenu(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_ONLINE(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_PauseMenu(pEngine, id) {}
    void onCreateScreen();
};

class cUIPair;
class cUIListBox;

class cOVState_PAUSE_OPTIONS : public cOVState {
public:
    cOVState_PAUSE_OPTIONS(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_PAUSE_OPTIONS();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void onUpdate();
    void onPreRender2D();
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    int onWidgetPair(cUIPair* pPair, unsigned int Event);
    int onWidgetListBox(cUIListBox* pListBox, unsigned int Event);
};

// PSP layout: derives from cOVState directly (members 0xC further on in the PS2; PS2 bools are 4 bytes).
class cOVState_PAUSE_ONLINE_ERROR : public cOVState {
public:
    cOVState_PAUSE_ONLINE_ERROR() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_ONLINE_ERROR(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) { mbShouldDisplayAuxInfo = true; miStartPingTick = 0; }
    virtual ~cOVState_PAUSE_ONLINE_ERROR();
    virtual void onCreateScreen();
    void displayPingTimedOut();
    void displayPingReceived();
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void onUpdate();
    virtual void onMenuGainFocus(cUIGroup* pRootGroup);
    void doContinueCancel(cUIThing* pWidget, unsigned int Event);
    void setContinueHighLight(bool bHiLite);
    void setCancelHighLight(bool bHiLite);
    void setContinueOptionVisible(bool bVisible);
    void enableCancelButton(bool bSetEnabled);
    bool onGainTransition(bool bFirstTime);

    /* 0x9C */ unsigned int miStartPingTick;
    /* 0xA0 */ bool mbShouldDisplayAuxInfo;
};

class cOVState_PAUSE_QUICKPLAY : public cOVTemplate_PauseMenu {
public:
    cOVState_PAUSE_QUICKPLAY() : cOVTemplate_PauseMenu(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_PAUSE_QUICKPLAY(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_PauseMenu(pEngine, id) {}
    virtual ~cOVState_PAUSE_QUICKPLAY();
    void onCreateScreen();
};


// Greys out a text widget (the body is still asm).
void DisableTextWidget(cUIThing* pThing);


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

// The online pause menu's options (PSP name; fe/all_in_one_fe2_stubs), and the options while the user may not open
// the pause menu (PSP name; .sdata, fe/all_in_one_fe2).
extern const int gOnlinePauseMenu[3];
extern const int gSystemInitiatedPauseMenu[2];

#endif /* FE_OVSTATEPAUSE_H */
