#include "common.h"
#include "bx/hashname.h"
#include "fe/festateselectmultiplayermode.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cFEStateSelectMultiplayerMode_onCreateScreen", onCreateScreen__29cFEStateSelectMultiplayerMode);
#ifdef SKIP_ASM
void cFEStateSelectMultiplayerMode::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("86sel_multi"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
