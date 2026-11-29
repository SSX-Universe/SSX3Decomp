#include "common.h"
#include "fe/festatelegal.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateLegal_onCreateScreen", onCreateScreen__13cFEStateLegal);
#ifdef SKIP_ASM
void cFEStateLegal::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("122bAutosave"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mDisplayTicks = 0;
}
#endif
