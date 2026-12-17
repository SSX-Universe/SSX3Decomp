#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstpmult", SNDSTRM_pitchmult);
#ifdef SKIP_ASM
// Sets a stream's pitch multiplier, at most 0x4000.
int SNDSTRM_pitchmult(int handle, int pitch)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    pitch = pitch > 0x4000 ? 0x4000 : pitch;
    stream->po.pitchmult = pitch;
    SNDpitchmult(stream->shandle, pitch);
    return 0;
}
#endif
