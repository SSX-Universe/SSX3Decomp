#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstvol", SNDSTRM_vol);
#ifdef SKIP_ASM
// Sets a stream's volume and keeps it for SNDSTRM_getprogvol.
int SNDSTRM_vol(int handle, int volume)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0EC = volume;
    SNDvol(stream->Unknown04, volume);
    return 0;
}
#endif
