#ifndef FE_FESTATECREDITS_H
#define FE_FESTATECREDITS_H

// The inline default constructor has an out-of-line copy in src/inline/festatecredits_1DE4B0.cpp (#pragma
// implementation).
#pragma interface

#include "common.h"
#include "fe/festate.h"

class cUIIcon;
class cUITextScroll;

// The credits screen. PSP names; only the members used by decompiled code are declared.
class cFEStateCredits : public cFEState {
public:
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);

    /* 0x48 */ cUIThing* mpWidget;
    /* 0x4C */ float mYpos;
    /* 0x50 */ float mDeltaY;
    /* 0x54 */ int mMaxLines;
    /* 0x58 */ cUIIcon* mpDolbyIcon;
    /* 0x5C */ cUITextScroll* mpTextScroll;
};

// The scrolling credits text state (the retail name; the screen is set up by cFEStateCredits). Only what
// decompiled code uses is declared.
class cFEOptionsCredits : public cFEState {
public:
    // No engine; retail has an out-of-line copy (inline/festatecredits_1DE4B0) and no known caller.
    cFEOptionsCredits() {}
    cFEOptionsCredits(cUIEngine* engine);
    virtual ~cFEOptionsCredits();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onUpdate();
    virtual void onRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    // PSP names and layout (cFEStateCredits there).
    /* 0x48 */ cUIThing* mpWidget;
    /* 0x4C */ float mYpos;
    /* 0x50 */ float mDeltaY;
    /* 0x54 */ int mMaxLines;
    /* 0x58 */ cUIIcon* mpDolbyIcon;         // shown on the "~" line, hidden when no line asks for it
    /* 0x5C */ cUITextScroll* mpTextScroll;  // the credits lines
    /* 0x60 */ int mPixelOffset; // advanced by mPixelDelta every update; starts at -100
    /* 0x64 */ int mPixelDelta;  // up and down change it within -8..8
};

#endif /* FE_FESTATECREDITS_H */
