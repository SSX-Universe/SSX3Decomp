#ifndef FE_FESTATEMPCIRCUIT_H
#define FE_FESTATEMPCIRCUIT_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

class cUIThing;

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cFEStateMPCircuit : public cFEState {
public:
    cFEStateMPCircuit() {} // never called; only #pragma implementation emits it
    cFEStateMPCircuit(cUIEngine* engine);
    virtual ~cFEStateMPCircuit();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget); // empty in retail
    virtual void onGainFocus(cUIState* state);
    void func_001A34A0(cUIThing* list); // fills the list box (see docs/unnamed_symbols.md)
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    void func_001A34A8(); // empty; called after a circuit is picked (see docs/unnamed_symbols.md)
};


// Out-of-line copies in inline/festatempcircuit_1E0820 (#pragma implementation).

inline cFEStateMPCircuit::~cFEStateMPCircuit()
{
}

#endif /* FE_FESTATEMPCIRCUIT_H */
