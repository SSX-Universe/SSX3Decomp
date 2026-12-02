#ifndef FE_OVSTATES_H
#define FE_OVSTATES_H

#include "common.h"
#include "ui/uistate.h"
#include <string.h>

class cUIThing;

// The PDA overlay's template. Only what decompiled code uses is declared.
class cPDATemplate : public cUIState {
public:
    cPDATemplate(cUIEngine* engine) : cUIState(engine) {}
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
enum tOVStateEnum {
    kOVSTATE_NULL = 0,
};

// A time in seconds as text (unnamed).
char* func_0020A1A8(int time);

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
    static void triggerOverlay(tOVStateEnum state);
    // Unnamed (see docs/unnamed_symbols.md): opens the pause menu (tells the other console in a network game).
    static void func_0020CA10();
    static void setStatus(tOVManagerStatus status) { mStatus = status; }

    static cPDATemplate* mpPDATemplate;
    static tOVManagerStatus mStatus; // gp-0x9F4
    static int mIsPauseDialog; // PSP name (a bool there); a word on the PS2, gp-0x9E8
    static int mMiscData; // PSP name, by the PSP statics' order: gotoNextOverlay switches on it
};

// An overlay (in-game menu) state. Members from the PSP build (bools are 4 bytes on the PS2). Only what
// decompiled code uses is declared.
class cOVState : public cUIState {
public:
    virtual ~cOVState() {} // inline: derived destructors expand it
    cOVState() {} // for the derived classes whose constructors aren't declared yet
    cOVState(cUIEngine* engine, tOVStateEnum id) : cUIState(engine)
    {
        mOVID = id;
        mDoneTransition = false;
        mAllowPauseMenu = false;
        mRemovePDA = false;
        strcpy(mszChatBuff, " ");
    }
    void onWidgetEvent(cUIThing* widget, unsigned int event);
    void onCreateScreen();
    void onDestroyScreen();
    void triggerTextFade(char* pTextName, char* pAnimName);
    // Adds a chat line from the other console to the chat window; true when one arrived (unnamed).
    bool func_0020A4E0();
    virtual void onRender2D();
    virtual void onUpdate();
    virtual bool allowPauseMenu(); // slot 25

    /* 0x48 */ bool mDoneTransition;
    /* 0x4C */ bool mAllowPauseMenu;
    /* 0x50 */ bool mRestoreCutSceneMode;
    /* 0x54 */ bool mRemovePDA;
    /* 0x58 */ char mszChatBuff[64]; // PSP 0x4C, 63 chars
    /* 0x98 */ tOVStateEnum mOVID;   // PSP 0x8C
};

// The yes/no dialog overlay. Only what decompiled code uses is declared.
class cOVTemplate_Dialog : public cOVState {
public:
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    /* 0x9C */ int mDialogType; // PSP 0x90
};

// An overlay with no state of its own (name from the July 17 prototype). Only what decompiled code uses is
// declared.
class cOVTemplate_Simple : public cOVState {
public:
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
};

// The replay overlay. Only what decompiled code uses is declared.
class cOVState_REPLAY : public cOVState {
public:
    virtual ~cOVState_REPLAY();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* thing);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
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
    virtual ~cOVState_TOPTIMES();
    virtual void onWidgetCreate(cUIThing* thing);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void handleNext(cUIThing* thing); // slot 26 (+0xD0)
    virtual void onGainFocus(cUIState* previous);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    /* 0x9C */ int mTopTimesFlow;          // PSP 0x90
    /* 0xA0 */ bool mIsNextScreenPending;  // PSP 0x94
};

#endif /* FE_OVSTATES_H */
