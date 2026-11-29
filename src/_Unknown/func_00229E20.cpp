#include "common.h"
#include "main/crowdman2d.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00229E20", func_00229E20__FPvP15cReplayFramePtr);
#ifdef SKIP_ASM
void func_00229E20(void* manager, cReplayFramePtr* data)
{
    data->write(static_cast<tUnknownCrowd2DManager*>(manager)->ReplayData,
                sizeof(static_cast<tUnknownCrowd2DManager*>(manager)->ReplayData));
}
#endif
