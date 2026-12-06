#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/ssttmul", SNDSTRM_timemult);
#ifdef SKIP_ASM
// Keeps a per-stream 16-bit value and passes it to the stream's voice (SNDCTRL_timemult).
int SNDSTRM_timemult(int handle, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0FA = value;
    SNDCTRL_timemult(stream->Unknown04, value);
    return 0;
}
#endif
