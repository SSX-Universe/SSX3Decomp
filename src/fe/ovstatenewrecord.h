#ifndef FE_OVSTATENEWRECORD_H
#define FE_OVSTATENEWRECORD_H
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
    cOVState_HEAT_PREEVENT(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* previous);
    virtual void onLoseFocus(cUIState* next);
    virtual void onUpdate();
};

// Screen "41freestyle_pre".
class cUnknownOVState472778 : public cOVTemplate_Simple {
public:
    virtual ~cUnknownOVState472778();
    cUnknownOVState472778(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* previous);
};

// Screen "50multifs_pre".
class cUnknownOVState4726A0 : public cOVTemplate_Simple {
public:
    virtual ~cUnknownOVState4726A0();
    cUnknownOVState4726A0(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* previous);
    virtual bool onGainTransition(bool gained);
    virtual void onLoseFocus(cUIState* next);
    virtual void onUpdate();
};

// Screen "68rival_pre".
class cUnknownOVState4725C8 : public cOVTemplate_Simple {
public:
    cUnknownOVState4725C8(cUIEngine* engine, tOVStateEnum id) : cOVTemplate_Simple(engine, id) {}
    virtual ~cUnknownOVState4725C8();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
};


// Out-of-line copies in inline/ovstatenewrecord_221DF0 (#pragma implementation).

inline cOVState_HEAT_PREEVENT::~cOVState_HEAT_PREEVENT()
{
}

inline cUnknownOVState472778::~cUnknownOVState472778()
{
}

inline cUnknownOVState4726A0::~cUnknownOVState4726A0()
{
}

inline cUnknownOVState4725C8::~cUnknownOVState4725C8() {}

#endif /* FE_OVSTATENEWRECORD_H */
