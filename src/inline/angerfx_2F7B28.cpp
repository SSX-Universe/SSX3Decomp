// Out-of-line copies of the inlines in angerfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/angerfx.h"

INCLUDE_ASM("inline/angerfx_2F7B28", writeToReplayFrame__8cAngerFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAngerFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/angerfx_2F7B28", readFromReplayFrame__8cAngerFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAngerFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
