#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstlowp", SNDSTRM_lowpass);
#ifdef SKIP_ASM
// Keeps a per-stream 16-bit value and passes it to the stream's voice (SNDCTRL_lowpass).
int SNDSTRM_lowpass(int handle, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown100 = value;
    SNDCTRL_lowpass(stream->Unknown04, value);
    return 0;
}
#endif
