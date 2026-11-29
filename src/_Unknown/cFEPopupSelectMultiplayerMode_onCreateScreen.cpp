#include "common.h"
#include "fe/fepopupmultiplayermode.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEPopupSelectMultiplayerMode_onCreateScreen", onCreateScreen__29cFEPopupSelectMultiplayerMode);
#ifdef SKIP_ASM
void cFEPopupSelectMultiplayerMode::onCreateScreen()
{
    setHashName(GetHashValue32("86multiplayermode"));
    mpScreen = getEngine()->addScreenByHashName(this, getHashName(), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
