#ifndef FE_FESTATENETHELPPOPUP_H
#define FE_FESTATENETHELPPOPUP_H

#include "common.h"
#include "ui/uistate.h"

class cUIText;
class cUIIcon;

// The online help popup. Only what decompiled code uses is declared.
class cFEStateNetHelpPopup : public cUIState {
public:
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);

    // PSP names and layout.
    /* 0x048 */ char Unknown48[0xA8 - 0x48];
    /* 0x0A8 */ cUIText* mpScreenName;
    /* 0x0AC */ cUIText* mpDescription;
    /* 0x0B0 */ cUIText* mpBottom;
    /* 0x0B4 */ cUIText* mpOptions[7];
    /* 0x0D0 */ cUIIcon* mpObject[9];
};

#endif /* FE_FESTATENETHELPPOPUP_H */
