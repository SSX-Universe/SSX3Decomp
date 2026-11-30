#include "common.h"
#include "fe/festateeventselect.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cFEStateEventSelect_onCreateScreen", onCreateScreen__19cFEStateEventSelect);

#ifdef SKIP_ASM
void cFEStateEventSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("Map"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32("femap_template"), 0);
    if (screen) {
        screen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUITemplate_MAP::mMapStyle = kMAPSTYLE_FE_SELECTPEAKEVENT;
    mMap.onCreateScreen(mpScreen, this);
}
#endif
