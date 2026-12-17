#ifndef FE_OVSTATEAUTOSAVE_H
#define FE_OVSTATEAUTOSAVE_H

#include "common.h"
#include "fe/fememcard.h"

// The autosave overlay. Its constructor calls cFEMemCard's. Only what decompiled code uses is declared.
class cOVState_AUTOSAVE : public cFEMemCard {
public:
    virtual bool onInputBegin(cUIInput* pInput);
    virtual void onCreateScreen();
    cOVState_AUTOSAVE();
    cOVState_AUTOSAVE(cUIEngine* pEngine, int iParent);
    virtual ~cOVState_AUTOSAVE();
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void displayStatus();
    void displayOn();
    virtual void hideActionButtons(bool bHide);
    virtual void updateDone();
    virtual void onUpdate();
    virtual void onDestroyScreen();

    /* 0x22C */ int mParentScreen; // PSP 0x168
    /* 0x230 */ bool mLastProcessState;
};

#endif /* FE_OVSTATEAUTOSAVE_H */
