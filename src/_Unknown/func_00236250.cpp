#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "wscript/wscriptman.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/belibrary.h"
#include "ai/ai.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_00236250", gainFocus__18cGFUserSelectStatei);
#ifdef SKIP_ASM
// 93.5%: same behaviour; retail keeps startupFlag (not a constant 1) for the mOverlayDone store
// (docs/problematic_functions.md).
// Mode 0 plays the lodge arrive and leave sequences; modes 1-3 the world circuit transport (mode 1 without the
// transport start sequence). Staying at the same location restarts it.
void cGFUserSelectState::gainFocus(int startupFlag)
{
    cWScriptMan::TheWScriptMan->failActiveLocalMission();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    mpGame->getAI()->setAIState(AIS_PreRace);
    mpGame->getAI()->getPlayer(0)->BoostPowerBar = 0.0f;
    mNextLocation = 0x17;
    mCurrState = 0;
    mMode = startupFlag;
    mOverlayDone = false;
    mWaitingForOverlay = false;
    if (mMode == 1) {
        mOverlayDone = true;
        cBE::getBE()->getInterface(kInt_Newrace);
        mNextLocation = cBENewRaceInterface::mNextLocation;
    }
    if (mNextLocation == race->getLocation()->locationID) {
        SSXApp->getGame()->partialRestart();
    }
    switch (mMode) {
    case 0:
        ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wclodgearrive, 3, false,
                                                  -1, -1, -1);
        ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wclodgeleave, 1, false,
                                                  -1, -1, -1);
        ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        ScriptEngine->PlayNISList(keNISList_AuxTransition, true, false);
        break;
    case 1:
    case 2:
    case 3:
        if (mMode != 1) {
            ScriptEngine->AddToNISListByScriptCategory(keNISList_AuxTransition, keSSXScriptCategory_wctransportstart,
                                                      3, false, -1, -1, -1);
        }
        ScriptEngine->ReadyNISList(keNISList_AuxTransition);
        SSXApp->getGame()->getAI()->getPlayer(0)->initAlways();
        ScriptEngine->PlayNISList(keNISList_AuxTransition, mMode == 2, false);
        break;
    }
}
#endif
