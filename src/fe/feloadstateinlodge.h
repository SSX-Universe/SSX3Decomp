#ifndef FE_FELOADSTATEINLODGE_H
#define FE_FELOADSTATEINLODGE_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"

// The loading screen shown in the lodge (PSP name). Only what decompiled code uses is declared.
class cFELoadStateInLodge : public cUIState {
public:
    cFELoadStateInLodge(cUIEngine* engine) : cUIState(engine) {} // allocated by cFELoadScreen::load; size 0x48
    virtual ~cFELoadStateInLodge();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* widget); // July 17 name (empty in retail)
};

// The bodies have string literals, which would put a copy of them into .rodata of every file that includes this
// header, so the real build (which links every function from asm) only gets the declarations
// (docs/data_sections.md). The out-of-line copies are in inline/loadscreens_2453F0.
#ifdef SKIP_ASM
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "bx/appman.h"
#include "util/bxustr.h"
#include <stdio.h>

inline cFELoadStateInLodge::~cFELoadStateInLodge() {}

inline void cFELoadStateInLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("117loadinlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}

inline void cFELoadStateInLodge::onWidgetCreate(cUIThing* widget) {}

// Shows the load progress as a percentage.
inline bool cFELoadStateInLodge::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}
#endif

#endif /* FE_FELOADSTATEINLODGE_H */
