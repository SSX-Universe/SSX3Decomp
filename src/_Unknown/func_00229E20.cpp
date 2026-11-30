#include "common.h"
#include "main/crowdman2d.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00229E20", func_00229E20__11cCrowdMan2dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229E20(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(mSlots), sizeof(mSlots));
}
#endif
