#include "common.h"
#include "fe/festatebonusmaterial.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateBonusMaterial_onCreateScreen", onCreateScreen__21cFEStateBonusMaterial);
#ifdef SKIP_ASM
void cFEStateBonusMaterial::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("146Bonusmat"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
