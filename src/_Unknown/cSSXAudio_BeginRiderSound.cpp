#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_BeginRiderSound", BeginRiderSound__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::BeginRiderSound(cRider* rider)
{
    eMotionState state = rider->getMotionState();
    int surface = Surface(rider);
    rider->LastMotionType[0] = state;
    rider->LastMotionType[1] = state;
    rider->LastSnowType[0] = surface;
    rider->LastSnowType[1] = surface;
    BeginChatter(rider);
    BeginGlide(rider, surface);
    BeginCarve(rider, surface);
}
#endif
