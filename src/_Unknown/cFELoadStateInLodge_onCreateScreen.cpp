#include "common.h"
#include "bx/hashname.h"
#include "fe/feloadstateinlodge.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cFELoadStateInLodge_onCreateScreen", onCreateScreen__19cFELoadStateInLodge);
#ifdef SKIP_ASM
void cFELoadStateInLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("117loadinlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
