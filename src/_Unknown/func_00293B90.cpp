#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00293B90", AIRailGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The computer riders use the human program.
void cSSXAudio::AIRailGlideProgram(cRider* rider, int& vol, int& pitch)
{
    RailGlideProgram(rider, vol, pitch);
}
#endif
