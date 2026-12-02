#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00293350", AIGlideProgram__9cSSXAudioiP6cRiderRiT3);
#ifdef SKIP_ASM
void cSSXAudio::AIGlideProgram(int surface, cRider* rider, int& vol, int& pitch)
{
    vol = 0;
    pitch = 0x1000;
    int type = GetSurfaceProgramType(surface, rider);
    if (type == 0) {
        AIHardGlideProgram(rider, vol, pitch);
    } else if (type == 1) {
        AISoftGlideProgram(rider, vol, pitch);
    } else if (type == 2) {
        AIRailGlideProgram(rider, vol, pitch);
    }
}
#endif
