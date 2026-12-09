// Out-of-line copies of the inlines in gameobjnodes.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/input_244400.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#pragma implementation "gameobjnodes.h"
#endif
#include "main/game.h"
#include "main/memcard.h"
#include "main/gamemodeman.h"
#include "main/gameobjnodes.h"

INCLUDE_ASM("inline/gameobjnodes_244410", _$_21cVisualEffectsObjNode);

INCLUDE_ASM("inline/gameobjnodes_244410", update__21cVisualEffectsObjNode);

INCLUDE_ASM("inline/gameobjnodes_244410", render__21cVisualEffectsObjNode);
