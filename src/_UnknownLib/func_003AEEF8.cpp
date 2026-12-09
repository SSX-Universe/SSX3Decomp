#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003AEEF8", func_003AEEF8__FPv);
#ifdef SKIP_ASM
// Releases the hold on the movie's audio stream (SNDSTRM_modifyhold with 0 under the sound critical section). The
// stream handle is at 0x10 of the audio object; -1 (no stream) returns 0.
int func_003AEEF8(void* audio)
{
    int* fields = (int*)audio;
    if (fields[0x10 / 4] != -1) {
        SNDSYS_entercritical();
        int result = SNDSTRM_modifyhold(fields[0x10 / 4], 0);
        SNDSYS_leavecritical();
        return result;
    }
    return 0;
}
#endif
