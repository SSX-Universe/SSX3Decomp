#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstrmdry", SNDSTRM_drylevel);
#ifdef SKIP_ASM
// Keeps a per-stream byte and passes it to the stream's voice (SNDCTRL_drylevel).
int SNDSTRM_drylevel(int handle, int value)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->po.drylevel = value;
    SNDCTRL_drylevel(stream->shandle, value);
    return 0;
}
#endif
