#include "common.h"
#include "fe/fepopupscreenpos.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_001DEE10", onCreateScreen__17cFEPopupScreenPos);
#ifdef SKIP_ASM
// Shows the screen position screen and starts from the current horizontal and vertical offsets.
void cFEPopupScreenPos::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("24screen_position"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        mHashName = GetHashValue32("24screen_position");
    }
    cBEOptionInterface* options =
        static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(4)));
    mX = options->getOptions().iHzDelta;
    mY = options->getOptions().iVtDelta;
}
#endif
