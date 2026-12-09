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

extern int D_004A19D8; // set while the front end is in the lodge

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
        if (D_004A19D8) {
            return new ("cFEStateLodge", 0, 0) cFEStateLodge(mpEngine);
        }
        return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, state->mUserNum);
    case 15:
    case 18:
        if (D_004A19D8) {
            return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
        }
        return new ("cFEStateRiderDetail", 0, 0) cFEStateRiderDetail(mpEngine, state->mUserNum);
    case 17:
        return new ("cFEStateAudioOptions", 0, 0) cFEStateAudioOptions(mpEngine, state->mUserNum, D_004A19D8);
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
        if (D_004A19D8) {
            return new ("cFEStateLodgeRiderDetail", 0, 0) cFEStateLodgeRiderDetail(mpEngine);
        }
        return new ("cFEStateCharSetup", 0, 0) cFEStateCharSetup(mpEngine, state->mUserNum);
    case 46:
        if (!D_004A19D8) {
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
