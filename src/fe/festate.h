#ifndef FE_FESTATE_H
#define FE_FESTATE_H

#include "common.h"
#include "ui/uistate.h"
#include "fe/fecustom.h"

// ~cFEState has an out-of-line copy in src/inline/festate_1DD6A8.cpp (#pragma implementation).
#pragma interface

// Base class of the front-end states. Adds no members to cUIState (size 0x48).
class cFEState : public cUIState {
protected:
    // For the derived classes whose constructors aren't declared yet. The out-of-line copy passes no engine.
    cFEState() : cUIState(0) {}

public:
    cFEState(cUIEngine* pEngine) : cUIState(pEngine) {}
    virtual ~cFEState() {} // inline: derived destructors expand it
    cFEState(cUIEngine* pEngine, cUIState* pParentState) : cUIState(pEngine, pParentState) {}
    virtual void onGainFocus(cUIState* pPrevState);
    virtual void onLoseFocus(cUIState* pNextState);

    // PSP name (inline there too): listens only to the controllers none of the first numUsers users has.
    void setControllerFilter(char numUsers)
    {
        unsigned char filter = 0xFF;
        cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
        for (int i = 0; i < numUsers; i++) {
            filter &= ~custom->getPlayerCtrlMask(i);
        }
        mCtrlBits = filter;
    }

    // PSP name (inline there too): gives the user the controller ctrl.
    void setControllerMask(char userNum, char ctrl)
    {
        static_cast<cFECustom*>(getEngine()->getCustomInterface())->setPlayerCtrlMask(userNum, 1 << ctrl);
    }
};

#endif /* FE_FESTATE_H */
