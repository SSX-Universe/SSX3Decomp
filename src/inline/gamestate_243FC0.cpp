// Out-of-line copies of the inlines in gamestate.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/gamestate_243F80.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "gamestate.h"
#endif
#include "main/gamestate.h"

INCLUDE_ASM("inline/gamestate_243FC0", _$_23cGFSessionTeleportState);
#ifdef SKIP_ASM
// The implicit destructor (no user-declared one: retail only stores the base vtable).
#endif
