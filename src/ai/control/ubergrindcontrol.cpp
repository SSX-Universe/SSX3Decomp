#include "common.h"
#include "replay/frameptr.h"
#include "ai/control/ubergrindcontrol.h"

INCLUDE_ASM("ai/control/ubergrindcontrol", gainFocus__17cUberGrindControl13eControlState);

INCLUDE_ASM("ai/control/ubergrindcontrol", update__17cUberGrindControlRC13tUberGrindCmd);

INCLUDE_ASM("ai/control/ubergrindcontrol", writeToReplayFrame__17cUberGrindControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cUberGrindControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cUberGrindControlState*>(this)), sizeof(cUberGrindControlState));
}
#endif

INCLUDE_ASM("ai/control/ubergrindcontrol", readFromReplayFrame__17cUberGrindControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cUberGrindControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cUberGrindControlState*>(this)), sizeof(cUberGrindControlState));
}
#endif
