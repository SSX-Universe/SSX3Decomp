#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "ai/ai.h"
#include "main/ssxapp.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00236F08", gainFocus__14cGFPodiumStatei);
#ifdef SKIP_ASM
void cGFPodiumState::gainFocus(int startupFlag)
{
    cAudioInterface::bxAudio()->func_0028CDF8();
    SSXApp->getGame()->getAI()->ComputerActorsActive = true;
}
#endif
