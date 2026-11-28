#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/cSSXAudio_BeginAllRiderSound", BeginAllRiderSound__9cSSXAudio);
#ifdef SKIP_ASM
// Restarts the sounds of every rider in the event.
void cSSXAudio::BeginAllRiderSound()
{
    StopAllRiderSounds();
    for (int i = 0; i < cAudioInterface::getAI()->getNumRiders(); i++) {
        BeginRiderSound(cAudioInterface::getAI()->getRider(i));
    }
    Unknown5830 = 0;
}
#endif
