// Out-of-line copies of the inlines in speedboostfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/speedboostfx.h"

INCLUDE_ASM("inline/speedboostfx_2F7EA0", writeToReplayFrame__13cSpeedBoostFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cSpeedBoostFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/speedboostfx_2F7EA0", readFromReplayFrame__13cSpeedBoostFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cSpeedBoostFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
