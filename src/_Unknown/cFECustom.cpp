#include "common.h"
#include "main/ssxapp.h"
#include "main/loadscreens.h"
#include "fe/ovstatemap.h"
#include "fe/festatetitle.h"
#include "fe/festaterewards.h"
#include "fe/festateoptions.h"
#include "fe/festatenetmainmenu.h"
#include "fe/festatemainmenu.h"
#include "fe/festatelodgeriderdetail.h"
#include "fe/festatelodge.h"
#include "fe/festateeventselect.h"
#include "fe/festatecharsetup.h"
#include "fe/festatecharselect.h"
#include "fe/festatebigradio.h"
#include "bx/appman.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "fe/fecustom.h"
#include "fe/festatetransition.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "bx/memman.h"
#include "bx/hashname.h"
#include "ui/uistate.h"
#include "fe/festatecharequip.h"
#include "fe/festatenetconfig.h"
#include "fe/festateruleselect.h"
#include "fe/festateprofile.h"
#include "fe/festateriderbio.h"
#include "fe/festatecredits.h"
#include "fe/festatebuyattrib.h"
#include "fe/festatecareerstats.h"
#include "fe/festatempcircuit.h"
#include "fe/festatebonusmaterial.h"
#include "fe/feflowstate.h"
#include "fe/festatenetbase.h"
#include "fe/fepopupmultiplayermode.h"
#include "be/beintplayer.h"

extern int D_004A19DC; // set when the world circuit starts from the front end (the game load screen clears it)

// True on the online front-end path (cFEStateNet::fePathIsOnline without a state).
static inline bool onlinePath()
{
    return cFEStateNet::getFEPath() == 1;
}

INCLUDE_ASM("_Unknown/cFECustom", __9cFECustomP9cUIEngine);
#ifdef SKIP_ASM
// Creates the transition state and keeps it on the stack for good.
cFECustom::cFECustom(cUIEngine* engine) : cUICustomInterface(engine)
{
    mpTransition = 0;
    mpTransition = new ("cFEStateTransition", 0, 0) cFEStateTransition(mpEngine);
    if (mpTransition) {
        mpTransition->onCreateScreen();
        mpEngine->getStateStack()->pushExplicit(mpTransition);
    }
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", onScreenEvent__9cFECustomP9cUIScreenUi);
#ifdef SKIP_ASM
// On the "whitefade" screen event, tells the transition state (handleEvent 1).
bool cFECustom::onScreenEvent(cUIScreen* screen, unsigned int event)
{
    if (event == GetHashValue32("whitefade")) {
        if (mpTransition) {
            mpTransition->handleEvent(1, 0);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", getNextState__9cFECustomP8cUIStatei);
#ifdef SKIP_ASM
// Makes the screen that the choice id in state leads to, or 0 (also when it switches the app module instead).
// Some cases fall through into the next case's code for unlisted ids, as in retail.
cUIState* cFECustom::getNextState(cUIState* state, int id)
{
    switch (state->getHashName()) {
    case 0:
        switch (id) {
        case 0:
            if (mpTransition) {
                mpTransition->handleEvent(0, 0);
            }
            break;
        case 1:
            SSXApp->UseRealFE = false;
            SSXApp->setNextModule(new ("cPreFELoadScreen", 0x100, 0) cPreFELoadScreen);
            return 0;
        }
    case 1:
        gFlowState.setValue(2, 0);
        return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
    case 59:
        setFEPath(1);
        return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, state->mUserNum);
    case 2:
        switch (id) {
        case 11:
            setFEPath(0);
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 0);
        case 9:
            setFEPath(0);
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 0);
        case 22:
            setFEPath(0);
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 0);
        case 5:
            return new ("cFEStateBonusMaterial", 0, 0) cFEStateBonusMaterial(mpEngine);
        case 49:
            setFEPath(1);
            return new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine);
        }
    case 22:
        D_004A19D4 = id != 0;
        return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 0);
    case 23:
        SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
        return 0;
    case 9:
    case 11:
        if (onlinePath()) {
            return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 0);
        }
        {
            int one = 1;
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            cBENewPlayerInterface* player =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            switch (race->getGamePath()) {
            case kGAMEPATH_SINGLEEVENT:
                return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 0);
            case kGAMEPATH_WORLDCIRCUIT:
                race->setGameMode(kGAMEMODE_FREERIDE);
                race->setGameEvent(kGAMEEVENT_FREERIDE);
                if (player->isFirstTimeWC(0)) {
                    cBENewRaceInterface::bIsBamLocation = one;
                    cBENewRaceInterface::newRace.iLocationIdx = kLOCATION_ABC1;
                } else {
                    cBENewRaceInterface::newRace.iLocationIdx = player->getLastHub(0);
                    cBENewRaceInterface::bIsBamLocation = one;
                }
                race->submit();
                D_004A19DC = 1;
                SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
                break;
            case kGAMEPATH_MULTIPLAYER:
                return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, state->mUserNum);
            default:
                return 0;
            }
        }
        break;
    case 12:
        switch (id) {
        case 0:
            if (onlinePath()) {
                return new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine);
            }
            if (D_004A19D4 != 0 && state->mUserNum == 1) {
                return new ("cFEStateMPCircuit", 0, 0) cFEStateMPCircuit(mpEngine);
            }
            switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
            case kGAMEPATH_WORLDCIRCUIT:
            case kGAMEPATH_SINGLEEVENT: {
                cUITemplate_MAP::mPeak = 1;
                cUITemplate_MAP::setMapStyle(kMAPSTYLE_FE_SELECTPEAKEVENT);
                cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_PEAK;
                cFEStateEventSelect* select = new ("cFEStateEventSelect", 0, 0) cFEStateEventSelect(mpEngine, 0);
                select->mUserNum = 0;
                return select;
            }
            case kGAMEPATH_MULTIPLAYER:
                if (state->mUserNum == 0) {
                    return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 1);
                }
                if (D_004A19D4 != 0) {
                    return new ("cFEStateMPCircuit", 0, 0) cFEStateMPCircuit(mpEngine);
                }
                cUITemplate_MAP::mPeak = 1;
                cUITemplate_MAP::setMapStyle(kMAPSTYLE_FE_SELECTPEAKEVENT);
                cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_PEAK;
                return new ("cFEStateEventSelect", 0, 0) cFEStateEventSelect(mpEngine, 0);
            }
            break;
        case 1:
            return new ("cFEStateCharEquip", 0, 0) cFEStateCharEquip(mpEngine, state->mUserNum, false, false);
        case 2:
            return new ("cFEStateRiderDetail", 0, 0) cFEStateRiderDetail(mpEngine, state->mUserNum);
        case 3:
            return new ("cFEStateAudioOptions", 0, 0) cFEStateAudioOptions(mpEngine, state->mUserNum, false);
        case 4:
            break;
        }
    case 13:
        switch (id) {
        case 5:
            return new ("cFEStateRewardsRoom", 0, 0) cFEStateRewardsRoom(mpEngine, state->mUserNum, 1);
        case 7:
            return new ("cFEStateUberTrick", 0, 0) cFEStateUberTrick(mpEngine, state->mUserNum);
        case 9:
            return new ("cFEStateRiderBio", 0, 0) cFEStateRiderBio(mpEngine, state->mUserNum);
        }
    case 16:
        return new ("cFEStateRequestLine", 0, 0) cFEStateRequestLine(mpEngine, state->mUserNum, gInLodge);
    case 19:
        switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
        case kGAMEPATH_WORLDCIRCUIT:
        case kGAMEPATH_SINGLEEVENT:
            return new ("cFEStateRuleSelect", 0, 0) cFEStateRuleSelect(mpEngine);
        case kGAMEPATH_MULTIPLAYER:
            return new ("cFEStateBraggingRights", 0, 0) cFEStateBraggingRights(mpEngine);
        }
        return new ("cFEStateRuleSelect", 0, 0) cFEStateRuleSelect(mpEngine);
    case 24:
        switch (id) {
        case 28:
            return new ("cFEStateOptionsGame", 0, 0) cFEStateOptionsGame(mpEngine);
        case 29:
            return new ("cFEStateOptionsSound", 0, 0) cFEStateOptionsSound(mpEngine);
        case 30:
            return new ("cFEStateOptionsHUD", 0, 0) cFEStateOptionsHUD(mpEngine);
        case 31:
            return new ("cFEStateOptionsController", 0, 0) cFEStateOptionsController(mpEngine);
        case 32:
            Unknown0C = 24;
            return new ("cFEStateOptionsSaveLoad", 0, 0) cFEStateOptionsSaveLoad(mpEngine);
        case 36:
            return new ("cFEOptionsCredits", 0, 0) cFEOptionsCredits(mpEngine);
        case 34:
            Unknown0C = 34;
            return new ("cFEStateOptionsDeviceSelect", 0, 0) cFEStateOptionsDeviceSelect(mpEngine, 2, true, false);
        }
        break;
    case 32:
    case 37:
    case 38:
        switch (id) {
        case 0:
            return new ("cFEStateOptionsDeviceSelect", 0, 0) cFEStateOptionsDeviceSelect(mpEngine, 2, true, false);
        case 1:
            return new ("cFEStateOptionsDeviceSelect", 0, 0) cFEStateOptionsDeviceSelect(mpEngine, 1, false, false);
        case 2:
            return new ("cFEStateOptionsDeviceSelect", 0, 0) cFEStateOptionsDeviceSelect(mpEngine, 2, false, false);
        }
        {
            int profile = id >> 8;
            int slot = id & 0xFF;
            return new ("cFEStateProfileLoad", 0, 0) cFEStateProfileLoad(mpEngine, profile, slot);
        }
    case 8:
        switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
        case kGAMEPATH_WORLDCIRCUIT:
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 0);
        case kGAMEPATH_SINGLEEVENT:
        case kGAMEPATH_MULTIPLAYER:
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 0);
        }
        break;
    case 20:
    case 21:
        SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
        break;
    case 39:
        switch (id) {
        case 0: {
            cBE::getBE()->getInterface(kInt_Option);
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            cBENewPlayerInterface* player =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            race->setGameMode(kGAMEMODE_FREERIDE);
            race->setGameEvent(kGAMEEVENT_FREERIDE);
            race->setLocationID(player->getLastHub(0));
            race->submit();
            SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
            break;
        }
        case 1:
            return new ("cFEStateCharEquip", 0, 0) cFEStateCharEquip(mpEngine, 0, false, true);
        case 2:
            return new ("cFEStateCharEquip", 0, 0) cFEStateCharEquip(mpEngine, 0, true, true);
        case 3:
            return new ("cFEStateBuyAttrib", 0, 0) cFEStateBuyAttrib(mpEngine);
        case 4:
            return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
        case 5:
            return new ("cFEStateAudioOptions", 0, 0) cFEStateAudioOptions(mpEngine, 0, true);
        case 7:
            break;
        case 6:
            gInLodge = 0;
            cBE::getBE()->getInterface(kInt_Option);
            return new ("cFEStateTitle", 0, 0) cFEStateTitle(mpEngine);
        }
        break;
    case 40:
        switch (id) {
        case 9:
            return new ("cFEStateRewardsRoom", 0, 0) cFEStateRewardsRoom(mpEngine, state->mUserNum, 1);
        case 10:
            return new ("cFEStateMountainRoom", 0, 0) cFEStateMountainRoom(mpEngine, state->mUserNum);
        case 12:
            return new ("cFEStateUberTrick", 0, 0) cFEStateUberTrick(mpEngine, state->mUserNum);
        case 13:
            return new ("cFEStateCareerStats", 0, 0) cFEStateCareerStats(mpEngine);
        case 15:
            return new ("cFEStateRiderBio", 0, 0) cFEStateRiderBio(mpEngine, state->mUserNum);
        }
        break;
    case 43:
        return new ("cFEStatePeakRoom", 0, 0) cFEStatePeakRoom(mpEngine, state->mUserNum, id);
    case 44:
        return new ("cFEStateTrophyRoom", 0, 0) cFEStateTrophyRoom(mpEngine, state->mUserNum, id >> 16, id & 0xFFFF);
    case 46:
        switch (id) {
        case 3:
            return new ("cFEStateRewardGalleryPosters", 0, 0)
                cFEStateRewardGalleryPosters(mpEngine, state->mUserNum, gInLodge);
        case 4:
            return new ("cFEStateRewardGalleryTradingCards", 0, 0)
                cFEStateRewardGalleryTradingCards(mpEngine, state->mUserNum, gInLodge);
        case 5:
            return new ("cFEStateRewardGalleryConceptArts", 0, 0)
                cFEStateRewardGalleryConceptArts(mpEngine, state->mUserNum, gInLodge);
        case 7:
            return new ("cFEStateRewardGalleryToys", 0, 0)
                cFEStateRewardGalleryToys(mpEngine, state->mUserNum, gInLodge);
        case 6:
            return new ("cFEStateRewardGalleryVideos", 0, 0)
                cFEStateRewardGalleryVideos(mpEngine, state->mUserNum, gInLodge);
        case 8:
            return new ("cFEStateRewardGalleryCheatChars", 0, 0)
                cFEStateRewardGalleryCheatChars(mpEngine, state->mUserNum, gInLodge);
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", getPrevState__9cFECustomP8cUIStatei);
#ifdef SKIP_ASM
// Makes the screen that going back from state leads to, or 0; id is what the caller passed on.
cUIState* cFECustom::getPrevState(cUIState* state, int id)
{
    switch (state->getHashName()) {
    case 9:
        if (D_004A1A70 == 1) {
            return new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine);
        }
        switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
        case 1:
        case 0:
            return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
        case 2:
            if (state->mUserNum == 1) {
                return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 0);
            }
            return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
        }
        return 0;
    case 23:
        return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, 1);
    case 13:
    case 14:
    case 16:
        if (gInLodge) {
            return new ("cFEStateLodge", 0, 0) cFEStateLodge(mpEngine);
        }
        return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, state->mUserNum);
    case 15:
    case 18:
        if (gInLodge) {
            return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
        }
        return new ("cFEStateRiderDetail", 0, 0) cFEStateRiderDetail(mpEngine, state->mUserNum);
    case 17:
        return new ("cFEStateAudioOptions", 0, 0) cFEStateAudioOptions(mpEngine, state->mUserNum, gInLodge);
    case 19:
        switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
        case 0:
        case 1:
            return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 0);
        case 2:
            return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 1);
        }
        break;
    case 20: {
        cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_LOCATION;
        cUITemplate_MAP::setMapStyle(kMAPSTYLE_FE_SELECTPEAKEVENT);
        cFEStateEventSelect* select = new ("cFEStateEventSelect", 0, 0) cFEStateEventSelect(mpEngine, 0);
        select->mUserNum = 0;
        return select;
    }
    case 21:
        cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_LOCATION;
        cUITemplate_MAP::setMapStyle(kMAPSTYLE_FE_SELECTPEAKEVENT);
        return new ("cFEStateEventSelect", 0, 0) cFEStateEventSelect(mpEngine, 0);
    case 8:
        switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
        case 0:
        case 1:
        case 2:
            return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
        }
        // fall through
    case 35:
        switch (Unknown0C) {
        case 0x18:
            return new ("cFEStateOptionsSaveLoad", 0, 0) cFEStateOptionsSaveLoad(mpEngine);
        case 9:
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, state->mUserNum);
        case 0x27:
            return new ("cFEStateLodge", 0, 0) cFEStateLodge(mpEngine);
        }
        return 0;
    case 33:
        switch (id) {
        case 0:
            if (Unknown0C == 0x22) {
                return new ("cFEStateOptions", 0, 0) cFEStateOptions(mpEngine, false);
            }
            return new ("cFEStateOptionsSaveLoad", 0, 0) cFEStateOptionsSaveLoad(mpEngine);
        case 1:
            SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
            return 0;
        case 2:
            if (D_004A1A70 == 1) {
                return new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine);
            }
            return 0;
        }
        return 0;
    case 5:
    case 11:
    case 22:
        return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
    case 12:
        return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, state->mUserNum);
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 36:
    case 37:
    case 38:
        return new ("cFEStateOptions", 0, 0) cFEStateOptions(mpEngine, false);
    case 2:
    case 39:
        return new ("cFEStateTitle", 0, 0) cFEStateTitle(mpEngine);
    case 40:
    case 41:
        return new ("cFEStateLodge", 0, 0) cFEStateLodge(mpEngine);
    case 43:
        if (gInLodge) {
            return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
        }
        return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, state->mUserNum);
    case 46:
        if (!gInLodge) {
            return new ("cFEStateRiderDetail", 0, 0) cFEStateRiderDetail(mpEngine, state->mUserNum);
        }
        // fall through
    case 42:
        return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
    case 44:
        return new ("cFEStateMountainRoom", 0, 0) cFEStateMountainRoom(mpEngine, state->mUserNum);
    case 45:
        return new ("cFEStatePeakRoom", 0, 0) cFEStatePeakRoom(mpEngine, state->mUserNum, id);
    case 47:
        return new ("cFEStateRewardsRoom", 0, 0) cFEStateRewardsRoom(mpEngine, state->mUserNum, id != 0);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", setPlayerCtrlMask__9cFECustomcUc);
#ifdef SKIP_ASM
void cFECustom::setPlayerCtrlMask(char userNum, unsigned char mask)
{
    mCtrlMask[userNum] = mask;
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", getPlayerCtrlMask__C9cFECustomc);
#ifdef SKIP_ASM
unsigned char cFECustom::getPlayerCtrlMask(char userNum) const
{
    return mCtrlMask[userNum];
}
#endif
