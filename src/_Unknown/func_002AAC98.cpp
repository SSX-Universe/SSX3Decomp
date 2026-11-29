#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAC98", func_002AAC98__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::func_002AAC98()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->func_002AA2B0();
        }
    }
}
#endif
