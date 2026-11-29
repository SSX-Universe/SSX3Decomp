#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAF08", func_002AAF08__10cStreamSysii);
#ifdef SKIP_ASM
bool cStreamSys::func_002AAF08(int stream, int count)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA150(count);
    }
    return false;
}
#endif
