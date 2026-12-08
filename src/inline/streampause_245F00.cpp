// Out-of-line copies of the inlines in streampause.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cGameModeMan.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "streampause.h"
#endif
#include "main/streampause.h"

INCLUDE_ASM("inline/streampause_245F00", _$_12cStreamPause);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in main/streampause.h (#pragma implementation).
#endif
