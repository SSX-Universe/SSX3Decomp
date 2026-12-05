#include "common.h"
#include "snd.h"
#include "stream.h"

INCLUDE_ASM("_UnknownLib/func_003B8120", func_003B8120);
#ifdef SKIP_ASM
// Passes a value to the file stream under a sound stream (func_003E0B28).
int func_003B8120(int handle, int value)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    func_003E0B28(stream->Unknown00, value);
    return 0;
}
#endif
