#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstopall", SNDstopall);
#ifdef SKIP_ASM
void SNDstopall()
{
    SNDSYS_entercritical();
    for (int i = 0; i < sndgs.voicestotal; i++) {
        SNDstop(sndgs.chan[i].handle);
    }
    SNDSYS_leavecritical();
}
#endif
