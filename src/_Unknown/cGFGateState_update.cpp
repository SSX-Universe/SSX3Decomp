#include "common.h"
#include "eamath.h"
#include "bx/hashname.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "replay/replay.h"
#include "ai/ai.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/belibrary.h"
#include "ui/uiengine.h"
#include "ui/uistate.h"
#include "ui/uistatestack.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

extern cGame* D_004A2C68;

INCLUDE_ASM("_Unknown/cGFGateState_update", update__12cGFGateState);

#ifdef SKIP_ASM
void cGFGateState::update()
{
    if (D_004A2C68->getReplay()->isPauseAI()) {
        return;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGameMode() != 4) {
        if (D_004A2C68->getAI()->getCountdownTicksLeft() <= 0) {
            runScript(GetHashValue32("StartgateOpen"));
            cUIState* hud = D_004A2C68->getUI()->getStateStack()->findState(GetHashValue32("hud"));
            if (hud != 0) {
                hud->handleEvent(6, 0);
            }
            cAudioInterface::bxAudio()->func_0029C7B0();
            cAudioInterface::bxAudio()->func_0028C8C0(120);
            gotoNextState();
        }
        float seconds = D_004A2C68->getAI()->getCountdownTicksLeft() / 60;
        if (D_004A2C68->getAI()->getCountdownTicksLeft() % 60 == 0) {
            cAudioInterface::bxAudio()->CountdownBeep(static_cast<int>(EA::Math::fFloor(seconds)));
        }
    }
}
#endif
