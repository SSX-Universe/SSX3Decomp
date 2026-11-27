#include "common.h"
#include "bx/hashname.h"
#include "fe/ovstaterewardslist.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "be/be.h"
#include "be/beintreward.h"

INCLUDE_ASM("fe/ovstaterewardslist", onCreateScreen__16cOVState_REWARDS);
#ifdef SKIP_ASM
void cOVState_REWARDS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("62reward_list"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();

    mItemSize = 0;
    checkRewardList(0, -1);
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu0000")));
    if (menu) {
        menu->setWrap(false);
        if (menu->mScrollItemNum < mItemSize) {
            menu->setScrollableMenu(mItemSize);
        } else {
            menu->mDisableDirSound = true;
        }
    }
    hideObjSafe("up");
    hideObjSafe("down");
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", onGainFocus__16cOVState_REWARDSP8cUIState);
#ifdef SKIP_ASM
void cOVState_REWARDS::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    updateMenu(0);
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", onWidgetEvent__16cOVState_REWARDSP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_REWARDS::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == 5) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))->clearUserAwards();
    }
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", onWidgetMenu__16cOVState_REWARDSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_REWARDS::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    switch (event) {
    case 4:
        updateMenu(value);
        return 1;
    case 7:
    case 8:
    case 9:
        return 0;
    case 2:
    case 3:
        if (mItemSize < 10) {
            return 0;
        }
        break;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", checkRewardList__16cOVState_REWARDSPUsi);

INCLUDE_ASM("fe/ovstaterewardslist", updateMenu__16cOVState_REWARDSi);

INCLUDE_ASM("fe/ovstaterewardslist", onGainTransition__16cOVState_REWARDSb);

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

