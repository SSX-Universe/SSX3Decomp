#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB150", func_002AB150__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::func_002AB150(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA210();
    }
    return -1;
}
#endif
