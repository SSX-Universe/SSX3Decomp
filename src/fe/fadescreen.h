#ifndef FE_FADESCREEN_H
#define FE_FADESCREEN_H
#pragma interface

#include "common.h"
#include "_Unknown/cAppModule.h"

// A front-end screen that fades in and out. Only the members used by decompiled code are declared.
class cFadeScreen : public cAppModule {
public:
    cFadeScreen();
    ~cFadeScreen() {}
    bool loseFocus();
    void update();
    int drawFade(); // nonzero while the fade hides the screen

    /* 0x04 */ float FadeTimer;
    /* 0x08 */ int IsEnding; // bool in the PSP build
};

#endif /* FE_FADESCREEN_H */
