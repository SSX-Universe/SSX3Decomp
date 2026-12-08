// Out-of-line copies of the inlines in boardsparkfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/boardsparkfx.h"

INCLUDE_ASM("inline/boardsparkfx_2F7AD8", writeToReplayFrame__13cBoardSparkFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBoardSparkFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/boardsparkfx_2F7AD8", readFromReplayFrame__13cBoardSparkFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBoardSparkFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
