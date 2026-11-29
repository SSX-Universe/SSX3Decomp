#ifndef FE_FESTATECHARSETUP_H
#define FE_FESTATECHARSETUP_H

#include "common.h"
#include "fe/festate.h"
#include "ui/uiicon.h"

class cUIText;

// The cheat character select screen. PSP member names; the PS2 has room for 30 characters (82 in the PSP
// build). Only the members used by decompiled code are declared.
class cFEStateCheatCharSelect : public cFEState {
public:
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x48 */ cUIThing* mpArrowPrev;
    /* 0x4C */ cUIThing* mpArrowNext;
    /* 0x50 */ cUIText* mpNameWidget;
    /* 0x54 */ cUIIcon* mpCharWidget[6];
    /* 0x6C */ cUIMenu* mpMenu;
    /* 0x70 */ char Unknown70[0x8]; // mCheatCharID and mDone in the PSP build
    /* 0x78 */ int mNumCharacters;
    /* 0x7C */ int mCharIDs[30];
    /* 0xF4 */ const cTextureElement* mpCharElem[30];
};

// The uber trick screen. The class name is a placeholder (no PSP symbols); only what decompiled code uses is
// declared.
class cFEStateUberTrick : public cFEState {
public:
    void trickVisible(bool visible);
};

#endif /* FE_FESTATECHARSETUP_H */
