#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00293B50", AIHardGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The computer riders use the human program.
void cSSXAudio::AIHardGlideProgram(cRider* rider, int& vol, int& pitch)
{
    HardGlideProgram(rider, vol, pitch);
}
#endif
