#include "common.h"
#include <string.h>
#include "main/loadscreens.h"
#include "fe/ovstatemap.h"
#include "fe/festaterewards.h"
#include "fe/festateoptions.h"
#include "fe/festatenetmainmenu.h"
#include "fe/festatemainmenu.h"
#include "fe/festatelodgeriderdetail.h"
#include "fe/festateeventselect.h"
#include "fe/festatecharsetup.h"
#include "fe/festatecharselect.h"
#include "fe/festatebigradio.h"
#include "be/beintnewrace.h"
#include "fe/festatetransition.h"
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
#include "fe/festatenetbase.h"
#include "fe/fepopupmultiplayermode.h"
#include "be/beintplayer.h"
#include "fe/fereal.h"
#include "animation/animdatabase.h"
#include "animation/gameanimmap.h"
#include "bx/memman.h"
#include "fe/feflowstate.h"
#include "movie/movieplayer.h"
#include "filesys.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "be/berules.h"
#include "fe/felocale.h"
#include "fe/feasyncfile.h"
#include "input/input.h"
#include "bx/appman.h"
#include "fe/fecustom.h"
#include "fe/feinput.h"
#include "be/beintbolt.h"
#include "render/graphicsman.h"
#include "main/ssxapp.h"
#include "online/lobbyman.h"
#include "realmem.h"
#include "render/depthfog.h"
#include "render/irradiance.h"
#include "render/screentint.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "sound/ssxaudio.h"
#include "ui/uiengine.h"
#include "visualfx/lightglow.h"
#include "util/menu.h"
#include "argb.h"
#include "be/beintnetwork.h"
#include "fe/festatebackground.h"
#include "fe/festatelodge.h"
#include "fe/festaterelogin.h"
#include "fe/festatetitle.h"
#include "network/commsystem.h"
#include "network/gamecomm.h"
#include "online/voipman.h"
#include "ui/uistatestack.h"

// The files of the movies the front end plays: [0] and [1] for play flags 1 and 2, [2] and [3] the two for flag 4
// (see docs/unnamed_symbols.md).
#ifdef SKIP_ASM
const char* kIntroMovieFilenames[4] = {
    "data\\movies\\eabig.mpc", "data\\movies\\thx.mpc", "data\\movies\\intro_dj.mpc", "data\\movies\\intro.mpc",
};
#else
// The asm build has the strings in this unit's INCLUDE_RODATA constants.
extern const char D_004612B8[];
extern const char D_004612D0[];
extern const char D_004612E8[];
extern const char D_00461308[];
const char* kIntroMovieFilenames[4] = { D_004612B8, D_004612D0, D_004612E8, D_00461308 };
#endif

// This unit's small data, in retail order (see docs/unnamed_symbols.md): the front end's character animation list
// file and the last movie's two sound tracks. The asm build has the strings elsewhere: "|data/char/fe.afl" in this
// unit's INCLUDE_RODATA constants (D_00460B68) and "" in fe/festatecharsetup's small data (D_004A1408).
bool gResetProfilesOnGainFocus = false;
#ifdef SKIP_ASM
const char* kFEAnimListFiles[1] = { "|data/char/fe.afl" };
#else
extern const char D_00460B68[];
const char* kFEAnimListFiles[1] = { D_00460B68 };
#endif
int cRealFE::mStartState = 0;
int D_004A19C8 = 1; // no users
unsigned int cRealFE::mMovieList = 7;
int gFEMoviePlaying = 0; // the movie being played, as a movie play flag
int gMultiplayerMode = 0;
bool gInLodge = false;
int gWorldCircuitFromFE = 0;
#ifdef SKIP_ASM
const char* kpMovieSoundTrack1 = "";
const char* kpMovieSoundTrack2 = "";
#else
extern const char D_004A1408[];
const char* kpMovieSoundTrack1 = D_004A1408;
const char* kpMovieSoundTrack2 = D_004A1408;
#endif

INCLUDE_ASM("fe/fereal", setNumStates__12cFEFlowStatec);
#ifdef SKIP_ASM
void cFEFlowState::setNumStates(char numStates)
{
    purge();
    mNumStates = numStates;
    mpValues = new ("FEFlowState", 0x100, 0) char[numStates];
    memset(mpValues, 0, numStates);
}
#endif

INCLUDE_ASM("fe/fereal", purge__12cFEFlowState);
#ifdef SKIP_ASM
void cFEFlowState::purge()
{
    if (mpValues) {
        delete[] mpValues;
        mpValues = 0;
    }
    mNumStates = 0;
}
#endif

INCLUDE_ASM("fe/fereal", getValue__12cFEFlowStatec);
#ifdef SKIP_ASM
char cFEFlowState::getValue(char State)
{
    return mpValues[State];
}
#endif

INCLUDE_ASM("fe/fereal", setValue__12cFEFlowStatecc);
#ifdef SKIP_ASM
void cFEFlowState::setValue(char State, char Value)
{
    mpValues[State] = Value;
}
#endif

extern int gWorldCircuitFromFE; // set when the world circuit starts from the front end (the game load screen clears it)

// True on the online front-end path (cFEStateNet::fePathIsOnline without a state).
static inline bool onlinePath()
{
    return cFEStateNet::getFEPath() == 1;
}

INCLUDE_ASM("fe/fereal", __9cFECustomP9cUIEngine);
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

INCLUDE_ASM("fe/fereal", onScreenEvent__9cFECustomP9cUIScreenUi);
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

INCLUDE_RODATA("fe/fereal", D_00460B68);

INCLUDE_RODATA("fe/fereal", D_00460B80);

INCLUDE_RODATA("fe/fereal", D_00460B90);

INCLUDE_RODATA("fe/fereal", D_00460BA8);

INCLUDE_RODATA("fe/fereal", D_00460BC0);

INCLUDE_RODATA("fe/fereal", D_00460BD8);

INCLUDE_RODATA("fe/fereal", D_00460BF0);

INCLUDE_RODATA("fe/fereal", D_00460C08);

INCLUDE_RODATA("fe/fereal", D_00460C20);

INCLUDE_RODATA("fe/fereal", D_00460C38);

INCLUDE_RODATA("fe/fereal", D_00460C50);

INCLUDE_RODATA("fe/fereal", D_00460C68);

INCLUDE_RODATA("fe/fereal", D_00460C80);

INCLUDE_RODATA("fe/fereal", D_00460C98);

INCLUDE_RODATA("fe/fereal", D_00460CB0);

INCLUDE_RODATA("fe/fereal", D_00460CC8);

INCLUDE_RODATA("fe/fereal", D_00460CE0);

INCLUDE_RODATA("fe/fereal", D_00460CF8);

INCLUDE_RODATA("fe/fereal", D_00460D10);

INCLUDE_RODATA("fe/fereal", D_00460D28);

INCLUDE_RODATA("fe/fereal", D_00460D40);

INCLUDE_RODATA("fe/fereal", D_00460D60);

INCLUDE_RODATA("fe/fereal", D_00460D78);

INCLUDE_RODATA("fe/fereal", D_00460D90);

INCLUDE_RODATA("fe/fereal", D_00460DC0);

INCLUDE_RODATA("fe/fereal", D_00460DD8);

INCLUDE_RODATA("fe/fereal", D_00460DF8);

INCLUDE_RODATA("fe/fereal", D_00460E10);

INCLUDE_RODATA("fe/fereal", D_00460E28);

INCLUDE_RODATA("fe/fereal", D_00460E40);

INCLUDE_RODATA("fe/fereal", D_00460E58);

INCLUDE_RODATA("fe/fereal", D_00460E78);

INCLUDE_RODATA("fe/fereal", D_00460EA0);

INCLUDE_RODATA("fe/fereal", D_00460EC8);

INCLUDE_RODATA("fe/fereal", D_00460EE8);

INCLUDE_RODATA("fe/fereal", D_00460F08);

INCLUDE_ASM("fe/fereal", getNextState__9cFECustomP8cUIStatei);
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
        gMultiplayerMode = id != 0;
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
                gWorldCircuitFromFE = 1;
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
            if (gMultiplayerMode != 0 && state->mUserNum == 1) {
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
                if (gMultiplayerMode != 0) {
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
            mProfileLaunchScreen = 24;
            return new ("cFEStateOptionsSaveLoad", 0, 0) cFEStateOptionsSaveLoad(mpEngine);
        case 36:
            return new ("cFEOptionsCredits", 0, 0) cFEOptionsCredits(mpEngine);
        case 34:
            mProfileLaunchScreen = 34;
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

INCLUDE_RODATA("fe/fereal", D_00461188);

INCLUDE_RODATA("fe/fereal", D_00461198);

INCLUDE_RODATA("fe/fereal", D_004611A8);

INCLUDE_ASM("fe/fereal", getPrevState__9cFECustomP8cUIStatei);
#ifdef SKIP_ASM
// True on the online path (cFEStateNet::fePathIsOnline, which needs a cFEStateNet).
static inline bool isOnlinePath()
{
    return gFEPath == 1;
}

// Makes the screen that going back from state leads to, or 0; id is what the caller passed on.
cUIState* cFECustom::getPrevState(cUIState* state, int id)
{
    switch (state->getHashName()) {
    case 9:
        if (isOnlinePath()) {
            return new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine);
        }
        switch (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath()) {
        case kGAMEPATH_SINGLEEVENT:
            return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
        case kGAMEPATH_WORLDCIRCUIT:
            return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
        case kGAMEPATH_MULTIPLAYER:
            if (state->mUserNum == 1) {
                return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 0);
            }
            return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
        }
        break;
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
        case kGAMEPATH_WORLDCIRCUIT:
        case kGAMEPATH_SINGLEEVENT:
            return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, 0);
        case kGAMEPATH_MULTIPLAYER:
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
    case 12:
        return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, state->mUserNum);
    case 5:
    case 11:
    case 22:
        return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
    case 8: {
        int path = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath();
        // Paths outside 0-2 fall through to case 35.
        if (path < 3) {
            if (path >= 0) {
                return new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine);
            }
        }
    }
    case 35:
        if (mProfileLaunchScreen == 0x18) {
            return new ("cFEStateOptionsSaveLoad", 0, 0) cFEStateOptionsSaveLoad(mpEngine);
        } else if (mProfileLaunchScreen == 9) {
            return new ("cFEStateCharSelect", 0, 0) cFEStateCharSelect(mpEngine, state->mUserNum);
        } else if (mProfileLaunchScreen == 0x27) {
            return new ("cFEStateLodge", 0, 0) cFEStateLodge(mpEngine);
        }
        break;
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 36:
    case 37:
    case 38:
        return new ("cFEStateOptions", 0, 0) cFEStateOptions(mpEngine, false);
    case 33:
        switch (id) {
        case 0:
            if (mProfileLaunchScreen == 0x22) {
                return new ("cFEStateOptions", 0, 0) cFEStateOptions(mpEngine, false);
            }
            return new ("cFEStateOptionsSaveLoad", 0, 0) cFEStateOptionsSaveLoad(mpEngine);
        case 1:
            SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
            break;
        case 2:
            if (isOnlinePath()) {
                return new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine);
            }
            break;
        }
        break;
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
    case 42:
        return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
    case 46:
        if (gInLodge) {
            return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
        }
        return new ("cFEStateRiderDetail", 0, 0) cFEStateRiderDetail(mpEngine, state->mUserNum);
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

INCLUDE_ASM("fe/fereal", setPlayerCtrlMask__9cFECustomcUc);
#ifdef SKIP_ASM
void cFECustom::setPlayerCtrlMask(char index, unsigned char mask)
{
    mCtrlMask[index] = mask;
}
#endif

INCLUDE_ASM("fe/fereal", getPlayerCtrlMask__C9cFECustomc);
#ifdef SKIP_ASM
unsigned char cFECustom::getPlayerCtrlMask(char index) const
{
    return mCtrlMask[index];
}
#endif

INCLUDE_ASM("fe/fereal", __7cRealFE);
#ifdef SKIP_ASM
cRealFE::cRealFE()
{
    mpMoviePlayer = 0;
    mMovieSkippable = false;
    mWaitRenderNum = 0;
}
#endif

INCLUDE_ASM("fe/fereal", _$_7cRealFE);
#ifdef SKIP_ASM
cRealFE::~cRealFE()
{
}
#endif

INCLUDE_ASM("fe/fereal", gainFocus__7cRealFE);
#ifdef SKIP_ASM
// gResetProfilesOnGainFocus (be/be.h) has the next gainFocus start from new profiles and cleared rules.

void cRealFE::gainFocus()
{
    if (gResetProfilesOnGainFocus) {
        cBE::getBE()->newProfile(0);
        cBE::getBE()->newProfile(1);
        cBE::getBE()->newProfile(2);
        MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
        gResetProfilesOnGainFocus = false;
    }
    mMovieSkippable = false;
    mWaitRenderNum = 0;
    cBE::setState(0);
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    SSXApp->FELocale->unloadOV();
    cDepthFog::Enable() = 0;
    cScreenTint::Enable() = 0;
    cLightGlow::Enable() = 0;
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    gFlowState.setNumStates(0x56);
    loadStartState();
}
#endif

INCLUDE_ASM("fe/fereal", load__7cRealFE);
#ifdef SKIP_ASM
void cRealFE::load()
{
    cAppMan::TheAppMan->LoadTimer.startload(3.5f);
    cAppMan::TheAppMan->LoadTimer.setnextpercent(20.0f);
    cBEBoltInterface* bolts = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    bolts->loadBoltDB();
    bolts->restoreEquippedSlots();
    SSXApp->FELocale->loadFE();
    cAppMan::TheAppMan->LoadTimer.setnextpercent(50.0f);
    cGraphicsMan::TheGraphicsMan->InitTextures(0);
    const char path[11] = "data/ui/fe";
    mpUIEngine->loadFile(path);
    cAppMan::TheAppMan->LoadTimer.setnextpercent(75.0f);
    loadCharAnimations();
    mBoltFiles.init();
    mRiders.init();
    cRealFE* apt = SSXApp->m_pAptFE;
    tPose pose;
    pose.P = t4Vector(0.0f, 0.0f, -195.0f, 0.0f);
    pose.Q = tQuaternion(1.0f, 0.0f, 1.0f, 0.0f);
    cSimpleCamera* camera = &apt->mCamera;
    camera->Pose = pose;
    camera->update();
    cAppMan::TheAppMan->LoadTimer.setnextpercent(99.0f);
    mpUIEngine->setInput(new ("FEUIInput", 0, 0) cFEInput());
    cFECustom* custom = new ("FEUICustom", 0, 0) cFECustom(mpUIEngine);
    mpUIEngine->mpCustomInterface = custom;
    cFEUISound* sound = new ("FEUISound", 0, 0) cFEUISound();
    cSSXApp* app = SSXApp;
    mpUIEngine->mpSound = sound;
    cUILocaleInterface* locale = app->FELocale;
    mpUIEngine->mpLocaleInterface = locale;
    cUIFontInterface* font = app->FontInterface;
    mpUIEngine->mpFontInterface = font;
    cIrradianceDataBase::TheDataBase.Load();
    cAudioInterface::bxAudio()->FrontEndLoad();
}
#endif

INCLUDE_ASM("fe/fereal", loseFocus__7cRealFE);
#ifdef SKIP_ASM
// Once the fade is done, drops the movie player and the front end's flow state.
bool cRealFE::loseFocus()
{
    if (!cFadeScreen::loseFocus()) {
        return false;
    }
    if (mpMoviePlayer) {
        delete mpMoviePlayer;
        mpMoviePlayer = 0;
    }
    mMovieSkippable = false;
    mMovieList = 0;
    mWaitRenderNum = 0;
    gFlowState.purge();
    return true;
}
#endif

INCLUDE_ASM("fe/fereal", purge__7cRealFE);
#ifdef SKIP_ASM
void cRealFE::purge()
{
    cGraphicsMan::TheGraphicsMan->FlushRenderer();
    purgeCharAnimations();
    mRiders.purge();
    mBoltFiles.purge();
    cIrradianceDataBase::TheDataBase.Purge();
    SSXApp->m_pAptFE = 0;
    SSXApp->DebugFE = 0;
    cAudioInterface::bxAudio()->FrontEndPurge();
}
#endif

INCLUDE_ASM("fe/fereal", render__7cRealFE);
#ifdef SKIP_ASM
// Draws the front end: a fade or the playing movie if one is up, a black screen while movies are still queued,
// otherwise the riders and the UI.
bool cRealFE::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        return false;
    }
    if (mWaitRenderNum) {
        mWaitRenderNum--;
    }
    if (drawFade()) {
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        return true;
    }
    if (mpMoviePlayer) {
        mpMoviePlayer->asyncRender(false);
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        return true;
    }
    if (mMovieList) {
        float width = cGraphicsMan::TheGraphicsMan->GetScreenWidth();
        float height = cGraphicsMan::TheGraphicsMan->GetScreenHeight();
        cGraphicsMan::TheGraphicsMan->PushViewport();
        cGraphicsMan::TheGraphicsMan->PushView();
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, width, height, 0.0f, 1.0f, false, false);
        cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(9);
        tBxVertex vertices[4];
        for (int i = 0; i < 4; i++) {
            vertices[i].a = 128;
            vertices[i].r = 0;
            vertices[i].g = 0;
            vertices[i].b = 0;
            vertices[i].one = 1.0f;
        }
        t4Vector position;
        position.Vector.X = 0.0f;
        position.Vector.Y = 0.0f;
        position.Vector.Z = 0.0f;
        position.Vector.W = 1.0f;
        vertices[0].p = position;
        position.Vector.X = 0.0f;
        position.Vector.Y = width;
        position.Vector.Z = 0.0f;
        vertices[1].p = position;
        position.Vector.X = 0.0f;
        position.Vector.Y = 0.0f;
        position.Vector.Z = height;
        vertices[2].p = position;
        position.Vector.X = 0.0f;
        position.Vector.Y = width;
        position.Vector.Z = height;
        vertices[3].p = position;
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
        cGraphicsMan::TheGraphicsMan->PopViewport();
        cGraphicsMan::TheGraphicsMan->PopView();
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        cGraphicsMan::TheGraphicsMan->DrawFrame();
        return true;
    }
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->SetViewportPerspective(mCamera.View, mCamera.Near, mCamera.Far);
    cGraphicsMan::TheGraphicsMan->SetView(mCamera.CamMat);
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    cGraphicsMan::TheGraphicsMan->SetDepthMask(GM_ZMASK_OFF);
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 13);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(21);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    mpUIEngine->render3D();
    mRiders.render();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    mpUIEngine->render2D();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    cAudioInterface::bxAudio()->Update(0.02f, false);
    return true;
}
#endif

INCLUDE_ASM("fe/fereal", update__7cRealFE);
#ifdef SKIP_ASM
// Starts and runs the movies the front end was asked to play; without one, updates the UI and the scene.
void cRealFE::update()
{
    if (mWaitRenderNum != 0) {
        return;
    }
    cFadeScreen::update();
    if (mpMoviePlayer == 0 && mMovieList != 0) {
        mpMoviePlayer = new ("MoviePlayer", 0x100, 0) cMoviePlayer;
        cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_Pause();
        tMoviePlayOptions options;
        options.SetDefaults();
        mMovieSkippable = false;
        if (mMovieList & 1) {
            options.sVideoFileName = kIntroMovieFilenames[0];
            mMovieList &= ~1u;
            gFEMoviePlaying = 1;
        } else if (mMovieList & 2) {
            options.sVideoFileName = kIntroMovieFilenames[1];
            mMovieList &= ~2u;
            gFEMoviePlaying = 2;
        } else if (mMovieList & 4) {
            cBE::getBE()->getInterface(kInt_Option);
            int language = cBEOptionInterface::mOption.iLanguage;
            if (language == 0 && cAudioInterface::bxAudio()->TakeFEMovieRequest()) {
                options.sVideoFileName = kIntroMovieFilenames[2];
                options.sAudioFileName = kpMovieSoundTrack1;
            } else {
                options.sVideoFileName = kIntroMovieFilenames[3];
                options.sAudioFileName = kpMovieSoundTrack2;
            }
            mMovieList &= ~4u;
            gFEMoviePlaying = 4;
            mMovieSkippable = true;
        }
        options.bSoundOn = true;
        mpMoviePlayer->init(options);
        mpMoviePlayer->asyncPlay();
    }
    if (mpMoviePlayer != 0) {
        bool finished = mpMoviePlayer->mbMovieFinished;
        if (!finished) {
            mpMoviePlayer->asyncUpdate();
            if (mMovieSkippable) {
                for (int i = 0; i < 2; i++) {
                    cInput* input = SSXApp->Inputs[i];
                    if (input->isActive()
                        && (input->getState(kIS_UIStart)
                            || input->getState(kIS_UINext))) {
                        finished = true;
                        break;
                    }
                }
            }
        }
        if (finished) {
            delete mpMoviePlayer;
            mWaitRenderNum = 1;
            mpMoviePlayer = 0;
            mMovieSkippable = false;
            if (mMovieList == 0) {
                MUSIC_Resume(cAudioInterface::bxAudio()->GetMusicSys());
            }
        }
    } else {
        if (!SSXApp->isLoading()) {
            mpUIEngine->update();
        } else {
            IsEnding = 1;
        }
        cSimpleCamera& camera = mCamera;
        camera.update();
        mBoltFiles.update();
        mRiders.update();
        if (SSXApp->FEAsyncManager != 0) {
            SSXApp->FEAsyncManager->Update();
        }
        if (EnableOnline) {
            ConnMan.update();
            GameConnMan.update();
            if (LobbyMan::mLobbyMan != 0) {
                LobbyMan::mLobbyMan->update();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fereal", loadCharAnimations__7cRealFE);
#ifdef SKIP_ASM
void cRealFE::loadCharAnimations()
{
    int handle;
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &handle);
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = new ("AdfDataSourceFE", 0, 0) cAdfDataSource(kFEAnimListFiles[i]);
        cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)] = source;
        cGameAnimMap::TheGameAnimMap->addSource(i, source);
    }
    cGameAnimMap::TheGameAnimMap->testResolve();
    FILESYS_delbigsync(handle, 100);
}
#endif

INCLUDE_ASM("fe/fereal", purgeCharAnimations__7cRealFE);
#ifdef SKIP_ASM
// Takes the animation sources loaded by loadCharAnimations out of the game's map and the database again.
void cRealFE::purgeCharAnimations()
{
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)];
        if (source != 0) {
            cGameAnimMap::TheGameAnimMap->remSource(source);
            cAnimDataBase::TheAnimDataBase->DataSources[static_cast<unsigned char>(i)] = 0;
            cAnimDataBase::TheAnimDataBase->purgeChanCache();
            delete source;
        }
    }
}
#endif

INCLUDE_ASM("fe/fereal", loadStartState__7cRealFE);
#ifdef SKIP_ASM
// Pushes the background and the screen the front end starts on: the title, the lodge (after a race) or the online
// login again (after an online race, which also shuts the session down).
void cRealFE::loadStartState()
{
    cFEStateBackground* background = new ("cFEStateBackground", 0, 0) cFEStateBackground(mpUIEngine);
    background->onCreateScreen();
    mpUIEngine->getStateStack()->pushExplicit(background);
    switch (mStartState) {
    case 0: {
        gInLodge = 0;
        cFEStateTitle* title = new ("cFEStateTitle", 0, 0) cFEStateTitle(mpUIEngine);
        mpUIEngine->getStateStack()->push(title);
        break;
    }
    case 0x27: {
        gInLodge = 1;
        cFEStateLodge* lodge = new ("cFEStateLodge", 0, 0) cFEStateLodge(mpUIEngine);
        mpUIEngine->getStateStack()->push(lodge);
        mStartState = 0;
        break;
    }
    case 0x34: {
        gInLodge = 0;
        cFEStateRelogin* relogin = new ("cFEStateRelogin", 0, 0) cFEStateRelogin(mpUIEngine);
        mpUIEngine->getStateStack()->push(relogin);
        cCommSystem::mCommSystem->closeChannel(cGameComm::mGameComm->mChannel);
        voipStopSession(VoipMan);
        voipStop(VoipMan);
        LobbyMan::mLobbyMan->connect(1);
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network))->restoreCharProfile(0);
        cBE::getBE()->newProfile(1);
        cBE::getBE()->newProfile(2);
        mStartState = 0;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fereal", __10cFEUISound);
#ifdef SKIP_ASM
cFEUISound::cFEUISound()
{
    Unknown04 = 0;
}
#endif

// Plays a menu sound through cSSXAudio (cSSXAudio::MenuSound).
INCLUDE_RODATA("fe/fereal", D_00461278);

INCLUDE_RODATA("fe/fereal", D_00461288);

INCLUDE_RODATA("fe/fereal", D_00461298);

INCLUDE_RODATA("fe/fereal", D_004612A8);

INCLUDE_RODATA("fe/fereal", D_004612B8);

INCLUDE_RODATA("fe/fereal", D_004612D0);

INCLUDE_RODATA("fe/fereal", D_004612E8);

INCLUDE_RODATA("fe/fereal", D_00461308);

INCLUDE_RODATA("fe/fereal", D_00461320);

INCLUDE_RODATA("fe/fereal", D_00461330);

INCLUDE_RODATA("fe/fereal", D_00461348);

INCLUDE_RODATA("fe/fereal", D_00461358);

INCLUDE_RODATA("fe/fereal", D_00461370);

INCLUDE_ASM("fe/fereal", playSound__10cFEUISoundi);
#ifdef SKIP_ASM
void cFEUISound::playSound(int sound)
{
    switch (sound) {
    case 1:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FELeftRight);
        break;
    case 2:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEUpDown);
        break;
    case 3:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEBack);
        break;
    case 4:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEError);
        break;
    case 5:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEForward);
        break;
    case 6:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEForward);
        break;
    }
}
#endif
