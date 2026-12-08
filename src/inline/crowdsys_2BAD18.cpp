// Out-of-line copies of the inlines in crowdsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002BAD00.
#include "common.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("inline/crowdsys_2BAD18", CROWD_GetData__9cCrowdSys15eCrowdIntensity);
#ifdef SKIP_ASM
tUnknownCrowdData* cCrowdSys::CROWD_GetData(eCrowdIntensity intensity)
{
    return &CrowdData[intensity];
}
#endif
