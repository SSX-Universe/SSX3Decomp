#include "common.h"
#include "fe/festateoptions.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_001DEA20", onCreateScreen__19cFEPopupOptionReset);
#ifdef SKIP_ASM
void cFEPopupOptionReset::onCreateScreen()
{
    mHashName = GetHashValue32("111resetopts");
    mpScreen = getEngine()->addScreenByHashName(this, mHashName, 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
