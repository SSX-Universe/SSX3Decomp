#ifndef FE_FESTATEEVENTSELECT_H
#define FE_FESTATEEVENTSELECT_H

#pragma interface

#include "common.h"
#include "fe/festate.h"
#include "fe/ovstatemap.h"

// The front end's event selection screen, built on the world map template (PSP names).
class cFEStateEventSelect : public cFEState {
public:
    virtual void onMenuGainFocus(cUIGroup* group); // empty in retail
    // The flag is unused on the PS2; char per manager decision 2026-12-03 (FE state ctors' first flag is a char).
    cFEStateEventSelect(); // the default constructor (never called)
    cFEStateEventSelect(cUIEngine* engine, char flag);
    virtual ~cFEStateEventSelect();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual bool onGainTransition(bool gained);
    virtual bool onInputBegin(cUIInput* input);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    void onGainFocus(cUIState* state);
    void onDestroyScreen();
    void onUpdate();
    void onInputAlways(cUIInput* input);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    /* 0x48 */ cUITemplate_MAP mMap;
};


// Out-of-line copies in inline/festateeventselect_1DE4E8 (#pragma implementation).

inline cFEStateEventSelect::cFEStateEventSelect() : cFEState(0)
{
    mMap.init();
}

inline cFEStateEventSelect::~cFEStateEventSelect()
{
}

inline void cFEStateEventSelect::onMenuGainFocus(cUIGroup* group)
{
}

#endif /* FE_FESTATEEVENTSELECT_H */
