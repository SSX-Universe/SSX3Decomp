#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/scalcfx", SNDI_calcfxlevel);
#ifdef SKIP_ASM
void SNDI_calcfxlevel(int bus, int voice)
{
    CHANPUB* chan = &D_0050A8E8.chan[voice];
    tUnknownSndFxBus* fx = func_003B8218(bus, chan->rendermode);

    chan->Unknown62[bus] = chan->Unknown60[bus] * chan->progfxlevel[bus] * fx->Unknown02 >> 6;
}
#endif
