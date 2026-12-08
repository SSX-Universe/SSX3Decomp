// Out-of-line copies of the inlines in fadescreen.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ssxapp_2438F0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fadescreen.h"
#endif
#include "fe/fadescreen.h"

// An inline destructor (fe/fadescreen.h); this is its out-of-line copy.
INCLUDE_ASM("inline/fadescreen_243A40", _$_11cFadeScreen);
