#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ai/ai.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00236CD8", ResetGameState__16cGFPreEventState);
#ifdef SKIP_ASM
void cGFPreEventState::ResetGameState()
{
    ScriptEngine->ResetNISList(keNISList_Main);
    bool isHalfpipe = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameMode()
                      == kGAMEMODE_HALFPIPE;
    if (!isHalfpipe) {
        mpGame->getAI()->restart(AIS_PreRace);
        mpGame->getAI()->ComputerRidersActive = true;
    }
    cAudioInterface::bxAudio()->ResetAudioVariables();
}
#endif
