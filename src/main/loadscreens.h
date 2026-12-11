#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "_Unknown/cAppModule.h"
#include "fe/fadescreen.h"
#include "argb.h"

class cUIEngine;

// The base of the load screens (PSP cLoadScreen, size 0x10; retail vtable _vt$11cLoadScreen). cFELoadScreen's
// vtable keeps its loseFocus. Its loseFocus (slot 4) and update (slot 6) wrap cFadeScreen's.
class cLoadScreen : public cFadeScreen {
public:
    cLoadScreen() { mpUI = 0; }
    virtual ~cLoadScreen() {}
    bool loseFocus(); // cFadeScreen::loseFocus once the load is complete
    void update();

    /* 0x0C */ cUIEngine* mpUI; // PSP name
};

// The loading screen shown before a game (retail vtable _vt$18cPreGameLoadScreen). Only the members used by decompiled code
// are declared.
class cPreGameLoadScreen : public cAppModule {
public:
    cPreGameLoadScreen();
    virtual ~cPreGameLoadScreen();
    void load(); // empty override of cAppModule::load (PSP vtable slot)
    bool loseFocus();
    void update();
    bool render();

    // vtable pointer at 0x0
    /* 0x4 */ bool ending;
};

// The loading screen shown before the front end.
class cPreFELoadScreen : public cAppModule {
public:
    cPreFELoadScreen();
    virtual ~cPreFELoadScreen();
    void load(); // empty override of cAppModule::load (PSP vtable slot)
    void update();
    bool loseFocus();
    bool render();

    // vtable pointer at 0x0
    /* 0x4 */ bool ending;
};

class cGameLoadScreen;

// The game loading screen's states (allocation tags; their methods aren't placed yet). Each is a cUIState of
// the screen's own UI engine.
// Leaving the lodge for a free ride or a time challenge. Size 0x48.
class cGameLoadStateOutLodge : public cUIState {
public:
    cGameLoadStateOutLodge(cUIEngine* engine) : cUIState(engine) {}
    virtual ~cGameLoadStateOutLodge();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* widget); // empty in retail
};

// Going to a world circuit event. Size 0x48.
class cGameLoadStateConquer : public cUIState {
public:
    cGameLoadStateConquer(cUIEngine* engine) : cUIState(engine) {}
    virtual ~cGameLoadStateConquer();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* widget); // empty in retail
};

// The loading screen shown while the game loads (retail vtable 0x0047D788). Only the members used by
// decompiled code are declared. Size 0x18.
class cGameLoadScreen : public cLoadScreen {
public:
    cGameLoadScreen()
    {
        mTexID[0] = 0;
        mTexID[1] = 0;
    }
    virtual void load();
    void gainFocus();
    void loadTexture(int kind); // kind is unused here
    int getTexttureID(int index) { return mTexID[index]; } // named after cFELoadScreen::getTexttureID (PSP); no caller
    void purge();
    bool loseFocus();
    void update();
    bool render();

    /* 0x10 */ int mTexID[2];
};

// The "loading" text that fades in and out. Only the members used by decompiled code are declared.
class cLoadIndicator {
public:
    cLoadIndicator() : phase(0.0f), alpha(0.0f), locale(0) { colour = tARGB(1.0f, 1.0f, 1.0f, 1.0f); }
    bool istransparent() const { return alpha == 0.0f; }
    void update();
    void render();
    void fadeout()
    {
        alpha -= 1.0f / 12.0f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
    }
    void fadein()
    {
        alpha += 1.0f / 12.0f;
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
    }

    /* 0x0 */ float phase;
    /* 0x4 */ float alpha;
    /* 0x8 */ unsigned int locale;
    /* 0xC */ tARGB colour; // PSP 0x10
};

// Which start screen to show (PSP names).
enum eStartScreenType {
    eStartScreen_Legal = 0,
    eStartScreen_LoadCtrl = 1,
    eStartScreen_Progressive = 2,
    eStartScreen_NUMS = 3,
};

// The start screen's progressive-scan prompt state (allocation tag; its methods aren't placed yet). Size 0x48.
class cFEStateProgressive : public cUIState {
public:
    cFEStateProgressive(cUIEngine* engine) : cUIState(engine) {}
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item); // 0x101 for event 6
};

// Confirms a display mode switch (allocation tag "cFEStateProgressiveVerifyPS2"; retail vtable 0x0047DA58).
// Size 0x50. Unless it is confirmed in time, a switch to progressive scan goes back to interlaced.
class cFEStateProgressiveVerifyPS2 : public cUIState {
public:
    cFEStateProgressiveVerifyPS2(cUIEngine* engine, bool interlaced) : cUIState(engine) { mInterlaced = interlaced; }
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item); // 0x101 for event 6

    // Descriptive names (no PSP or prototype names).
    /* 0x48 */ char mInterlaced; // the mode now shown (a byte, unlike the 4-byte bools)
    /* 0x4C */ int mTimer;       // frames left to confirm progressive scan
};

class cStartScreen : public cLoadScreen {
public:
    cStartScreen(eStartScreenType type);
    virtual ~cStartScreen() {}
    virtual void load();
    void purge();
    bool loseFocus();
    void gainFocus();
    void update();
    bool render();

    /* 0x10 */ int SplashTexID;
    /* 0x14 */ int DisplayTicks;
    /* 0x18 */ eStartScreenType meStartScreen_type;
};

class cFELoadScreen;

// The front end's loading screen (retail vtable 0x0047D740). PSP names (the PSP puts the engine in the cLoadScreen
// base); size 0x1C.
class cFELoadScreen : public cLoadScreen {
public:
    cFELoadScreen()
    {
        mTexID[0] = 0;
        mTexID[1] = 0;
    }
    virtual ~cFELoadScreen() {}
    virtual void load();
    // PSP names; the retail vtable (0x0047D740) has them in cAppModule's purge, gainFocus, update and render slots.
    void purge();
    void gainFocus();
    void update();
    bool render();
    // Loads the screen's pictures for kind 1 (hint) or 2 (plain) (unnamed; see docs/unnamed_symbols.md).
    void loadTexture(int kind); // PSP name (loadTexture(void) there; the PS2 takes the kind)
    int getTexttureID(int index) { return mTexID[index]; } // PSP name (its spelling); no caller

    /* 0x10 */ int mTexID[2];
    /* 0x18 */ int SplashTexID;
};

// The first loading screen, shown while the application loads. Only the members used by decompiled code
// are declared.
class cInitLoadScreen : public cAppModule {
public:
    cInitLoadScreen()
    {
        progressive = false;
        ending = false;
    }
    virtual ~cInitLoadScreen();
    void load();
    void update();
    bool render();
    bool loseFocus();
    void setProgressive() { progressive = true; } // unnamed (no caller)

    // vtable pointer at 0x0
    /* 0x4 */ bool progressive;
    /* 0x8 */ bool ending;
};

// The bodies have string literals, which would put a copy of them into .rodata of every file that includes this
// header, so the real build (which links every function from asm) only gets the declarations
// (docs/data_sections.md). The out-of-line copies are in inline/loadscreens_2453F0.
#ifdef SKIP_ASM
#include "be/be.h"
#include "be/beintplayer.h"
#include "fe/festatememcard.h"
#include "render/graphicsman.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "bx/appman.h"
#include "util/bxustr.h"
#include <stdio.h>

inline cGameLoadStateOutLodge::~cGameLoadStateOutLodge() {}

inline void cGameLoadStateOutLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("118loadoutlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}

inline void cGameLoadStateOutLodge::onWidgetCreate(cUIThing* widget) {}

// Shows the load progress as a percentage.
inline bool cGameLoadStateOutLodge::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}

inline cGameLoadStateConquer::~cGameLoadStateConquer() {}

// Shows the controller layout of the first player's mapping (0 is the default, otherwise pro).
inline void cGameLoadStateConquer::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("110ctrl_load"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    const char* defaultCtrl = "CtrlPS2_default";
    const char* proCtrl = "CtrlPS2_pro";
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int mapping = players->getControllerMapping(0);
    cUIThing* thing;
    thing = mpScreen->getObjectByHashName(GetHashValue32(defaultCtrl));
    if (thing) {
        thing->setVisible(mapping == 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("default text"));
    if (thing) {
        thing->setVisible(mapping == 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32(proCtrl));
    if (thing) {
        thing->setVisible(mapping != 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("pro text"));
    if (thing) {
        thing->setVisible(mapping != 0);
    }
}

inline void cGameLoadStateConquer::onWidgetCreate(cUIThing* widget) {}

// Shows the load progress as a percentage.
inline bool cGameLoadStateConquer::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}

// Says which mode is on, with only a "continue" answer; progressive scan has 300 frames to be confirmed.
inline void cFEStateProgressiveVerifyPS2::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("supopup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title")));
    if (title) {
        if (!mInterlaced) {
            title->setAsciiString("The display mode has been switched to Progressive Mode.");
        } else {
            title->setAsciiString("The display mode has been set to interlaced mode.");
        }
    }
    cUIText* yes = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("yes")));
    if (yes) {
        yes->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
    }
    cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("no"));
    if (no) {
        no->setVisible(false);
        no->setStatic(true);
    }
    mTimer = 300;
}

// When the time runs out on progressive scan, goes back to interlaced.
inline void cFEStateProgressiveVerifyPS2::onUpdate()
{
    if (mTimer != 0 && --mTimer == 0 && !mInterlaced) {
        mInterlaced = true;
        cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title")));
        if (title) {
            if (!mInterlaced) {
                title->setAsciiString("The display mode has been switched to Progressive Mode.");
            } else {
                title->setAsciiString("The display mode has been set to interlaced mode.");
            }
        }
        cUIText* yes = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("yes")));
        if (yes) {
            yes->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
        }
        cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("no"));
        if (no) {
            no->setVisible(false);
            no->setStatic(true);
        }
        GrMan->SetDTV(false);
    }
    cUIState::onUpdate();
}

// "Continue" goes on to the memory card check.
inline void cFEStateProgressiveVerifyPS2::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == cUIState::kONNEXT && widget->getHashName() == GetHashValue32("yes")) {
        cUIState* state = new ("cFEStateMemCard", 0, 0) cFEStateMemCard(getEngine());
        getEngine()->getStateStack()->push(state);
    }
}

inline int cFEStateProgressiveVerifyPS2::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == cUIMenu::kONNEXT ? 0x101 : 0;
}
#endif


// Out-of-line copies in inline/loadscreens_245228 (#pragma implementation).

inline int cFEStateProgressive::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == cUIMenu::kONNEXT ? 0x101 : 0;
}
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
inline void cFEStateProgressive::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("supopup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title")));
    if (title) {
        title->setAsciiString("Do you want to display the game in Progressive Mode?");
    }
}

// "yes" switches to progressive scan; either answer opens the confirmation.
inline void cFEStateProgressive::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == cUIState::kONNEXT) {
        if (widget->getHashName() == GetHashValue32("yes")) {
            cUIState* verify = new ("cFEStateProgressiveVerifyPS2", 0, 0) cFEStateProgressiveVerifyPS2(getEngine(), false);
            getEngine()->getStateStack()->push(verify);
            GrMan->SetDTV(true);
        } else {
            cUIState* verify = new ("cFEStateProgressiveVerifyPS2", 0, 0) cFEStateProgressiveVerifyPS2(getEngine(), true);
            getEngine()->getStateStack()->push(verify);
        }
    }
}
#endif

#endif /* MAIN_LOADSCREENS_H */
