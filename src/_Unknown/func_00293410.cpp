#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00293410", CarveProgram__9cSSXAudioiP6cRiderRiT3);
#ifdef SKIP_ASM
void cSSXAudio::CarveProgram(int surface, cRider* rider, int& vol, int& pitch)
{
    vol = 0;
    pitch = 0x1000;
    int type = GetSurfaceProgramType(surface, rider);
    if (type == 0) {
        HardCarveProgram(rider, vol, pitch);
    } else if (type == 1) {
        SoftCarveProgram(rider, vol, pitch);
    } else if (type == 2) {
        RailCarveProgram(rider, vol, pitch);
    }
}
#endif
