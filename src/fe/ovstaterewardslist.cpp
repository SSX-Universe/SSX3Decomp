#include "common.h"
#include "be/belibrary.h"
#include "be/bedbbolt.h"
#include "be/beintbolt.h"
#include "bx/hashname.h"
#include "fe/ovstaterewardslist.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "argb.h"
#include "ui/uitext.h"
#include "be/be.h"
#include "be/beintreward.h"
#include "fe/ovstatemap.h"
#include "main/gamemodeman.h"
#include "be/beintplayer.h"
#include "be/beintnewrace.h"
#include "be/beintcharacter.h"
#include "util/bxustr.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "ui/uithing.h"
#include "ui/uistatestack.h"
#include "fe/festatecharequip.h"

// The award names by award, and the reward kind names (no source names).

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2570[] = "up";
char D_004A2578[] = "down";
char D_004A2580[] = "0";
char D_004A2588[] = "1text";
#endif

#ifdef SKIP_ASM
const char* gAwardCategoryName[32] = {
    "kT_REWMtnConquer", "kT_REWAllEvents", "kT_REWPeak1Comp", "kT_REWPeak2Comp", "kT_REWPeak3Comp",
    "kT_REWRaceGoalPK1", "kT_REWRaceGoalPK1", "kT_REWRaceGoalPK1", "kT_REWFSGoalPk3", "kT_REWFSGoalPk3",
    "kT_REWFSGoalPk3", "kT_REWExploreGoalPk1", "kT_REWExploreGoalPk1", "kT_REWExploreGoalPk1",
    "kT_REWEarningsGoalPk1", "kT_REWEarningsGoalPk1", "kT_REWEarningsGoalPk1", "kT_REWGoldEarned", "kT_REWGoldEarned",
    "kT_REWGoldEarned", "kT_REWHapinessRace", "kT_REWRuthlessRace", "kT_REWThroneRace", "kT_REWHapinessFS",
    "kT_REWRuthlessFS", "kT_REWThroneFS", "kT_REWPeak1Race", "kT_REWPeak2Race", "kT_REWPeak3Race", "kT_REWPeak1FS",
    "kT_REWPeak2FS", "kT_REWPeak3FS",
};
const char* gAwardType[10] = {
    "kT_REWTrophy", "kT_REWMedal", "", "kT_REWPoster", "kT_REWTradeCard", "kT_REWArt", "kT_REWVideo", "kT_REWToy",
    "kT_REWCheatChar", 0,
};
#else
// The asm build has the strings in this unit's INCLUDE_RODATA constants (and "" in fe/ovstatereplay's small data).
extern const char D_00470198[];
extern const char D_004701B0[];
extern const char D_004701C0[];
extern const char D_004701D0[];
extern const char D_004701E0[];
extern const char D_004701F0[];
extern const char D_00470208[];
extern const char D_00470218[];
extern const char D_00470230[];
extern const char D_00470248[];
extern const char D_00470260[];
extern const char D_00470278[];
extern const char D_00470290[];
extern const char D_004702A8[];
extern const char D_004702C0[];
extern const char D_004702D8[];
extern const char D_004702E8[];
extern const char D_004702F8[];
extern const char D_00470308[];
extern const char D_00470318[];
extern const char D_00470328[];
extern const char D_00470338[];
extern const char D_00470348[];
extern const char D_00470358[];
extern char D_004A2560[];
extern const char D_00470368[];
extern const char D_00470378[];
extern const char D_00470388[];
extern const char D_00470398[];
extern const char D_004703A8[];
extern const char D_004703B8[];
const char* gAwardCategoryName[32] = {D_00470198, D_004701B0, D_004701C0, D_004701D0, D_004701E0, D_004701F0, D_004701F0, D_004701F0, D_00470208, D_00470208, D_00470208, D_00470218, D_00470218, D_00470218, D_00470230, D_00470230, D_00470230, D_00470248, D_00470248, D_00470248, D_00470260, D_00470278, D_00470290, D_004702A8, D_004702C0, D_004702D8, D_004702E8, D_004702F8, D_00470308, D_00470318, D_00470328, D_00470338};
const char* gAwardType[10] = {D_00470348, D_00470358, D_004A2560, D_00470368, D_00470378, D_00470388, D_00470398, D_004703A8, D_004703B8, 0};
#endif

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
void cOVState_REWARDS::onGainFocus(cUIState* pPre)
{
    cUIState::onGainFocus(pPre);
    updateMenu(0);
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", onWidgetEvent__16cOVState_REWARDSP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_REWARDS::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget != 0 && Event == cUIState::kONNEXT) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))->clearUserAwards();
    }
}
#endif

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470198);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004701B0);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004701C0);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004701D0);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004701E0);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004701F0);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470208);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470218);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470230);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470248);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470260);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470278);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470290);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004702A8);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004702C0);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004702D8);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004702E8);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004702F8);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470308);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470318);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470328);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470338);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470348);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470358);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470368);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470378);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470388);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470398);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004703A8);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004703B8);

INCLUDE_RODATA("fe/ovstaterewardslist", D_004703C8);

INCLUDE_ASM("fe/ovstaterewardslist", onWidgetMenu__16cOVState_REWARDSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_REWARDS::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kSCROLLUPDATE:
        updateMenu(index);
        return cUIThing::kDEFAULTSOUND;
    case cUIMenu::kONPREVIOUS:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDONOTHING;
    case cUIMenu::kSCROLLUP:
    case cUIMenu::kSCROLLDOWN:
        if (mItemSize < 10) {
            return cUIThing::kDONOTHING;
        }
        break;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", checkRewardList__16cOVState_REWARDSPUsi);
#ifdef SKIP_ASM
// Walks the lines of the awards list: the cash earned, then for each award a heading and the things it
// gave. With an index it writes that line's text to rewards; with -1 it only counts the lines.
void cOVState_REWARDS::checkRewardList(unsigned short* pText, int index)
{
    int target = index + 1;
    cBERewardDB* db;
    int count = 0;
    int line = 0;
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    const cBEUserAwards* awards = reward->getUserAwards();
    db = cBERewardInterface::getDB();
    if (awards->getTotalNumAwards() != 0 || reward->mLastEventCashReward != 0) {
        int used[10];
        unsigned short text[104];
        unsigned short value[104];
        unsigned short label[104];
        memset(used, 0, sizeof(used));
        if (reward->mLastEventCashReward != 0) {
            line++;
            count++;
            if (target == line) {
                strcpy(text, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_CMNCashEarnedNum")));
                sprintf(pText, text, getDollarString(reward->mLastEventCashReward));
                return;
            }
        }
        for (int award = 0; award < 32; award++) {
            line++;
            count++;
            for (int kind = 0; kind < 10; kind++) {
                int number = awards->getNumAwards(award, kind);
                if (kind == 8) {
                    if (number >= 10) {
                        line++;
                        if (target == line) {
                            strcpy(text, SSXApp->FELocale->getStringByHash(GetHashValue32(gAwardType[8])));
                            sprintf(value, text, db->getRewardName(8, number - 10));
                            sprintf(pText, "      %s", value);
                            return;
                        }
                    }
                } else if (kind == 9) {
                    if (number > 0) {
                        line++;
                        if (target == line) {
                            int character = cBELibrary::getCharacterID(cBELibrary::getRiderIndex(0));
                            int boltID = awards->iCharBoltID;
                            cBEBoltDB* bolts = cBEBoltInterface::getBoltDB();
                            tCharBolt* bolt = bolts->getBoltAt(bolts->getBoltIndex(character, boltID));
                            if (bolt->Flags & 0x800) {
                                strcpy(label, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_REWBoardGraphic")));
                            } else {
                                strcpy(label, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_REWAccessory")));
                            }
                            usprintf(text, "      %s", label);
                            sprintf(pText, text, bolt->mName);
                            return;
                        }
                    }
                } else if (number > 0) {
                    const unsigned char* bits = awards->getAwardBits(kind);
                    do {
                        if (awards->isBitSet(used[kind], bits)) {
                            line++;
                            number--;
                            if (target == line) {
                                if (kind != 2) {
                                    strcpy(value, SSXApp->FELocale->getStringByHash(
                                                      GetHashValue32(gAwardType[kind])));
                                    usprintf(text, "      %s", value);
                                    sprintf(pText, text, db->getRewardName(kind, used[kind]));
                                    return;
                                }
                                    sprintf(pText, "      %s",
                                            SSXApp->FELocale->getStringByHash(
                                                GetHashValue32(db->getRewardName(2, used[2]))));
                                return;
                            }
                        }
                        used[kind]++;
                    } while (number > 0);
                }
            }
            if (count != line) {
                if (count == target) {
                    const char* format = "%s";
                    int medal = -1;
                    cBERewardInterface* result =
                        static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
                    if (result) {
                        medal = result->mLastEventMedal;
                    }
                    if (award >= 17 && award <= 19 && medal == 0) {
                        sprintf(pText, format,
                                SSXApp->FELocale->getStringByHash(GetHashValue32("kT_REWPlatEarned")));
                        return;
                    }
                    sprintf(pText, format,
                            SSXApp->FELocale->getStringByHash(GetHashValue32(gAwardCategoryName[award])));
                    return;
                }
                count = line;
            } else {
                count--;
                line = count;
            }
        }
    }
    if (index == -1) {
        mItemSize = count;
    } else {
        sprintf(pText, "");
    }
}
#endif

INCLUDE_ASM("fe/ovstaterewardslist", updateMenu__16cOVState_REWARDSi);
#ifdef SKIP_ASM
// The arrows' names, "up" and "down". Retail addresses them absolutely, so they were globals its users saw
// unsized (a literal or a sized array would be addressed otherwise); the C++ build defines them at the end of
// this file.
extern const char D_004A2570[];
extern const char D_004A2578[];

// Fills the nine reward lines from the first one shown, and shows the arrows for the rest of the list.
void cOVState_REWARDS::updateMenu(int offset)
{
    char name[2] = "0";
    unsigned short text[200];
    for (int i = 0; i < 9; i++) {
        name[0] = '0' + i;
        checkRewardList(text, i + offset);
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
    if (offset == 0) {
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
    if (offset + 9 >= mItemSize) {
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

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470400);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470418);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470428);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470440);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470450);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470468);

INCLUDE_RODATA("fe/ovstaterewardslist", D_00470480);

INCLUDE_ASM("fe/ovstaterewardslist", onGainTransition__16cOVState_REWARDSb);
#ifdef SKIP_ASM
bool cOVState_REWARDS::onGainTransition(bool bFirstTime)
{
    unsigned short line[0x68];
    unsigned short format[0x10];
    unsigned short congrats[0x68];
    unsigned short name[0x20];
    if (!mDoneTransition) {
        cBECharacterInterface* character =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBENewRaceInterface* race =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int event = race->getGameEvent();
        int mode = race->getGameMode();
        switch (event) {
        case kGAMEEVENT_TIME_PEAK1:
        case kGAMEEVENT_TIME_PEAK2:
        case kGAMEEVENT_TIME_PEAK3:
        case kGAMEEVENT_POINTS_PEAK1:
        case kGAMEEVENT_POINTS_PEAK2:
        case kGAMEEVENT_POINTS_PEAK3:
            strcpy(line, getPeakEventName(event));
            break;
        case kGAMEEVENT_RIVALPOINTS:
            strcpy(format, "%S - Jam");
            sprintf(line, format, race->getLocationName());
            break;
        default: {
            unsigned short* caps = 0;
            switch (mode) {
            case kGAMEMODE_RACE:
            case kGAMEMODE_TIMECHALLENGE:
                caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnRaceCaps"));
                break;
            case kGAMEMODE_SLOPESTYLE:
                caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnSlopeCaps"));
                break;
            case kGAMEMODE_BIGAIR:
                caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnBigAirCaps"));
                break;
            case kGAMEMODE_HALFPIPE:
                caps = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_cmnPipeCaps"));
                break;
            }
            strcpy(format, "%S - %s");
            sprintf(line, format, race->getLocationName(), caps);
        }
        }
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title_rewardlisting")))
            ->setUnicodeString(line);

        int human = player->getHumanRider(false);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1text")));
        sprintf(name, "%S", character->getShortName(human));
        unsigned short* congratsFormat =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVRCMNCongratUser"));
        sprintf(congrats, congratsFormat, name);
        text->setUnicodeString(congrats);
    }
    mDoneTransition = true;
    return false;
}
#endif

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
#ifdef SKIP_ASM
void cOVStateRewardsList::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case cUIState::kONNEXT: {
            widget->setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            cUIState* next = 0;
            if (widget->getMiscData() == 1) {
                next = getEngine()->getCustomInterface()->getNextState(this, 1);
            }
            getEngine()->getStateStack()->push(next);
            break;
        }
        case cUIState::kONPREV: {
            cUIState* next = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (next) {
                getEngine()->getStateStack()->push(next);
            }
            break;
        }
        }
    }
}
#endif

#ifdef SKIP_ASM
// The arrows' names (see updateMenu). Defined after their users, which must see them unsized; the asm build has them
// at the top of this unit's .sdata.
extern const char D_004A2570[] = "up";
extern const char D_004A2578[] = "down";
#endif
