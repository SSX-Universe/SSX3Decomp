#include "common.h"
#include "main/crowdman2d.h"
#include "replay/frameptr.h"

INCLUDE_ASM("_Unknown/func_00229E58", func_00229E58__11cCrowdMan2dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan2d::func_00229E58(cReplayFramePtr* data)
{
    func_00229398();
    func_002292E0();
    tUnknownCrowd2DSlot slots[128];
    data->read(reinterpret_cast<char*>(slots), sizeof(slots));
    for (int i = 0; i < 128; i++) {
        if (slots[i].Id.m_ID != 0xFFFFFFFF) {
            func_00229910(i, slots[i].Id);
        }
    }
}
#endif
