#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "common.h"
#include "_Unknown/cAppModule.h"
#include "fe/fadescreen.h"
#include "argb.h"

// The loading screen shown before a game (retail vtable _vt$18cPreGameLoadScreen). Only the members used by decompiled code
// are declared.
class cPreGameLoadScreen : public cAppModule {
public:
    cPreGameLoadScreen();
    virtual ~cPreGameLoadScreen();

    // vtable pointer at 0x0
    /* 0x4 */ bool ending;
};

// The loading screen shown before the front end.
class cPreFELoadScreen : public cAppModule {
public:
    cPreFELoadScreen();
    virtual ~cPreFELoadScreen();
    void update();

    // vtable pointer at 0x0
    /* 0x4 */ bool ending;
};

// The loading screen shown while the game loads. Only the members used by decompiled code are declared.
class cGameLoadScreen : public cAppModule {
public:
    void gainFocus();
    void loadTexture();

    /* 0x04 */ char Unknown04[0xC];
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

// A start-up screen (PSP layout). Size 0x1C.
class cStartScreen : public cFadeScreen {
public:
    cStartScreen(eStartScreenType type);
    virtual ~cStartScreen();

    /* 0x0C */ int Unknown0C; // the ctor zeroes it
    /* 0x10 */ int SplashTexID;
    /* 0x14 */ int DisplayTicks;
    /* 0x18 */ eStartScreenType meStartScreen_type;
};

// The front end's loading screen (retail vtable 0x0047D740). PSP names; size 0x1C.
class cFELoadScreen : public cFadeScreen {
public:
    cFELoadScreen()
    {
        mTexID[0] = 0;
        mTexID[1] = 0;
        SplashTexID = 0;
    }
    virtual ~cFELoadScreen();

    /* 0x0C */ int mTexID[2]; // 0x10 in the PSP build
    /* 0x14 */ int SplashTexID;
    /* 0x18 */ char Unknown18[0x4];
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

    // vtable pointer at 0x0
    /* 0x4 */ bool progressive;
    /* 0x8 */ bool ending;
};

#endif /* MAIN_LOADSCREENS_H */
