#ifndef FE_FELOADHINTSTATE_H
#define FE_FELOADHINTSTATE_H

#pragma interface

#include "ui/uistate.h"

class cFELoadScreen;

// The hints shown while the front end loads. Only the parts used by decompiled code are declared.
class cFELoadHintState : public cUIState {
public:
    cFELoadHintState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cFELoadScreen::load
    virtual ~cFELoadHintState();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onWidgetCreate(cUIThing* widget); // empty in retail

    /* 0x48 */ cFELoadScreen* mpParentModule;
};

// The bodies have string literals, which would put a copy of them into .rodata of every file that includes this
// header, so the real build (which links every function from asm) only gets the declarations
// (docs/data_sections.md). The out-of-line copies are in inline/loadscreens_2453F0.
#ifdef SKIP_ASM
#include "main/loadscreens.h"
#include "ui/uiicon.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "bx/appman.h"
#include "util/bxustr.h"
#include <stdio.h>

inline cFELoadHintState::~cFELoadHintState() {}

inline void cFELoadHintState::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("101QPMPHints"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    // Each load shows the next hint. The strings are numbered from 1.
    static char hintIndex;
    int hint = hintIndex + 1;
    if (hint == 12) {
        hintIndex++;
        hint = hintIndex + 1;
    }
    char title[0x40];
    char body[0x40];
    sprintf(title, "kT_FEHINTTitle%d", hint);
    sprintf(body, "kT_FEHINTDES%d", hint);
    hintIndex = (hintIndex + 1) % 15;

    cUIText* titleText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("hint title")));
    if (titleText) {
        titleText->setUnicodeStringByID(GetHashValue32(title));
    }
    cUIText* bodyText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("hint body")));
    if (bodyText) {
        bodyText->setUnicodeStringByID(GetHashValue32(body));
    }
    cUIIcon* bitmap = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0000")));
    if (bitmap && mpParentModule && mpParentModule->mTexID[0]) {
        bitmap->setTexture(mpParentModule->mTexID[0]);
    }
}

// Shows the load progress as a percentage.
inline bool cFELoadHintState::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}

inline void cFELoadHintState::onWidgetCreate(cUIThing* widget) {}
#endif

#endif /* FE_FELOADHINTSTATE_H */
