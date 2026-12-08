#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#endif
#include "main/loadscreens.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "render/graphicsman.h"
#include "bx/memman.h"

// The start screen's progressive scan question (allocation tag "cFEStateProgressive"; retail vtable 0x0047CA18).

// The implicit destructor (#pragma implementation of main/loadscreens.h).
INCLUDE_ASM("_Unknown/cFEStateProgressive", _$_19cFEStateProgressive);

INCLUDE_ASM("_Unknown/cFEStateProgressive", onCreateScreen__19cFEStateProgressive);
#ifdef SKIP_ASM
void cFEStateProgressive::onCreateScreen()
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
#endif

INCLUDE_ASM("_Unknown/cFEStateProgressive", onWidgetEvent__19cFEStateProgressiveP8cUIThingUi);
#ifdef SKIP_ASM
// "yes" switches to progressive scan; either answer opens the confirmation.
void cFEStateProgressive::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == 5) {
        if (widget->getHashName() == GetHashValue32("yes")) {
            cUIState* verify = new ("cFEStateProgressiveVerifyPS2", 0, 0) cFEStateProgressiveVerifyPS2(getEngine(), false);
            getEngine()->getStateStack()->push(verify);
            D_004A5B80->SetDTV(true);
        } else {
            cUIState* verify = new ("cFEStateProgressiveVerifyPS2", 0, 0) cFEStateProgressiveVerifyPS2(getEngine(), true);
            getEngine()->getStateStack()->push(verify);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/cFEStateProgressive", onWidgetMenu__19cFEStateProgressiveP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateProgressive::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == 6 ? 0x101 : 0;
}
#endif
