// Out-of-line copies of the inlines in game.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/gamemodeman_2444D8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#endif
#include "main/game.h"
#include "main/memcard.h"
#include "main/gamemodeman.h"

INCLUDE_ASM("inline/game_244560", _$_19cGMFreestyleHandler);

INCLUDE_ASM("inline/game_244560", _$_14cGMRaceHandler);

INCLUDE_ASM("inline/game_244560", _$_16cGMMPRaceHandler);
