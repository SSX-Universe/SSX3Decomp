// Out-of-line copies of the inlines in snowfall.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/snowfalltoggles_2F8138.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "snowfall.h"
#endif
#include "visualfx/snowfall.h"

INCLUDE_ASM("inline/snowfall_2F8168", writeToReplayFrame__9cSnowFallP14cBxReplayFrame);

INCLUDE_ASM("inline/snowfall_2F8168", func_002F8170__FPUli);
#ifdef SKIP_ASM
// Tests a bit of a 64-bit mask.
int func_002F8170(unsigned long* flags, int bit)
{
    unsigned long mask = 1;
    mask <<= bit;
    return (*flags & mask) != 0;
}
#endif
