#include "common.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("_Unknown/func_002A77C8", func_002A77C8__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::func_002A77C8(int instance)
{
    if (instance < mNumInstances)
        return mpCrowdInstances[instance].Unknown18C;
    return 0;
}
#endif
