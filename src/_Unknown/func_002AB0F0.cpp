#include "common.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002AB0F0", func_002AB0F0__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::func_002AB0F0(int stream, int volume)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->SetBaseVolume(volume);
    }
}
#endif
