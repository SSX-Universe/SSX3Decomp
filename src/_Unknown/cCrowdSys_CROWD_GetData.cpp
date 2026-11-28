#include "common.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("_Unknown/cCrowdSys_CROWD_GetData", CROWD_GetData__9cCrowdSys15eCrowdIntensity);
#ifdef SKIP_ASM
tUnknownCrowdData* cCrowdSys::CROWD_GetData(eCrowdIntensity intensity)
{
    return &CrowdData[intensity];
}
#endif
