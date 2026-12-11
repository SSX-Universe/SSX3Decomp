#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003AEF48", SetAudioVolume__FPvi);
#ifdef SKIP_ASM
// Sets the movie's audio stream volume (SNDSTRM_vol under the sound critical section). The stream handle is at 0xC of
// the audio object; -1 (no stream) returns 0.
int SetAudioVolume(void* audio, int volume)
{
    int* fields = (int*)audio;
    if (fields[0xC / 4] != -1) {
        SNDSYS_entercritical();
        int result = SNDSTRM_vol(fields[0xC / 4], volume);
        SNDSYS_leavecritical();
        return result;
    }
    return 0;
}
#endif
