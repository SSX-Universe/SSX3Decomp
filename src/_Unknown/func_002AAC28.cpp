#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAC28", func_002AAC28__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::func_002AAC28()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->func_002A9F80();
        }
    }
}
#endif
