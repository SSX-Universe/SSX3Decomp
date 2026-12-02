#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00293290", GlideProgram__9cSSXAudioiP6cRiderRiT3);
#ifdef SKIP_ASM
void cSSXAudio::GlideProgram(int surface, cRider* rider, int& vol, int& pitch)
{
    vol = 0;
    pitch = 0x1000;
    int type = GetSurfaceProgramType(surface, rider);
    if (type == 0) {
        HardGlideProgram(rider, vol, pitch);
    } else if (type == 1) {
        SoftGlideProgram(rider, vol, pitch);
    } else if (type == 2) {
        RailGlideProgram(rider, vol, pitch);
    }
}
#endif
