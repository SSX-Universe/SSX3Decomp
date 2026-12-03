#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_00140738", __11cRiderState);
#ifdef SKIP_ASM
// 77.9%: same stores (docs/problematic_functions.md).
// The sliders start at 0; PatchRID and IntersectRIDList start invalid.
cRiderState::cRiderState()
{
    PatchRID = tResourceID::Invalid();
    for (int i = 0; i < 64; i++) {
        IntersectRIDList[i] = tResourceID::Invalid();
    }
}
#endif
