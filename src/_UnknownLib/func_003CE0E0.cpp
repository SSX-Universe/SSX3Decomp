#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003CE0E0", SNDDRV_getmastervoice__Fi);
#ifdef SKIP_ASM
// Returns the channel holding a voice's multi-channel sound (its masterchan), or the voice's own channel when it has
// none.
int SNDDRV_getmastervoice(int voice)
{
    CHANPUB* chan;
    voice += sndgs.sso.set.voicesspu;
    voice += sndgs.sso.set.voicesiopcpu;
    chan = &sndgs.chan[voice];
    return chan->masterchan == -1 ? voice : chan->masterchan;
}
#endif
