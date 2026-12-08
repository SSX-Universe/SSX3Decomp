// Out-of-line copies of the inlines in angerfx.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/boardtrailfx_2F7B00.
#ifdef SKIP_ASM
#pragma implementation "angerfx.h"
#endif
#include "common.h"
#include "visualfx/angerfx.h"

INCLUDE_ASM("inline/angerfx_2F7B28", writeToReplayFrame__8cAngerFXP15cReplayFramePtr);

INCLUDE_ASM("inline/angerfx_2F7B28", readFromReplayFrame__8cAngerFXP15cReplayFramePtr);
