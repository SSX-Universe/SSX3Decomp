#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003BA6E8", SNDVOICEI_get__Fi);
#ifdef SKIP_ASM
// The channel playing a handle (its low byte), or -8 when the handle is invalid or the channel has moved on.
int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= D_0050A8E8.Unknown17E) {
        return -8;
    }
    CHANPUB* chan = &D_0050A8E8.chan[voice];
    if (chan->Unknown69 == 0 || chan->handle != handle) {
        voice = -8;
    }
    return voice;
}
#endif
