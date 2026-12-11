#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B8010", SNDSTRM_drylevel);
#ifdef SKIP_ASM
// Keeps a per-stream byte and passes it to the stream's voice (SNDCTRL_drylevel).
int SNDSTRM_drylevel(int handle, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0F0 = value;
    SNDCTRL_drylevel(stream->Unknown04, value);
    return 0;
}
#endif
