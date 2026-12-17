#ifndef FE_FESTATEOPTIONS_H
#define FE_FESTATEOPTIONS_H
#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "fe/festate.h"
#include "fe/fememcard.h"

// The save and load options screen. The PSP build derives it from cFEState; only what decompiled code uses
// is declared.
class cFEStateOptionsSaveLoad : public cFEState {
public:
    cFEStateOptionsSaveLoad() {} // never called; only #pragma implementation emits it
    cFEStateOptionsSaveLoad(cUIEngine* engine);
    virtual ~cFEStateOptionsSaveLoad();
    virtual void onPreRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);

    /* 0x48 */ char mCurrentCtrl; // PSP name (it hides cUIState's)
};

// The sound options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsSound : public cFEState {
public:
    cFEStateOptionsSound() {} // never called; only #pragma implementation emits it
    cFEStateOptionsSound(cUIEngine* engine);
    virtual ~cFEStateOptionsSound();
    virtual void onLoseFocus(cUIState* state);
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
    virtual void onCreateScreen();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    void updateWidget();
    void setSoundMode(unsigned int mode); // PSP name
};

// The controller options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsController : public cFEState {
public:
    cFEStateOptionsController() { mVibrateOn = 0; } // never called; only #pragma implementation emits it
    cFEStateOptionsController(cUIEngine* engine);
    virtual ~cFEStateOptionsController();
    virtual void onLoseFocus(cUIState* state);
    virtual void onDestroyScreen();
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
    virtual void onCreateScreen();
    // Unnamed (see docs/unnamed_symbols.md).
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // PSP names, placed by what each body does.
    void updateWidget();
    void displayPadConfig(bool isDefault);
    void vibratePad(char player, float strength1, float strength2);

    /* 0x48 */ int mTimer[2];
    /* 0x50 */ char mVibrateOn; // one bit per pad
};

// The game options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsGame : public cFEState {
public:
    cFEStateOptionsGame() {} // never called; only #pragma implementation emits it
    cFEStateOptionsGame(cUIEngine* engine);
    virtual ~cFEStateOptionsGame();
    virtual void onLoseFocus(cUIState* state);
    virtual void onGainFocus(cUIState* state);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onCreateScreen();
    void updateWidget(); // PSP name

    // PSP names: the rows of the language, speed unit and screen shape lists, or -1.
    /* 0x48 */ signed char mLanguageSlot;
    /* 0x49 */ signed char mSpeedSlot;
    /* 0x4A */ signed char mScreenSlot;
};

// The heads-up display options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsHUD : public cFEState {
public:
    cFEStateOptionsHUD() {} // never called; only #pragma implementation emits it
    cFEStateOptionsHUD(cUIEngine* engine);
    virtual ~cFEStateOptionsHUD();
    virtual void onLoseFocus(cUIState* state);
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    void updateWidget();
};

// The memory card device screen of the options (PSP class and member names). Only what decompiled code uses is
// declared.
class cFEStateOptionsDeviceSelect : public cFEMemCard {
public:
    cFEStateOptionsDeviceSelect() : cFEMemCard(0, 0) {} // never called; only #pragma implementation emits it
    virtual ~cFEStateOptionsDeviceSelect();
    cFEStateOptionsDeviceSelect(cUIEngine* engine, int type, bool isSaveScreen, bool online);

    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void updateDone();
    virtual void displayStatus();
    virtual void hideActionButtons(bool hide);
    virtual void hideDeleteButton(bool hide);
    virtual void hideMainButton(bool hide, bool hideSave);

    /* 0x22C */ bool mIsSaveScreen;
    /* 0x230 */ bool mbOnline;
    /* 0x234 */ bool mIsHidden;
    /* 0x238 */ bool mbChoseToSave;
};

// Set by the ctors of the screens they belong to and by cFEStateOptions::onInputBegin (unnamed).
extern int gSoundOptionsChanged;
extern int gHUDOptionsChanged;
extern int gControllerOptionsChanged;
extern int gGameOptionsChanged;
// String tables of the game options rows (unnamed): the label, list and help widget names by slot, then the
// label and help string names by row (language, speed units, screen shape).
extern const char* kGameOptionLabelWidgetNames[];
extern const char* kGameOptionLabelStrings[];
extern const char* kGameOptionListWidgetNames[];
extern const char* kGameOptionHelpStrings[];
extern const char* kGameOptionHelpWidgetNames[];
// The colour of static text (PSP name; also ui/uitext).
extern tARGB gStaticColour;
// The two control layout picture names.
extern const char* kpPadConfigDefaultPic;
extern const char* kpPadConfigProPic;
// Checks the typed cheat code; returns 1 when it is one (unnamed; see docs/unnamed_symbols.md).
int CheatToggle(const char* code);
extern int gSavePromptUp; // set while the save prompt is up
extern int gReplayPadNum; // the pad of the last front-end input (PSP name)
extern bool gInLodge; // when set, the save and load screen greys out two entries

// 1 when the on-game group of the options is shown (unnamed; see docs/unnamed_symbols.md).
extern int gFEPath;

// The "save the options?" popup (PSP class; vtable _vt$19cFEPopupOptionReset). Retail expands the constructor in
// cFEStateOptions::saveOptionPrompt.
class cKeyboardPopup;

class cFEPopupOptionReset : public cUIState {
public:
    cFEPopupOptionReset(cUIEngine* engine, cUIState* parentState) : cUIState(engine, parentState) { mAccept = 0; }
    virtual ~cFEPopupOptionReset();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void* getData(int index);

    /* 0x48 */ char mAccept;
};

// The options screen (retail vtable _vt$15cFEStateOptions). Only the members used by decompiled code are declared.
class cFEStateOptions : public cFEState {
public:
    cFEStateOptions() {} // never called; only #pragma implementation emits it
    cFEStateOptions(cUIEngine* engine, bool resetSelection);
    virtual ~cFEStateOptions();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    void saveOptionPrompt(); // PSP name

    /* 0x48 */ bool mbToSaveOptionScreen;
    /* 0x4C */ bool mbLetFrameGo;
    /* 0x50 */ cKeyboardPopup* mpKeyboard; // PSP name; the cheat code keyboard
};


// Out-of-line copies in inline/festateoptions_1DDEE8 (#pragma implementation).

inline cFEStateOptions::~cFEStateOptions()
{
}

inline cFEStateOptionsGame::~cFEStateOptionsGame()
{
}

inline void cFEStateOptionsGame::onLoseFocus(cUIState* state)
{
}

inline cFEStateOptionsSound::~cFEStateOptionsSound()
{
}

inline void cFEStateOptionsSound::onLoseFocus(cUIState* state)
{
}

inline cFEStateOptionsHUD::~cFEStateOptionsHUD()
{
}

inline void cFEStateOptionsHUD::onLoseFocus(cUIState* state)
{
}

inline cFEStateOptionsController::~cFEStateOptionsController()
{
}

inline void cFEStateOptionsController::onLoseFocus(cUIState* state)
{
}

inline cFEStateOptionsSaveLoad::~cFEStateOptionsSaveLoad()
{
}

inline cFEStateOptionsDeviceSelect::~cFEStateOptionsDeviceSelect()
{
}


// Out-of-line copies in inline/festateoptions_1DE9F8 (#pragma implementation).

inline cFEPopupOptionReset::~cFEPopupOptionReset()
{
}

inline int cFEPopupOptionReset::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kONPREVIOUS:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}

inline void* cFEPopupOptionReset::getData(int index)
{
    return (void*)mAccept;
}
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
inline void cFEPopupOptionReset::onCreateScreen()
{
    mHashName = GetHashValue32("111resetopts");
    mpScreen = getEngine()->addScreenByHashName(this, mHashName, 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}

// "yes" accepts the reset and "no" refuses it; either closes the popup.
inline void cFEPopupOptionReset::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == cUIState::kONNEXT) {
        if (widget->getHashName() == GetHashValue32("yes")) {
            mAccept = 1;
            getEngine()->getStateStack()->pop(1);
        } else if (widget->getHashName() == GetHashValue32("no")) {
            mAccept = 0;
            getEngine()->getStateStack()->pop(1);
        }
    }
}
#endif

#endif /* FE_FESTATEOPTIONS_H */
