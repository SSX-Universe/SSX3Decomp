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
    virtual void onCreateScreen();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    // Shows the six pictures that the menu is scrolled to (PSP name).
    void updateCharWidgets();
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

// The character setup screen (PSP and July 17 class name; the PSP derives it from cFEStateChar). Only what
// decompiled code uses is declared.
class cFEStateCharSetup : public cFEState {
public:
    cFEStateCharSetup(cUIEngine* engine, char userNum);
    virtual void onDestroyScreen();
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001831D0(int state);
    void func_00182EC0();

    /* 0x48 */ int Unknown048;
    /* 0x4C */ int Unknown04C;
};

// The rider details screen (PSP class).
class cFEStateRiderDetail : public cFEStateCharSetup {
public:
    cFEStateRiderDetail(cUIEngine* engine, char userNum);
    virtual void onPreRender2D();
    virtual void onRender2D();
    virtual void onUpdate();

    /* 0x50 */ bool Unknown050; // mbCheatCharEnable in the PSP build, by its place
};

// The uber trick screen (July 17 class name). Only what decompiled code uses is declared.
class cFEStateUberTrick : public cFEState {
public:
    cFEStateUberTrick(cUIEngine* engine, char userNum);
    void trickVisible(bool visible);

    /* 0x48 */ int Unknown048;
    /* 0x4C */ int Unknown04C;
    /* 0x50 */ int Unknown050;
};

#endif /* FE_FESTATECHARSETUP_H */
