#include "common.h"
#include "fe/festatenethelppopup.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup_onCreateScreen", onCreateScreen__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("help_popup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
