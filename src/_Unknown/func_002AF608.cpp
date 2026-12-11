#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF608", pathxSND_fade);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

// Fades the music slot with the index to a volume over time (a tenth of it for a bank sound), unless skip is set
// (unnamed). Returns the result, or 0 when skipped.
extern "C" int pathxSND_fade(int index, int volume, int time, char skip)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = 0;
    if (!skip) {
        SNDSYS_entercritical();
        slot->PendingVolume = volume;
        if (slot->IsBankPlayer) {
            result = SNDautovol(slot->Requests->Handle, time / 10, volume);
        } else {
            result = SNDSTRM_autovol(slot->Handle, time, volume);
        }
        SNDSYS_leavecritical();
    }
    return result;
}
#endif
