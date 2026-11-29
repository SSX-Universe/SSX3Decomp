#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB188", func_002AB188__10cStreamSysi);
#ifdef SKIP_ASM
cStreamInstance* cStreamSys::func_002AB188(int stream)
{
    return mStreamInstance[stream];
}
#endif
