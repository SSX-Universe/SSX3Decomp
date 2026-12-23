#ifndef FE_OVSTATES_H
#define FE_OVSTATES_H
#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "main/gamestate.h"
#include <string.h>

class cUIThing;

// The PDA overlay's template. Only what decompiled code uses is declared.
class cPDATemplate : public cUIState {
public:
    cPDATemplate(cUIEngine* pEngine) : cUIState(pEngine) {}
    virtual void onCreateScreen();
};

// What the overlay manager does next (PSP values).
enum tOVManagerStatus {
    kOVSTATUS_IDLE = 0,
    kOVSTATUS_GOTONEXT = 1,
    kOVSTATUS_EXIT = 2,
    kOVSTATUS_PURGENORMAL = 3,
    kOVSTATUS_GOTOMAP = 4,
};

// Which overlay state to show. Only the PSP's null value is declared (the PS2 values aren't confirmed).
// The overlay states (PS2 values: triggerOverlay creates one overlay class per value). The PSP numbers them
// differently and lacks MESSAGECENTER and the unnamed ones; their names follow the overlay classes.
enum tOVStateEnum {
    kOVSTATE_NULL = 0,
    kOVSTATE_PAUSE_COMPETE = 1,
    kOVSTATE_PAUSE_BIGCHAL = 2,
    kOVSTATE_PAUSE_FREERIDE = 3,
    kOVSTATE_PAUSE_SPOKE = 4,
    kOVSTATE_PAUSE_QUICKPLAY = 5,
    kOVSTATE_PAUSE_ONLINE = 6,
    kOVSTATE_PAUSE_OPTIONS = 7,
    kOVSTATE_HEAT_PREEVENT = 8,
    kOVSTATE_Unknown472778 = 9,
    kOVSTATE_HEAT_STANDINGS = 10,
    kOVSTATE_FINAL_STANDINGS = 11,
    kOVSTATE_Unknown473E00 = 12,
    kOVSTATE_Unknown473D28 = 13,
    kOVSTATE_Unknown474B80 = 14,
    kOVSTATE_TOPTIMES = 15,
    kOVSTATE_REWARDS = 16,
    kOVSTATE_REPLAY = 17,
    kOVSTATE_SAVEREPLAY = 18,
    kOVSTATE_SAVEOPTIONS = 19,
    kOVSTATE_Unknown4725C8 = 20,
    kOVSTATE_Unknown4726A0 = 21,
    kOVSTATE_Unknown473ED8 = 22,
    kOVSTATE_RESTART = 23,
    kOVSTATE_QUIT = 24,
    kOVSTATE_RESTARTCHALLENGE = 25,
    kOVSTATE_QUITCHALLENGE = 26,
    kOVSTATE_QUITCOMPETITION = 27,
    kOVSTATE_GIVEUP = 28,
    kOVSTATE_BIGCHALLENGE_START = 29,
    kOVSTATE_BIGCHALLENGE_FAIL = 30,
    kOVSTATE_ENTERLODGE = 31,
    kOVSTATE_MAP = 32,
    kOVSTATE_TRANSPORT = 33,
    kOVSTATE_MESSAGECENTER = 34,
    kOVSTATE_Unknown473C50 = 35,
    kOVSTATE_PROFILE = 36,
    kOVSTATE_AUTOSAVE = 37,
    kOVSTATE_SAVEPROMPT = 38,
    kOVSTATE_PAUSE_ONLINE_ERROR = 39,
    kOVSTATE_Unknown473248 = 40,
};

class cKeyboardPopup;

// A time in seconds as text (unnamed).
char* getTimeString(int time); // PSP name

// Manages the overlay states. Its unit isn't split yet; only what decompiled code uses is declared.
class cOVStateManager {
public:
    static void gotoNextOverlay(); // PSP name
    static bool replayOverlayActive(); // PSP name
    static bool pauseOverlayActive();  // PSP name
    static bool allowPauseMenu();      // PSP name
    static void triggerFinishOverlay(); // PSP name
    static int getResultsOverlay(int unknown, int unknown2); // PSP name
    static void update(); // PSP name
    static void addPDATemplate();
    static void removePDATemplate();
    static void gotoOverlay(eGFState state); // PSP name
    static void triggerOverlay(tOVStateEnum state);
    // Unnamed (see docs/unnamed_symbols.md): builds an overlay like triggerOverlay and pushes it as a popup.
    static void pushOverlay(tOVStateEnum state);
    // Unnamed (see docs/unnamed_symbols.md): opens the pause menu (tells the other console in a network game).
    static void openPauseMenu();
    static void setStatus(tOVManagerStatus status) { mStatus = status; }

    static cPDATemplate* mpPDATemplate;
    static tOVManagerStatus mStatus; // gp-0x9F4
    static bool mShowPeakPassOverlay; // PSP name; gp-0x9EC
    static int mIsPauseDialog; // PSP name (a bool there); a word on the PS2, gp-0x9E8
    static int mMiscData; // PSP name, by the PSP statics' order: gotoNextOverlay switches on it
};

// An overlay (in-game menu) state. Members from the PSP build (bools are 4 bytes on the PS2). Only what
// decompiled code uses is declared.
class cOVState : public cUIState {
public:
    virtual ~cOVState() {} // inline: derived destructors expand it
    cOVState() : cUIState(0) {} // the out-of-line copy passes no engine
    // Retail built the front end as unity translation units: all of fe has only two copies of this " "
    // (D_004A1390 and D_004A2088, each loaded by lhu from many units). Built file by file, every includer would
    // emit its own copy into .sdata. The real build links every function from asm, so it only needs the
    // declaration; the objdiff build keeps the body (docs/data_sections.md).
#ifdef SKIP_ASM
    cOVState(cUIEngine* pEngine, tOVStateEnum id) : cUIState(pEngine)
    {
        mOVID = id;
        mDoneTransition = false;
        mAllowPauseMenu = false;
        mRemovePDA = false;
        strcpy(mszChatBuff, " ");
    }
#else
    cOVState(cUIEngine* pEngine, tOVStateEnum id);
#endif
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    void onCreateScreen();
    void onDestroyScreen();
    void triggerTextFade(char* objName, char* animName);
    // Adds a chat line from the other console to the chat window; true when one arrived (unnamed).
    bool onUpdate_HandleIncomingChat();
    virtual void onRender2D();
    virtual void onUpdate();
    virtual bool allowPauseMenu() { return mAllowPauseMenu; } // slot 25

    /* 0x48 */ bool mDoneTransition;
    /* 0x4C */ bool mAllowPauseMenu;
    /* 0x50 */ bool mRestoreCutSceneMode;
    /* 0x54 */ bool mRemovePDA;
    /* 0x58 */ char mszChatBuff[64]; // PSP 0x4C, 63 chars
    /* 0x98 */ tOVStateEnum mOVID;   // PSP 0x8C
};

// The yes/no dialog overlay (retail vtable 0x00474C58). Only what decompiled code uses is declared.
class cOVTemplate_Dialog : public cOVState {
public:
    cOVTemplate_Dialog(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVTemplate_Dialog() {}
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* pWidget);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void onUpdate() { cOVState::onUpdate(); }
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);

    /* 0x9C */ int mDialogType; // PSP 0x90
};

// The dialog overlays (PSP names). cOVStateManager::triggerOverlay builds them in the PSP's order, and the
// dialog types they set match the PSP constructors (RESTART 0, QUIT 1, GIVEUP 5, SAVEPROMPT 6). Retail vtables:
// RESTART 0x004749D0, QUIT 0x004748F8, RESTARTCHALLENGE 0x00474820, QUITCHALLENGE 0x00474748,
// QUITCOMPETITION 0x00474670, GIVEUP 0x00474598, SAVEPROMPT 0x004744C0.
class cOVState_RESTART : public cOVTemplate_Dialog {
public:
    cOVState_RESTART(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id) { mDialogType = 0; }
    virtual ~cOVState_RESTART() {}
};

class cOVState_QUIT : public cOVTemplate_Dialog {
public:
    cOVState_QUIT(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id) { mDialogType = 1; }
    virtual ~cOVState_QUIT() {}
    // Closes the dialog when the online game's pause timer runs out (the other dialogs keep the default).
    virtual void onUpdate();
};

class cOVState_RESTARTCHALLENGE : public cOVTemplate_Dialog {
public:
    cOVState_RESTARTCHALLENGE(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id)
    {
        mDialogType = 2;
    }
    virtual ~cOVState_RESTARTCHALLENGE() {}
};

class cOVState_QUITCHALLENGE : public cOVTemplate_Dialog {
public:
    cOVState_QUITCHALLENGE(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id)
    {
        mDialogType = 3;
    }
    virtual ~cOVState_QUITCHALLENGE() {}
};

class cOVState_QUITCOMPETITION : public cOVTemplate_Dialog {
public:
    cOVState_QUITCOMPETITION(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id)
    {
        mDialogType = 4;
    }
    virtual ~cOVState_QUITCOMPETITION() {}
};

class cOVState_GIVEUP : public cOVTemplate_Dialog {
public:
    cOVState_GIVEUP(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id) { mDialogType = 5; }
    virtual ~cOVState_GIVEUP() {}
};

class cOVState_SAVEPROMPT : public cOVTemplate_Dialog {
public:
    cOVState_SAVEPROMPT(cUIEngine* pEngine, tOVStateEnum id) : cOVTemplate_Dialog(pEngine, id) { mDialogType = 6; }
    virtual ~cOVState_SAVEPROMPT() {}
};

// An overlay with no virtual functions of its own besides its destructor (unnamed; retail vtable 0x00474B80).
// cOVStateManager::triggerOverlay builds it for state 0xE.
class cOVState_BASSSP_FINAL_FINISHOV : public cOVState {
public:
    cOVState_BASSSP_FINAL_FINISHOV(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_BASSSP_FINAL_FINISHOV() {}
};

// An overlay built by cOVStateManager::triggerOverlay for state 0x28 (unnamed; retail vtable 0x00473248, size
// 0xE4). Only what decompiled code uses is declared.
class cOVState_ONLINE_CHAT : public cOVState {
public:
    cOVState_ONLINE_CHAT() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_ONLINE_CHAT(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_ONLINE_CHAT();
    void onCreateScreen();
    bool onGainTransition(bool firstTime);
    void onUpdate();
    void onPopupEvent(cUIState* state, unsigned int event);
    void onWidgetEvent(cUIThing* widget, unsigned int event);
    // Adds a chat line with this player's name (local) or the other player's (unnamed).
    void addChatLine(const char* text, bool local); // descriptive name
    // Opens the keyboard with a title and starting text (unnamed).
    void openKeyboard(int unknown, const char* title, const char* input, bool password, int miscData, int maxChars);
    // Pushes the on-screen keyboard (unnamed).
    void pushKeyboard(int unknown, bool password, int miscData, int maxChars);

    /* 0x9C */ char mszChatText[0x40]; // a chat line from the other console
    /* 0xDC */ int Unknown0DC; // pushKeyboard's first argument
    /* 0xE0 */ cKeyboardPopup* mpKeyboard;
};

// An overlay with no state of its own (name from the July 17 prototype; retail vtable 0x00474D30). Only what
// decompiled code uses is declared.
class cOVTemplate_Simple : public cOVState {
public:
    cOVTemplate_Simple(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVTemplate_Simple() {}
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
};

// The replay overlay. Only what decompiled code uses is declared.
class cOVState_REPLAY : public cOVState {
public:
    cOVState_REPLAY(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_REPLAY() {}
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* pWidget);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual bool onInputBegin(cUIInput* pInput);
    virtual void onUpdate();
    void setupTicker();
    void setupCameraName();

    /* 0x9C */ bool mShowPopupMenu;  // PSP 0x90
    /* 0xA0 */ bool mTimeLineHidden; // PSP 0x91
    /* 0xA4 */ int mBottom_y;        // PSP 0x94
    /* 0xA8 */ int mBottom_ydiff;    // PSP 0x98
    /* 0xAC */ int mMinBottom_y;     // PSP 0x9C
    /* 0xB0 */ int mMaxBottom_y;     // PSP 0xA0
    /* 0xB4 */ bool mLoaded;         // PSP 0xA4
};

// The top times overlay. Only what decompiled code uses is declared.
class cOVState_TOPTIMES : public cOVState {
public:
    cOVState_TOPTIMES(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_TOPTIMES();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* pWidget);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void handleNext(cUIThing* pWidget); // slot 26 (+0xD0)
    virtual void onGainFocus(cUIState* pPrevState);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);

    /* 0x9C */ int mTopTimesFlow;          // PSP 0x90
    /* 0xA0 */ bool mIsNextScreenPending;  // PSP 0x94
};


// Out-of-line copies in inline/ovstates_221138 (#pragma implementation).

inline cOVState_TOPTIMES::~cOVState_TOPTIMES()
{
}


// Out-of-line copies in inline/ovstates_221408 (#pragma implementation).

inline cOVState_ONLINE_CHAT::~cOVState_ONLINE_CHAT()
{
}

// The overlay menus' option label names (fe/ovstates; unnamed global).
extern const char* kOverlayOptionLabelNames[10];

#endif /* FE_OVSTATES_H */
