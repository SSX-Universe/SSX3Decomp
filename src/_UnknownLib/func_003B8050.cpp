#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B8050", func_003B8050);
#ifdef SKIP_ASM
// Keeps a per-stream level and passes it, with its index, to the stream's voice (func_003B88C8).
int func_003B8050(int handle, int index, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0F1 = value;
    func_003B88C8(stream->Unknown04, index, value);
    return 0;
}
#endif
