#ifndef FE_OVSTATEPREEVENT_H
#define FE_OVSTATEPREEVENT_H
#pragma interface

#include "common.h"
#include "fe/ovstates.h"

// The four pre-event overlays built by cOVStateManager::triggerOverlay. Neither the PSP build nor the July 17
// prototype names them, so each is called after its retail vtable address; the comment gives the screen it
// loads. Only what decompiled code uses is declared.

// Screen "40race_pre".
class cOVState_HEAT_PREEVENT : public cOVTemplate_Simple {
public:
    virtual ~cOVState_HEAT_PREEVENT();
    cOVState_HEAT_PREEVENT(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Simple(pEngine, id) {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* pPrevState);
    virtual void onLoseFocus(cUIState* pPrevState);
    virtual void onUpdate();
};

// Screen "41freestyle_pre".
class cOVState_FREESTYLE_PREEVENT : public cOVTemplate_Simple {
public:
    virtual ~cOVState_FREESTYLE_PREEVENT();
    cOVState_FREESTYLE_PREEVENT(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* previous);
};

// Screen "50multifs_pre".
class cOVState_MULTIFREESTYLE_PREEVENT : public cOVTemplate_Simple {
public:
    virtual ~cOVState_MULTIFREESTYLE_PREEVENT();
    cOVState_MULTIFREESTYLE_PREEVENT(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* previous);
    virtual bool onGainTransition(bool gained);
    virtual void onLoseFocus(cUIState* next);
    virtual void onUpdate();
};

// Screen "68rival_pre".
class cOVState_RIVAL_PREEVENT : public cOVTemplate_Simple {
public:
    cOVState_RIVAL_PREEVENT(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual ~cOVState_RIVAL_PREEVENT();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
};


// Out-of-line copies in inline/ovstatepreevent_221DF0 (#pragma implementation).

inline cOVState_HEAT_PREEVENT::~cOVState_HEAT_PREEVENT()
{
}

inline cOVState_FREESTYLE_PREEVENT::~cOVState_FREESTYLE_PREEVENT()
{
}

inline cOVState_MULTIFREESTYLE_PREEVENT::~cOVState_MULTIFREESTYLE_PREEVENT()
{
}

inline cOVState_RIVAL_PREEVENT::~cOVState_RIVAL_PREEVENT() {}

#endif /* FE_OVSTATEPREEVENT_H */
