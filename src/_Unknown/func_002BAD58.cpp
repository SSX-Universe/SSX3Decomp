#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002BAD58", SetRailSurface__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::SetRailSurface(int surface)
{
    Unknown598C = surface;
}
#endif
