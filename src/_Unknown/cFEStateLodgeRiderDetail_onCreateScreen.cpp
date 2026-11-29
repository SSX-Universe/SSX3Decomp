#include "common.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "bx/hashname.h"
#include "fe/festatelodgeriderdetail.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cFEStateLodgeRiderDetail_onCreateScreen", onCreateScreen__24cFEStateLodgeRiderDetail);
#ifdef SKIP_ASM
void cFEStateLodgeRiderDetail::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("155rider_details_conquer"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mbCheatCharEnable = true;
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = player->getPlayerCharID(mUserNum);
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    if (reward->getNumOwnedCheatChars(mUserNum, character) == 0) {
        mbCheatCharEnable = false;
    }
}
#endif
