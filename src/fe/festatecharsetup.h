#ifndef FE_FESTATECHARSETUP_H
#define FE_FESTATECHARSETUP_H
// ~cFEStateCharSetup is inline (cFEStateRiderDetail::~cFEStateRiderDetail expands it); its out-of-line copy is
// in inline/festatecharsetup_1DD868 (#pragma implementation).
#pragma interface

#include "common.h"
#include "fe/festate.h"
#include "ui/uiicon.h"

class cUIText;
class cTextureElement;

// Sizes a bar picture to scale times its texture's part of a 256 pixel page, or hides it without a
// texture (unnamed).
void SetButtonSize(cUIThing* thing, const cTextureElement* element, float scale);

// The cheat character select screen. PSP member names; the PS2 has room for 30 characters (82 in the PSP
// build). Only the members used by decompiled code are declared.
class cFEStateCheatCharSelect : public cFEState {
public:
    cFEStateCheatCharSelect(cUIEngine* engine, cUIState* parentState, char userNum, int character);
    virtual ~cFEStateCheatCharSelect();
    virtual void onCreateScreen();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    // Shows the six pictures that the menu is scrolled to (PSP name).
    void updateCharWidgets();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    bool isDone() { return mDone; } // PSP name
    int getCheatCharID() { return mCheatCharID; } // PSP name

    /* 0x48 */ cUIThing* mpArrowPrev;
    /* 0x4C */ cUIThing* mpArrowNext;
    /* 0x50 */ cUIText* mpNameWidget;
    /* 0x54 */ cUIIcon* mpCharWidget[6];
    /* 0x6C */ cUIMenu* mpMenu;
    /* 0x70 */ int mCheatCharID;
    /* 0x74 */ bool mDone;
    /* 0x78 */ int mNumCharacters;
    /* 0x7C */ int mCharIDs[30];
    /* 0xF4 */ const cTextureElement* mpCharElem[30];
    /* 0x16C */ char* mpCharNames[30];
};

// The character setup screen (PSP and July 17 class name; the PSP derives it from cFEStateChar). Only what
// decompiled code uses is declared.
class cFEStateCharSetup : public cFEState {
public:
    cFEStateCharSetup(cUIEngine* engine, char userNum);
    virtual ~cFEStateCharSetup() {}
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onDestroyScreen();
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    // Unnamed (see docs/unnamed_symbols.md).
    void show3DCharacter(int state);
    void updateCharacter3DPos();
    void updateWidget();

    /* 0x48 */ int mbIsFirst;
    /* 0x4C */ int mbDraw3D; // PSP name, by its place (a bool there): show3DCharacter sets it
};

// The rider details screen (PSP class).
class cFEStateRiderDetail : public cFEStateCharSetup {
public:
    cFEStateRiderDetail(cUIEngine* engine, char userNum);
    virtual ~cFEStateRiderDetail();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onPreRender2D();
    virtual void onRender2D();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    /* 0x50 */ bool mbCheatCharEnable; // PSP name, by its place: set when the character has a cheat character
};

// The uber trick screen (July 17 class name). Only what decompiled code uses is declared.
class cFEStateUberTrick : public cFEState {
public:
    virtual void onMenuGainFocus(cUIGroup* group); // empty in retail
    cFEStateUberTrick(cUIEngine* engine, char userNum);
    virtual ~cFEStateUberTrick();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState* state);
    virtual bool onGainTransition(bool first);
    virtual void onWidgetCreate(cUIThing* widget);
    void trickVisible(bool visible);
    void costVisible(bool visible); // shows or hides the cost and money texts
    // Unnamed (see docs/unnamed_symbols.md).
    void showChooseHelp(); // shows the "choose" help and its arrow
    void showCustomHelp(); // shows the "custom" help and its arrow
    void sizeButtonIcons(); // fills the trick list for the selected grab and lays out the button instructions
    void previewVisible(bool visible); // shows or hides the sixth button instruction
    void updateTrickMenu();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    /* 0x48 */ int mbModelVisible;
    /* 0x4C */ cUIMenu* mpMainMenu;
    /* 0x50 */ cUIMenu* mpTrickMenu;
    /* 0x54 */ cTextureElement* mpCheckboxElem; // "checkbox"
    /* 0x58 */ cTextureElement* mpEmptyBoxElem; // "empty box"
    /* 0x5C */ cTextureElement* mpDollarElem;   // "yell_dollar sign"
};


// Out-of-line copies in inline/festatecharsetup_1DD868 (#pragma implementation).

inline cFEStateCheatCharSelect::~cFEStateCheatCharSelect()
{
}


inline cFEStateUberTrick::~cFEStateUberTrick()
{
}

inline void cFEStateUberTrick::onMenuGainFocus(cUIGroup* group)
{
}


// Expands the inline ~cFEStateCharSetup and ~cFEState, so only the cFEState vtable store survives.
inline cFEStateRiderDetail::~cFEStateRiderDetail()
{
}

#endif /* FE_FESTATECHARSETUP_H */
