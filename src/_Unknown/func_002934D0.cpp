#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_002934D0", GetSurfaceProgramType__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::GetSurfaceProgramType(int surface, cRider* rider)
{
    int type;
    switch (surface) {
    case 3:
        type = rider->getMotionState() == MS_Railslide ? 2 : 0;
        break;
    case 1:
    case 2:
        type = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        type = 2;
        break;
    case 0:
    default:
        type = 0;
        break;
    }
    return type;
}
#endif
