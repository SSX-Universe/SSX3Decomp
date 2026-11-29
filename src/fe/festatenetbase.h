#ifndef FE_FESTATENETBASE_H
#define FE_FESTATENETBASE_H

#include "common.h"
#include "fe/festate.h"
#include "bx/bxstring.h"

class cUIThing;

// The base class of the online front-end screens (retail vtable 0x0046B6F8). No source name is known.
// Size 0x6D0; only what decompiled code uses is declared. Slots 25-32 aren't identified yet.
class cUnknownFEStateNet : public cFEState {
protected:
    // For the derived classes whose constructors aren't declared yet.
    cUnknownFEStateNet() {}

public:
    cUnknownFEStateNet(cUIEngine* engine, cUIState* parentState);
    virtual ~cUnknownFEStateNet();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int handleEvent(int event, void* data);
    virtual void unknownSlot25();
    virtual void unknownSlot26();
    virtual void unknownSlot27();
    virtual void unknownSlot28();
    virtual void unknownSlot29();
    virtual void unknownSlot30();
    virtual void unknownSlot31();
    virtual void unknownSlot32();
    // Pushes popup onto the state stack from the bottom state of this one's parent chain.
    bool func_001A8A40(cUIState* popup);

    /* 0x048 */ char Unknown048[0x688];
};

// Empty in retail; in the festatenetaccount unit.
void func_001A94D8();

#endif /* FE_FESTATENETBASE_H */
