#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstfxlev", SNDSTRM_fxlevel);
#ifdef SKIP_ASM
// Keeps a per-stream level and passes it, with its index, to the stream's voice (SNDfxlevel).
int SNDSTRM_fxlevel(int handle, int index, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0F1 = value;
    SNDfxlevel(stream->Unknown04, index, value);
    return 0;
}
#endif
