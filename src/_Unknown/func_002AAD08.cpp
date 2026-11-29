#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AAD08", func_002AAD08__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::func_002AAD08()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->func_002AA2E8();
        }
    }
}
#endif
