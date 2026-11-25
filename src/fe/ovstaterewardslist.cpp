#include "common.h"
#include "bx/hashname.h"
#include "fe/ovstaterewardslist.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("fe/ovstaterewardslist", onCreateScreen__19cOVStateRewardsList);
#ifdef SKIP_ASM
void cOVStateRewardsList::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("rewardslist"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_RODATA("fe/ovstaterewardslist", D_004704B8);

