// Out-of-line copies of the inlines in game.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00244238.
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

INCLUDE_ASM("inline/game_244240", set__11cPauseState11tPauseState);
#ifdef SKIP_ASM
// Replaces the state on top of the stack.
void cPauseState::set(tPauseState state)
{
    Flags = FlagsTable[state];
    Stack[StackIdx] = state;
}
#endif
