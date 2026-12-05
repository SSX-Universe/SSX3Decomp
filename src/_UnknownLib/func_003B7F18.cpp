#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B7F18", func_003B7F18);
#ifdef SKIP_ASM
// A stream's volume: its voice's current one, or the last one set when the voice is not playing.
int func_003B7F18(int handle)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    int volume = func_003B86C0(stream->Unknown04);
    if (volume < 0) {
        volume = stream->Unknown0EC;
    }
    return volume;
}
#endif
