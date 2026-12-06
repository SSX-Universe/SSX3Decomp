#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstautov", SNDSTRM_autovol);
#ifdef SKIP_ASM
// Fades a stream's volume to a new level over fadeTime (passed on in tenths).
int SNDSTRM_autovol(int handle, int fadeTime, int volume)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0EC = volume;
    SNDautovol(stream->Unknown04, fadeTime / 10, volume);
    return 0;
}
#endif
