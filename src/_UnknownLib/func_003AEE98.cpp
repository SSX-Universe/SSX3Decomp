#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003AEE98", func_003AEE98__FPvUi);
#ifdef SKIP_ASM
// Sets the movie's audio stream pitch multiplier (SNDSTRM_pitchmult under the sound critical section). The stream
// handle is at 0xC of the audio object; -1 (no stream) returns 0.
int func_003AEE98(void* audio, unsigned int pitch)
{
    int* fields = (int*)audio;
    if (fields[0xC / 4] != -1) {
        SNDSYS_entercritical();
        int result = SNDSTRM_pitchmult(fields[0xC / 4], pitch);
        SNDSYS_leavecritical();
        return result;
    }
    return 0;
}
#endif
