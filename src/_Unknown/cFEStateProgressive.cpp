#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#endif
#include "main/loadscreens.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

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

INCLUDE_ASM("_Unknown/cFEStateProgressive", onWidgetMenu__19cFEStateProgressiveP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateProgressive::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == 6 ? 0x101 : 0;
}
#endif
