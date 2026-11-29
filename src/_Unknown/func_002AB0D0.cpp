#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB0D0", func_002AB0D0__10cStreamSysiPf);
#ifdef SKIP_ASM
void cStreamSys::func_002AB0D0(int stream, float* volumeScale)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->mVolumeScale = volumeScale;
    }
}
#endif
