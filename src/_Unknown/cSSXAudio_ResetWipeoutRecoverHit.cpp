#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cSSXAudio_ResetWipeoutRecoverHit", ResetWipeoutRecoverHit__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::ResetWipeoutRecoverHit(cRider* rider)
{
    mLastWipeoutRecoverPercent[rider->getViewIndex()] = 0.0f;
}
#endif
