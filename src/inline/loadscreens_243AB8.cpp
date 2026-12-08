// Out-of-line copies of the inlines in loadscreens.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cPreStartScreen_load.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#endif
#include "main/loadscreens.h"

INCLUDE_ASM("inline/loadscreens_243AB8", __15cInitLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in main/loadscreens.h (#pragma implementation).
#endif
