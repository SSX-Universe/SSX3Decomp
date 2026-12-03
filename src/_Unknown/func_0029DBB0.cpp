#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "sound/bankmonitor.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_0029DBB0", BigChallengeFailed__9cSSXAudiob);
#ifdef SKIP_ASM
// Ends a big challenge's sounds (with a cue when it wasn't cancelled).
void cSSXAudio::BigChallengeFailed(bool cancelled)
{
    if (!Unknown5FD4) {
        return;
    }
    if (!cancelled) {
        MenuSound(keMenuSoundType_IGOverlayPopup);
    }
    WipeoutSlideEnd(cAudioInterface::getAI()->getRider(0));
    WipeoutTumbleEnd(cAudioInterface::getAI()->getRider(0));
    EndUberSpin(0);
    GetMusicSys()->unknownSlot4(0x27);
    Unknown5FD0 = 0;
    Unknown5FD4 = 0;
}
#endif
