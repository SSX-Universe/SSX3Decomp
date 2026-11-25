#ifndef FE_FESTATE_H
#define FE_FESTATE_H

#include "common.h"
#include "ui/uistate.h"

// Base class of the front-end states. Adds no members to cUIState (size 0x48).
class cFEState : public cUIState {
public:
    virtual ~cFEState();
    virtual void onGainFocus(cUIState* state);
    virtual void onLoseFocus(cUIState* state);
};

#endif /* FE_FESTATE_H */
