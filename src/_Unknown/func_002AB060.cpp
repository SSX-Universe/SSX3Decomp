#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB060", func_002AB060__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::func_002AB060(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_002AA1E8();
    }
}
#endif
