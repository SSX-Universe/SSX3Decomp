#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstopall", SNDstopall);
#ifdef SKIP_ASM
void SNDstopall()
{
    SNDSYS_entercritical();
    for (int i = 0; i < D_0050A8E8.Unknown17E; i++) {
        SNDstop(D_0050A8E8.chan[i].handle);
    }
    SNDSYS_leavecritical();
}
#endif
