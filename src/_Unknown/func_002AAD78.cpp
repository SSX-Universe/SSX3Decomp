#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAD78", func_002AAD78__10cStreamSysiiPCci);
#ifdef SKIP_ASM
int cStreamSys::func_002AAD78(int stream, int priority, const char* name, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA320(priority, name, offset);
    }
    return -1;
}
#endif
