#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAB98", func_002AAB98__10cStreamSysiPCc);
#ifdef SKIP_ASM
void cStreamSys::func_002AAB98(int stream, const char* path)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_002A9E78(path);
    }
}
#endif
