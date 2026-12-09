// Out-of-line copies of the inlines in gamemodeman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/game_244560.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#endif
#include "main/game.h"
#include "main/memcard.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("inline/gamemodeman_2445F0", _$_17cGMMPSlopeHandler);

INCLUDE_ASM("inline/gamemodeman_2445F0", writeToReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);

INCLUDE_ASM("inline/gamemodeman_2445F0", readFromReplayFrame__17cGMMPSlopeHandlerP15cReplayFramePtr);
