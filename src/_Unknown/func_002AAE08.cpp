#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAE08", func_002AAE08__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::func_002AAE08(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA428();
    }
    return 0;
}
#endif
