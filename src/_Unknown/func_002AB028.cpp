#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB028", func_002AB028__10cStreamSysi);
#ifdef SKIP_ASM
bool cStreamSys::func_002AB028(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA1B8();
    }
    return false;
}
#endif
