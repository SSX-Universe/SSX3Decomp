// Out-of-line copies of the inlines in snowfall.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002F8138.
#include "common.h"
#include "visualfx/snowfall.h"

INCLUDE_ASM("inline/snowfall_2F8168", writeToReplayFrame__9cSnowFallP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSnowFall::writeToReplayFrame(cBxReplayFrame *) {}
#endif
