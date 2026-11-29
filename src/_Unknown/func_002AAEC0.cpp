#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAEC0", func_002AAEC0__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::func_002AAEC0(int stream)
{
    if (stream < 0 || !mStreamInstance[stream]) {
        return 0.0f;
    }
    return mStreamInstance[stream]->func_002AA260();
}
#endif
