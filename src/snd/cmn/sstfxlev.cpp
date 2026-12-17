#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstfxlev", SNDSTRM_fxlevel);
#ifdef SKIP_ASM
// Keeps a per-stream level and passes it, with its index, to the stream's voice (SNDfxlevel).
int SNDSTRM_fxlevel(int handle, int index, int value)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->po.fxlevel0 = value;
    SNDfxlevel(stream->shandle, index, value);
    return 0;
}
#endif
