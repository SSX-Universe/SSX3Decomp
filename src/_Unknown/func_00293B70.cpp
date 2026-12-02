#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00293B70", AISoftGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The computer riders use the human program.
void cSSXAudio::AISoftGlideProgram(cRider* rider, int& vol, int& pitch)
{
    SoftGlideProgram(rider, vol, pitch);
}
#endif
