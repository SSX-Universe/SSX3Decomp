// Out-of-line copies of the inlines in input.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cGenericStreamPause.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "memcard.h"
#pragma implementation "gamemodeman.h"
#pragma implementation "input.h"
#endif
#include "main/game.h"
#include "main/memcard.h"
#include "main/gamemodeman.h"
#include "input/input.h"

INCLUDE_ASM("inline/input_244400", setPad__6cInputP9cInputPad);

INCLUDE_ASM("inline/input_244400", setMap__6cInputP9cInputMap);
