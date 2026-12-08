// Out-of-line copies of the inlines in punchfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/punchfx.h"

INCLUDE_ASM("inline/punchfx_2F7BA0", writeToReplayFrame__8cPunchFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cPunchFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/punchfx_2F7BA0", readFromReplayFrame__8cPunchFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cPunchFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
