#include "common.h"
#include "snd.h"
#include "stream.h"

INCLUDE_ASM("snd/cmn/sstsetgl", SNDSTRM_setgreedylevel);
#ifdef SKIP_ASM
// Passes a value to the file stream under a sound stream (STREAM_setgreedylevel).
int SNDSTRM_setgreedylevel(int handle, int value)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    STREAM_setgreedylevel(stream->streamhandle, value);
    return 0;
}
#endif
