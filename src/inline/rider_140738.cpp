// Out-of-line copies of the inlines in rider.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/being_140680.
#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("inline/rider_140738", __11cRiderState);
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
