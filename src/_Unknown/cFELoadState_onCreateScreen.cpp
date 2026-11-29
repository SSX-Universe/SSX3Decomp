#include "common.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "bx/hashname.h"
#include "fe/festateload.h"

INCLUDE_ASM("_Unknown/cFELoadState_onCreateScreen", onCreateScreen__12cFELoadState);
#ifdef SKIP_ASM
// Multiplayer loads two players at once on its own screen.
void cFELoadState::onCreateScreen()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("103MPStat"), 0);
        if (mpScreen) {
            mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
            InitwidgetMultiP(0);
            InitwidgetMultiP(1);
        }
    } else {
        mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("100QPStat"), 0);
        if (mpScreen) {
            mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        }
    }
}
#endif
