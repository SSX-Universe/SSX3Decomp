#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "common.h"
#include "_Unknown/cAppModule.h"

// The loading screen shown before a game (retail vtable D_0047D8A8). Only the members used by decompiled code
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

    // vtable pointer at 0x0
    /* 0x4 */ bool ending;
};

// The loading screen shown while the game loads. Only the members used by decompiled code are declared.
class cGameLoadScreen : public cAppModule {
public:
    void gainFocus();
};

// The "loading" text that fades in and out. Only the members used by decompiled code are declared.
class cLoadIndicator {
public:
    bool istransparent() const { return alpha == 0.0f; }
    void update();
    void render();

    /* 0x0 */ float phase;
    /* 0x4 */ float alpha;
};

// The first loading screen, shown while the application loads. Only the members used by decompiled code
// are declared.
class cInitLoadScreen : public cAppModule {
public:
    virtual ~cInitLoadScreen();
    void load();
    bool render();
    bool loseFocus();

    // vtable pointer at 0x0
    /* 0x4 */ bool progressive;
    /* 0x8 */ bool ending;
};

#endif /* MAIN_LOADSCREENS_H */
