#ifndef FE_FESTATEOPTIONS_H
#define FE_FESTATEOPTIONS_H

#include "common.h"
#include "ui/uistate.h"
#include "fe/festate.h"
#include "fe/fememcard.h"

// The save and load options screen. The PSP build derives it from cFEState; only what decompiled code uses
// is declared.
class cFEStateOptionsSaveLoad : public cUIState {
public:
    cFEStateOptionsSaveLoad(cUIEngine* engine);
    virtual void onPreRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    /* 0x48 */ char mCurrentCtrl; // PSP name (it hides cUIState's)
};

// The sound options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsSound : public cUIState {
public:
    cFEStateOptionsSound(cUIEngine* engine);
    virtual void onLoseFocus(cUIState* state);
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
    virtual void onCreateScreen();
    void updateWidget();
};

// The controller options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsController : public cUIState {
public:
    cFEStateOptionsController(cUIEngine* engine);
    virtual void onLoseFocus(cUIState* state);
    virtual void onDestroyScreen();
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
    virtual void onCreateScreen();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_0018CDC0();
    void func_0018D108(int player, float arg1, float arg2);

    /* 0x48 */ int mTimer[2];
    /* 0x50 */ char Unknown50;
};

// The game options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsGame : public cUIState {
public:
    cFEStateOptionsGame(cUIEngine* engine);
    virtual void onLoseFocus(cUIState* state);
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
};

// The heads-up display options screen (PSP class). Only what decompiled code uses is declared.
class cFEStateOptionsHUD : public cUIState {
public:
    cFEStateOptionsHUD(cUIEngine* engine);
    virtual void onLoseFocus(cUIState* state);
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    // Unnamed (see docs/unnamed_symbols.md); probably the PSP's updateWidget.
    void func_0018C478();
};

// The memory card device screen of the options (PSP class and member names). Only what decompiled code uses is
// declared.
class cFEStateOptionsDeviceSelect : public cFEMemCard {
public:
    cFEStateOptionsDeviceSelect(cUIEngine* engine, int type, bool isSaveScreen, bool online);

    /* 0x22C */ bool mIsSaveScreen;
    /* 0x230 */ bool mbOnline;
    /* 0x234 */ bool mIsHidden;
    /* 0x238 */ bool mbChoseToSave;
};

// Set by the ctors of the screens they belong to and by cFEStateOptions::onInputBegin (unnamed).
extern int D_004A14D4;
extern int D_004A14D8;
extern int D_004A14DC;
extern int D_004A3484; // the pad of the last input
extern int D_004A19D8; // when set, the save and load screen greys out two entries

// 1 when the on-game group of the options is shown (unnamed; see docs/unnamed_symbols.md).
extern int D_004A1A70;

// The options screen (retail vtable D_0046C7C0). Only the members used by decompiled code are declared.
class cFEStateOptions : public cFEState {
public:
    cFEStateOptions(cUIEngine* engine, bool resetSelection);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onCreateScreen();

    /* 0x48 */ bool mbToSaveOptionScreen;
    /* 0x4C */ bool mbLetFrameGo;
    /* 0x50 */ char Unknown50[0x4]; // retail allocates 0x54 bytes
};

#endif /* FE_FESTATEOPTIONS_H */
