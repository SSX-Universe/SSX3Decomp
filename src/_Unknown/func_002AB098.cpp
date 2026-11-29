#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB098", func_002AB098__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::func_002AB098(int stream, int request)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_002AA240(request);
    }
}
#endif
