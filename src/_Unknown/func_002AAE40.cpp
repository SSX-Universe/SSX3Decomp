#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAE40", func_002AAE40__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::func_002AAE40(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->Purge();
    }
}
#endif
