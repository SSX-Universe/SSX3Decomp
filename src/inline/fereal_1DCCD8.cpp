// Out-of-line copies of the inlines in fereal.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DCCC8. The July 17 prototype has setStartState, getStartState and playAttractMovie as
// linkonce copies next to getConnMan and getGameConnMan.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fereal.h"
#endif
#include "fe/fereal.h"

INCLUDE_ASM("inline/fereal_1DCCD8", setStartState__7cRealFEi);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fereal.h".
#endif

INCLUDE_ASM("inline/fereal_1DCCD8", getStartState__7cRealFE);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fereal.h".
#endif

INCLUDE_ASM("inline/fereal_1DCCD8", playAttractMovie__7cRealFE);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "fereal.h".
#endif

INCLUDE_ASM("inline/fereal_1DCCD8", getConnMan__7cRealFE);

INCLUDE_ASM("inline/fereal_1DCCD8", getGameConnMan__7cRealFE);
