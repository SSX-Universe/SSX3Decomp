#include "common.h"
#include "snd.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002AF6C0", pathxSND_setvolume);
#ifdef SKIP_ASM
// A sound of a music stream slot (unnamed): its voice is at 0x4.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
};

// One music stream slot (unnamed, see gMusicStreamSlots in sound/musicsys.h and pathxSND_stop).
struct tUnknownStreamSlot {
    /* 0x00 */ int StreamHandle;
    char Unknown04[0x4];
    /* 0x08 */ int PendingVolume; // a volume still to be reached; -1 when there is none
    /* 0x0C */ int Volume; // the volume last set
    char Unknown10[0x54];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
    /* 0x65 */ char Stopped;
    char Unknown66[6];
    /* 0x6C */ tUnknownStreamSound* Sound;
};
void PATHI_serviceplayers(int arg);

// Sets the volume of the music slot with the index, unless the audio system doesn't allow it (unnamed). -8 while
// another volume is still pending, else 0.
extern "C" int pathxSND_setvolume(int index, int volume)
{
    tUnknownStreamSlot* slot = reinterpret_cast<tUnknownStreamSlot*>(gMusicStreamSlots[index]); // musicsys.h: int*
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
            if (slot->IsSound) {
                SNDvol(slot->Sound->Handle, volume);
            } else {
                SNDSTRM_vol(slot->StreamHandle, volume);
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
