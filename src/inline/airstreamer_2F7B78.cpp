// Out-of-line copies of the inlines in airstreamer.h (see docs/decomp_workflow.md, "Inline copies"). July 17 has them in
// .gnu.linkonce.t sections; here they are ordinary members of the class.
#include "common.h"
#include "visualfx/airstreamer.h"

INCLUDE_ASM("inline/airstreamer_2F7B78", writeToReplayFrame__14cAirStreamerFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirStreamerFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/airstreamer_2F7B78", readFromReplayFrame__14cAirStreamerFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAirStreamerFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
