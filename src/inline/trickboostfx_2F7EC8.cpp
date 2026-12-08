// Out-of-line copies of the inlines in trickboostfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/trickboostfx.h"

INCLUDE_ASM("inline/trickboostfx_2F7EC8", writeToReplayFrame__13cTrickBoostFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cTrickBoostFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/trickboostfx_2F7EC8", readFromReplayFrame__13cTrickBoostFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cTrickBoostFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
