#ifndef FE_FEPOPUPSCREENPOS_H
#define FE_FEPOPUPSCREENPOS_H

#include "common.h"
#include "ui/uistate.h"

// The screen position popup (vtable D_0046B230). The class name is retail's allocation tag. Size 0x54; the
// constructor is inline in cFEStateOptionsGame::onWidgetEvent.
class cFEPopupScreenPos : public cUIState {
public:
    cFEPopupScreenPos(cUIEngine* engine, cUIState* parentState) : cUIState(engine, parentState)
    {
        mY = 0;
        mX = 0;
        mAccept = 0;
    }
    virtual ~cFEPopupScreenPos();
    virtual void onCreateScreen();
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void* getData(int index);

    /* 0x48 */ int mX; // PSP names
    /* 0x4C */ int mY;
    /* 0x50 */ char mAccept;
};

#endif /* FE_FEPOPUPSCREENPOS_H */
