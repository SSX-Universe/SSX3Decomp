#include "common.h"
#include "bx/hashname.h"
#include "fe/ovstaterewardslist.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "argb.h"
#include "ui/uitext.h"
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
#ifdef SKIP_ASM
// The arrows' names, "up" and "down", in retail small data (splat leaves their address raw, so a literal
// of our own can't be compared).
extern const char D_004A2570[];
extern const char D_004A2578[];

// Fills the nine reward lines from the first one shown, and shows the arrows for the rest of the list.
void cOVState_REWARDS::updateMenu(int selection)
{
    char name[2] = "0";
    unsigned short text[200];
    for (int i = 0; i < 9; i++) {
        name[0] = '0' + i;
        checkRewardList(text, i + selection);
        cUIText* line = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (line) {
            line->setUnicodeString(text);
        }
        if (mItemSize < 10) {
            line->mStaticColour = tARGB(1.0f, 101.0f * (1.0f / 255.0f), 184.0f * (1.0f / 255.0f), 201.0f * (1.0f / 255.0f));
            line->setUseStaticColour(true);
            line->setStatic(true);
        }
    }
    // The PSP's hideObjSafe/showObjSafe, expanded here.
    if (selection == 0) {
        cUIThing* arrow = mpScreen->getObjectByHashName(GetHashValue32(D_004A2570));
        if (arrow) {
            arrow->setVisible(false);
        }
    } else {
        cUIThing* arrow = mpScreen->getObjectByHashName(GetHashValue32(D_004A2570));
        if (arrow) {
            arrow->setVisible(true);
        }
    }
    if (selection + 9 >= mItemSize) {
        cUIThing* arrow = mpScreen->getObjectByHashName(GetHashValue32(D_004A2578));
        if (arrow) {
            arrow->setVisible(false);
        }
    } else {
        cUIThing* arrow = mpScreen->getObjectByHashName(GetHashValue32(D_004A2578));
        if (arrow) {
            arrow->setVisible(true);
        }
    }
}
#endif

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

INCLUDE_ASM("fe/ovstaterewardslist", onWidgetEvent__19cOVStateRewardsListP8cUIThingUi);

