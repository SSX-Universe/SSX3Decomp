#include "common.h"
#include "sound/audiointerface.h"

INCLUDE_ASM("sound/audiointerface", bxAudio__15cAudioInterface);
#ifdef SKIP_ASM
cSSXAudio* cAudioInterface::bxAudio()
{
    return D_004A3500;
}
#endif

