#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "replay/replay.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "main/bxloadindicator.h"
#include "network/gamecomm.h"

INCLUDE_ASM("_Unknown/func_00233C50", gainFocus__18cGFFinishlineStatei);
#ifdef SKIP_ASM
void cGFFinishlineState::gainFocus(int startupFlag)
{
    mpGame->getReplay()->endReplay();
    mpGame->getUI()->getStateStack()->purgeNormalStates();
    ScriptEngine->ResetNISList(keNISList_Main);
    mSubState = 0;
    mShowEventResultsDelay = 180;
    SSXApp->getGame()->getLoadIndicator()->Show(static_cast<cBXLoadIndicator::eLoadIndicator>(4));
    if (cGameComm::instance) {
        cGameComm::instance->finishLine();
    }
}
#endif
