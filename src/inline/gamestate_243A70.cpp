// Out-of-line copies of the inlines in gamestate.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/fadescreen_243A40.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "gamestate.h"
#endif
#include "main/gamestate.h"

INCLUDE_ASM("inline/gamestate_243A70", overlayDone__10cGameState);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in main/gamestate.h (#pragma implementation).
#endif
