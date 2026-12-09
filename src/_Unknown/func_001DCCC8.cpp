// An out-of-line copy of an inline in fereal.h (see docs/decomp_workflow.md, "Inline copies"). It belongs with
// inline/fereal_1DCCD8 (the July 17 prototype has setStartState, getStartState and playAttractMovie as linkonce
// copies next to getConnMan and getGameConnMan; split proposal #20).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fereal.h"
#endif
#include "fe/fereal.h"

INCLUDE_ASM("_Unknown/func_001DCCC8", playAttractMovie__7cRealFE);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fereal.h".
#endif
