#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB1C8", func_002AB1C8__10cStreamSysii);
#ifdef SKIP_ASM
int cStreamSys::func_002AB1C8(int stream, int request)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA448(request);
    }
    return -1;
}
#endif
