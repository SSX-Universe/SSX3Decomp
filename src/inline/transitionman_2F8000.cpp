// Out-of-line copies of the inlines in transitionman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002F7FF8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "transitionman.h"
#endif
#include "visualfx/transitionman.h"

INCLUDE_ASM("inline/transitionman_2F8000", _$_14cTransitionObj);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in visualfx/transitionman.h (#pragma implementation).
// Retail places it just before cFade_TObj's copies in visualfx/transitions.
#endif
