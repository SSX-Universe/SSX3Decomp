#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B80A0", func_003B80A0);
#ifdef SKIP_ASM
// Keeps a per-stream 16-bit value and passes it to the stream's voice (func_003B8978).
int func_003B80A0(int handle, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown100 = value;
    func_003B8978(stream->Unknown04, value);
    return 0;
}
#endif
