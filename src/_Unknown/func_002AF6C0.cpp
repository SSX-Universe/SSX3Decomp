#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002AF6C0", pathxSND_setvolume);
#ifdef SKIP_ASM
void PATHI_serviceplayers(int arg);

// Sets the volume of the music slot with the index, unless the audio system doesn't allow it (unnamed). -8 while
// another volume is still pending, else 0.
extern "C" int pathxSND_setvolume(int index, int volume)
{
    tPathPlayer* slot = reinterpret_cast<tPathPlayer*>(gMusicStreamSlots[index]); // musicsys.h: int*
    int result = 0;
    if (!cAudioInterface::bxAudio()->PathfinderCanChangeVolume()) {
        return 0;
    }
    if (slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    int current = slot->Volume;
    if (slot->PendingVolume < 0 || slot->PendingVolume == current) {
        slot->PendingVolume = -1;
        if (current != volume && volume >= 0 && current >= 0) {
            SNDSYS_entercritical();
            if (slot->IsBankPlayer) {
                SNDvol(slot->Requests->Handle, volume);
            } else {
                SNDSTRM_vol(slot->Handle, volume);
            }
            SNDSYS_leavecritical();
            slot->Volume = volume;
        }
    } else {
        result = -8;
    }
    return result;
}
#endif
