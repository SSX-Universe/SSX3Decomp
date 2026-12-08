// Out-of-line copies of the inlines in game.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/gamemodeman_2444D8.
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

INCLUDE_ASM("inline/game_244560", _$_19cGMFreestyleHandler);
#ifdef SKIP_ASM
cGMFreestyleHandler::~cGMFreestyleHandler() {}
#endif

INCLUDE_ASM("inline/game_244560", _$_14cGMRaceHandler);
#ifdef SKIP_ASM
cGMRaceHandler::~cGMRaceHandler() {}
#endif

INCLUDE_ASM("inline/game_244560", _$_16cGMMPRaceHandler);
#ifdef SKIP_ASM
cGMMPRaceHandler::~cGMMPRaceHandler() {}
#endif
