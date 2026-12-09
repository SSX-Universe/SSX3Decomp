// Out-of-line copies of the inlines in gamemodeman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/gameobjnodes_244410.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#endif
#include "main/game.h"
#include "main/memcard.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("inline/gamemodeman_2444D8", __16cGameModeHandler);

INCLUDE_ASM("inline/gamemodeman_2444D8", _$_16cGameModeHandler);

INCLUDE_ASM("inline/gamemodeman_2444D8", setManager__16cGameModeHandlerP12cGameModeMan);

INCLUDE_ASM("inline/gamemodeman_2444D8", init__16cGameModeHandler);

INCLUDE_ASM("inline/gamemodeman_2444D8", riderCheckpointHit__16cGameModeHandlerii);

INCLUDE_ASM("inline/gamemodeman_2444D8", riderGateHit__16cGameModeHandlerii);

INCLUDE_ASM("inline/gamemodeman_2444D8", raceFinish__16cGameModeHandleri);

INCLUDE_ASM("inline/gamemodeman_2444D8", getHeatScore__16cGameModeHandlerii);

INCLUDE_ASM("inline/gamemodeman_2444D8", writeToReplayFrame__16cGameModeHandlerP15cReplayFramePtr);

INCLUDE_ASM("inline/gamemodeman_2444D8", readFromReplayFrame__16cGameModeHandlerP15cReplayFramePtr);
