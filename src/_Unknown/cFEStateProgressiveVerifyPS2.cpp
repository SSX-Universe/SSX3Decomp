#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#endif
#include "main/loadscreens.h"
#include "fe/festatememcard.h"
#include "render/graphicsman.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

// The display mode confirmation after the start screen's progressive scan question.

// The implicit destructor (#pragma implementation of main/loadscreens.h).
INCLUDE_ASM("_Unknown/cFEStateProgressiveVerifyPS2", _$_28cFEStateProgressiveVerifyPS2);

INCLUDE_ASM("_Unknown/cFEStateProgressiveVerifyPS2", onCreateScreen__28cFEStateProgressiveVerifyPS2);
#ifdef SKIP_ASM
// Says which mode is on, with only a "continue" answer; progressive scan has 300 frames to be confirmed.
void cFEStateProgressiveVerifyPS2::onCreateScreen()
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
#endif

INCLUDE_ASM("_Unknown/cFEStateProgressiveVerifyPS2", onUpdate__28cFEStateProgressiveVerifyPS2);
#ifdef SKIP_ASM
// When the time runs out on progressive scan, goes back to interlaced.
void cFEStateProgressiveVerifyPS2::onUpdate()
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
        D_004A5B80->SetDTV(false);
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateProgressiveVerifyPS2", onWidgetEvent__28cFEStateProgressiveVerifyPS2P8cUIThingUi);
#ifdef SKIP_ASM
// "Continue" goes on to the memory card check.
void cFEStateProgressiveVerifyPS2::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == 5 && widget->getHashName() == GetHashValue32("yes")) {
        cUIState* state = new ("cFEStateMemCard", 0, 0) cFEStateMemCard(getEngine());
        getEngine()->getStateStack()->push(state);
    }
}
#endif

INCLUDE_ASM("_Unknown/cFEStateProgressiveVerifyPS2", onWidgetMenu__28cFEStateProgressiveVerifyPS2P7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateProgressiveVerifyPS2::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == 6 ? 0x101 : 0;
}
#endif
