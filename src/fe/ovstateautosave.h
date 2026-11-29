#ifndef FE_OVSTATEAUTOSAVE_H
#define FE_OVSTATEAUTOSAVE_H

#include "common.h"
#include "fe/fememcard.h"

// The autosave overlay. Its constructor calls cFEMemCard's. Only what decompiled code uses is declared.
class cOVState_AUTOSAVE : public cFEMemCard {
public:
    virtual bool onInputBegin(cUIInput* input);
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void displayStatus();
    void displayOn();
    virtual void hideActionButtons(bool hide);
};

#endif /* FE_OVSTATEAUTOSAVE_H */
