#include "common.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("_Unknown/func_002A77C8", GetInstanceIntensity__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::GetInstanceIntensity(int instance)
{
    if (instance < mNumInstances)
        return mpCrowdInstances[instance].Unknown18C;
    return 0;
}
#endif
