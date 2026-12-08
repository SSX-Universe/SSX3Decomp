#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#endif
#include "common.h"
#include "network/gamecomm.h"
#include "main/gamemodeman.h"
#include "visualfx/aivisualeffectsman.h"
#include "object/objnode.h"
#include "main/game.h"
#include "util/ssxstatsman.h"
#include "main/memcard.h"
#include "util/bxustr.h"
#include "input/input.h"
#include "visualfx/visualeffectsman.h"
#include "main/gameobjnodes.h"
#include "main/streampause.h"

INCLUDE_ASM("_Unknown/cGameModeHandler", __16cGameModeHandler);
#ifdef SKIP_ASM
// Inline in main/gamemodeman.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", _$_16cGameModeHandler);
#ifdef SKIP_ASM
// Inline in main/gamemodeman.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", setManager__16cGameModeHandlerP12cGameModeMan);
#ifdef SKIP_ASM
// The inline setter's out-of-line copy (#pragma implementation of main/gamemodeman.h).
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", init__16cGameModeHandler);
#ifdef SKIP_ASM
void cGameModeHandler::init()
{
}
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", riderCheckpointHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
bool cGameModeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", riderGateHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
void cGameModeHandler::riderGateHit(int aiIndex, int gate)
{
}
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", raceFinish__16cGameModeHandleri);
#ifdef SKIP_ASM
void cGameModeHandler::raceFinish(int aiIndex)
{
}
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", getHeatScore__16cGameModeHandlerii);
#ifdef SKIP_ASM
int cGameModeHandler::getHeatScore(int aiIndex, int heat)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", writeToReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("_Unknown/cGameModeHandler", readFromReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
}
#endif
