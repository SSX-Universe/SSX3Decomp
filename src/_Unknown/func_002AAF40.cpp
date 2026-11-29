#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAF40", func_002AAF40__10cStreamSysi);
#ifdef SKIP_ASM
bool cStreamSys::func_002AAF40(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA188();
    }
    return false;
}
#endif
