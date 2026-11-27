#ifndef FE_FADESCREEN_H
#define FE_FADESCREEN_H

#include "common.h"
#include "_Unknown/cAppModule.h"

// A front-end screen that fades in and out. Only the members used by decompiled code are declared.
class cFadeScreen : public cAppModule {
public:
    cFadeScreen();
    ~cFadeScreen() {}
    int loseFocus();
    void update();

    /* 0x04 */ float FadeTimer;
    /* 0x08 */ int IsEnding; // bool in the PSP build
    /* 0x0C */ int Unknown0C; // cStartScreen clears it
};

#endif /* FE_FADESCREEN_H */
