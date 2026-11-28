#include "common.h"
#include "fe/ovstateautosave.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cOVState_AUTOSAVE_onCreateScreen", onCreateScreen__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("122Autosave"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
}
#endif
