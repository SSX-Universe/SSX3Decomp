// Out-of-line copies of the inlines in playerindicatorfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/playerindicatorfx.h"

INCLUDE_ASM("inline/playerindicatorfx_2F7B50", writeToReplayFrame__18cPlayerIndicatorFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cPlayerIndicatorFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/playerindicatorfx_2F7B50", readFromReplayFrame__18cPlayerIndicatorFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cPlayerIndicatorFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
