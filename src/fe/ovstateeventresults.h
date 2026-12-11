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
    cOVState_HEAT_STANDINGS(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_HEAT_STANDINGS();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual void onGainFocus(cUIState* previous);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);

    static tARGB sSelectedColour; // PSP name
};

class cOVState_FINAL_STANDINGS : public cOVState {
public:
    cOVState_FINAL_STANDINGS(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_FINAL_STANDINGS();
    virtual void onUpdate();
    virtual void onGainFocus(cUIState* previous);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* thing);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void onLoseFocus(cUIState* next); // empty in retail
    virtual bool onGainTransition(bool);

    /* 0x9C */ int Unknown9C; // 1 once the screen is up; onGainTransition clears it
};

// Overlay states with no confirmed class name (neither the PSP build nor the July 17 prototype ties one to these
// vtables), named by retail vtable. 0x473ED8 shows 70peakchal_results and 0x473C50 shows 109MultiplayerStandings.
class cUnknownOVState473ED8 : public cOVState {
public:
    cUnknownOVState473ED8(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cUnknownOVState473ED8();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void onGainFocus(cUIState* previous);
};

class cUnknownOVState473C50 : public cOVState {
public:
    cUnknownOVState473C50(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cUnknownOVState473C50();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
};

// "finishov": retail keeps one copy of the string in shared rodata. A literal in these inline ctors would put a
// copy into every unit that includes this header and change the linked ELF.
extern const char D_0046E340[];

// Two states that show the finishov screen.
class cUnknownOVState473E00 : public cOVState {
public:
    cUnknownOVState473E00(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
    {
        Unknown0A0 = 1;
        setHashName(GetHashValue32(D_0046E340));
    }
    virtual ~cUnknownOVState473E00();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual int handleEvent(int event, void* data);

    /* 0x9C */ float Unknown9C; // seconds since the screen opened
    /* 0xA0 */ int Unknown0A0; // set by events 0/1; while set, the menu's back button moves on
};

class cUnknownOVState473D28 : public cOVState {
public:
    cUnknownOVState473D28(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
    {
        Unknown0A0 = 1;
        setHashName(GetHashValue32(D_0046E340));
    }
    virtual ~cUnknownOVState473D28();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index);
    virtual int handleEvent(int event, void* data);

    /* 0x9C */ float Unknown9C; // seconds since the screen opened
    /* 0xA0 */ int Unknown0A0; // set by events 0/1; while set, the menu's back button moves on
};

#endif /* FE_OVSTATEEVENTRESULTS_H */
