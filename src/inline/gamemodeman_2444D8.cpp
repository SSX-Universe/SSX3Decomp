// Out-of-line copies of the inlines in gamemodeman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/gameobjnodes_244410.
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

INCLUDE_ASM("inline/gamemodeman_2444D8", __16cGameModeHandler);
#ifdef SKIP_ASM
// Inline in main/gamemodeman.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", _$_16cGameModeHandler);
#ifdef SKIP_ASM
// Inline in main/gamemodeman.h; emitted here by the #pragma implementation at the top of this file.
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", setManager__16cGameModeHandlerP12cGameModeMan);
#ifdef SKIP_ASM
// The inline setter's out-of-line copy (#pragma implementation of main/gamemodeman.h).
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", init__16cGameModeHandler);
#ifdef SKIP_ASM
void cGameModeHandler::init()
{
}
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", riderCheckpointHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
bool cGameModeHandler::riderCheckpointHit(int aiIndex, int checkpoint)
{
    return true;
}
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", riderGateHit__16cGameModeHandlerii);
#ifdef SKIP_ASM
void cGameModeHandler::riderGateHit(int aiIndex, int gate)
{
}
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", raceFinish__16cGameModeHandleri);
#ifdef SKIP_ASM
void cGameModeHandler::raceFinish(int aiIndex)
{
}
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", getHeatScore__16cGameModeHandlerii);
#ifdef SKIP_ASM
int cGameModeHandler::getHeatScore(int aiIndex, int heat)
{
    return 0;
}
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", writeToReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeHandler::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/gamemodeman_2444D8", readFromReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cGameModeHandler::readFromReplayFrame(cReplayFramePtr* frame)
{
}
#endif
