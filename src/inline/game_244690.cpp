// Out-of-line copies of the inlines in game.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/gamemodeman_244660.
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

INCLUDE_ASM("inline/game_244690", _$_19cGMRivalTimeHandler);
#ifdef SKIP_ASM
cGMRivalTimeHandler::~cGMRivalTimeHandler() {}
#endif

INCLUDE_ASM("inline/game_244690", _$_20cGMRivalPointHandler);
#ifdef SKIP_ASM
cGMRivalPointHandler::~cGMRivalPointHandler() {}
#endif

INCLUDE_ASM("inline/game_244690", _$_15cGMPointHandler);
#ifdef SKIP_ASM
cGMPointHandler::~cGMPointHandler() {}
#endif

INCLUDE_ASM("inline/game_244690", _$_15cGMDebugHandler);
#ifdef SKIP_ASM
cGMDebugHandler::~cGMDebugHandler() {}
#endif
