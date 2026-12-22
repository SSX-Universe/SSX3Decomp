#ifndef FE_OVSTATEEVENTRESULTS_H
#define FE_OVSTATEEVENTRESULTS_H

#pragma interface

#include "common.h"
#include "fe/ovstates.h"
#include "bx/hashname.h"
#include "argb.h"

class cUIInput;
class cUIMenu;
class cUIThing;

// The standings after a heat and after the final (PSP names; they show the screens 42freestyle_standings and
// 43final_standings).
class cOVState_HEAT_STANDINGS : public cOVState {
public:
    cOVState_HEAT_STANDINGS(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_HEAT_STANDINGS();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* pInput);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual void onGainFocus(cUIState* pPrevState);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);

    static tARGB sSelectedColour; // PSP name
};

class cOVState_FINAL_STANDINGS : public cOVState {
public:
    cOVState_FINAL_STANDINGS(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_FINAL_STANDINGS();
    virtual void onUpdate();
    virtual void onGainFocus(cUIState* pPrevState);
    virtual bool onInputBegin(cUIInput* pInput);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* pWidget);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void onLoseFocus(cUIState* pPrevState); // empty in retail
    virtual bool onGainTransition(bool);

    /* 0x9C */ int doInit; // PSP name and place (a bool there): set once the screen is up; onGainTransition fills the screen and clears it
};

// Overlay states with no confirmed class name (neither the PSP build nor the July 17 prototype ties one to these
// vtables), named by retail vtable. 0x473ED8 shows 70peakchal_results and 0x473C50 shows 109MultiplayerStandings.
class cOVState_PEAKCHALLENGE_RESULTS : public cOVState {
public:
    cOVState_PEAKCHALLENGE_RESULTS(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_PEAKCHALLENGE_RESULTS();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void onGainFocus(cUIState* previous);
};

class cOVState_MULTIPLAYER_STANDINGS : public cOVState {
public:
    cOVState_MULTIPLAYER_STANDINGS(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_MULTIPLAYER_STANDINGS();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
};

// "finishov": retail keeps one copy of the string (the unity build emitted it once), in this unit's .rodata. A
// literal in these inline ctors would put a copy into every unit that builds one (fe/all_in_one_fe's static
// initialiser, the linked fe/ovstatehiscorelist) and change the linked ELF. Defined in fe/ovstateeventresults.
extern const char D_0046E340[];

// Two states that show the finishov screen.
class cOVState_RACE_FINISHOV : public cOVState {
public:
    cOVState_RACE_FINISHOV(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
    {
        Unknown0A0 = 1;
        setHashName(GetHashValue32(D_0046E340));
    }
    virtual ~cOVState_RACE_FINISHOV();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual int handleEvent(int event, void* data);

    /* 0x9C */ float mTimeOpen; // seconds since the screen opened; descriptive name
    /* 0xA0 */ int Unknown0A0; // set by events 0/1; while set, the menu's back button moves on
};

class cOVState_BASSSP_QUAL_FINISHOV : public cOVState {
public:
    cOVState_BASSSP_QUAL_FINISHOV(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
    {
        Unknown0A0 = 1;
        setHashName(GetHashValue32(D_0046E340));
    }
    virtual ~cOVState_BASSSP_QUAL_FINISHOV();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual int handleEvent(int event, void* data);

    /* 0x9C */ float mTimeOpen; // seconds since the screen opened; descriptive name
    /* 0xA0 */ int Unknown0A0; // set by events 0/1; while set, the menu's back button moves on
};

// Inline bodies; their out-of-line copies are in inline/ovstatehud_21CBA0.cpp.

inline cOVState_HEAT_STANDINGS::~cOVState_HEAT_STANDINGS()
{
}

inline cOVState_FINAL_STANDINGS::~cOVState_FINAL_STANDINGS()
{
}

inline cOVState_PEAKCHALLENGE_RESULTS::~cOVState_PEAKCHALLENGE_RESULTS()
{
}

inline cOVState_RACE_FINISHOV::~cOVState_RACE_FINISHOV()
{
}

inline cOVState_BASSSP_QUAL_FINISHOV::~cOVState_BASSSP_QUAL_FINISHOV()
{
}

inline cOVState_MULTIPLAYER_STANDINGS::~cOVState_MULTIPLAYER_STANDINGS()
{
}

#endif /* FE_OVSTATEEVENTRESULTS_H */
