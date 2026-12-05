#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00297F70", InitAttachedSounds__9cSSXAudio);
#ifdef SKIP_ASM
// Marks every attached sound slot free.
void cSSXAudio::InitAttachedSounds()
{
    int i;

    for (i = 29; i >= 0; i--) {
        AttachedSounds[i].used = false;
    }
}
#endif
