#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstgetpv", SNDSTRM_getprogvol);
#ifdef SKIP_ASM
// A stream's volume: its voice's current one, or the last one set when the voice is not playing.
int SNDSTRM_getprogvol(int handle)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    int volume = SNDCTRL_getprogvol(stream->Unknown04);
    if (volume < 0) {
        volume = stream->Unknown0EC;
    }
    return volume;
}
#endif
