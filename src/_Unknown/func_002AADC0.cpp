#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AADC0", func_002AADC0__10cStreamSysiiii);
#ifdef SKIP_ASM
int cStreamSys::func_002AADC0(int stream, int priority, int index, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA398(priority, index, offset);
    }
    return -1;
}
#endif
