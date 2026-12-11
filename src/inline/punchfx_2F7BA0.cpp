// Out-of-line copies of the inlines in punchfx.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/airstreamer_2F7B78.
#ifdef SKIP_ASM
#pragma implementation "punchfx.h"
#endif
#include "common.h"
#include "visualfx/punchfx.h"

INCLUDE_ASM("inline/punchfx_2F7BA0", writeToReplayFrame__8cPunchFXP15cReplayFramePtr);

INCLUDE_ASM("inline/punchfx_2F7BA0", readFromReplayFrame__8cPunchFXP15cReplayFramePtr);

INCLUDE_ASM("inline/punchfx_2F7BA0", func_002F7BC8__FPc);
#ifdef SKIP_ASM
// Returns the address of the member at +4.
char* func_002F7BC8(char* self)
{
    return self + 4;
}
#endif
