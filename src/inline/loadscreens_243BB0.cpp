// Out-of-line copies of the inlines in loadscreens.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/loadscreens_243B80.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#endif
#include "main/loadscreens.h"

INCLUDE_ASM("inline/loadscreens_243BB0", __15cGameLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline constructor of cGameLoadScreen in main/loadscreens.h (#pragma implementation).
#endif
