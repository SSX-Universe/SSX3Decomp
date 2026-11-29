#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AABD0", func_002AABD0__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::func_002AABD0(int stream)
{
    delete mStreamInstance[stream];
    mStreamInstance[stream] = 0;
}
#endif
