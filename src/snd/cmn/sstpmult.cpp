#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstpmult", SNDSTRM_pitchmult);
#ifdef SKIP_ASM
// Sets a stream's pitch multiplier, at most 0x4000.
int SNDSTRM_pitchmult(int handle, int pitch)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    if (pitch > 0x4000) {
        pitch = 0x4000;
    }
    stream->Unknown0F8 = pitch;
    SNDpitchmult(stream->Unknown04, pitch);
    return 0;
}
#endif
