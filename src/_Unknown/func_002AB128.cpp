#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB128", func_002AB128__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::func_002AB128(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->mHandle;
    }
    return -1;
}
#endif
