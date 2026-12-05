#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B7E70", func_003B7E70);
#ifdef SKIP_ASM
// Sets a stream's volume and keeps it for func_003B7F18.
int func_003B7E70(int handle, int volume)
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
