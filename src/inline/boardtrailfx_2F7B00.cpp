// Out-of-line copies of the inlines in boardtrailfx.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/boardtrailfx.h"

INCLUDE_ASM("inline/boardtrailfx_2F7B00", writeToReplayFrame__13cBoardTrailFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBoardTrailFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/boardtrailfx_2F7B00", readFromReplayFrame__13cBoardTrailFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBoardTrailFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
