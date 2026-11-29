#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_Surface", Surface__9cSSXAudioP6cRider);

#ifdef SKIP_ASM
// Maps the surface under the rider to a sound surface group.
int cSSXAudio::Surface(cRider* rider)
{
    int surface;
    if (rider->getMotionState() == 4) {
        surface = Unknown598C;
    } else {
        surface = rider->SurfaceType;
    }
    switch (surface) {
    case 2:
    case 3:
    case 13:
        return 1;
    case 1:
        return 2;
    case 4:
        return 3;
    case 7:
    case 8:
    case 18:
        return 7;
    case 9:
        return 5;
    case 10:
        return 4;
    case 11:
        return 8;
    case -1:
    case 19:
    default:
        return 0;
    }
}
#endif
