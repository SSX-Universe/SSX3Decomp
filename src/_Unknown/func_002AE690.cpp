#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AE690", pathxSND_close);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];

extern tPathBank gMusicBanks[];
extern void (*gpSndFreeHook)(void* block); // the music system's free hook (SND_free)

int findMusicBank(int owner, int id);
extern "C" void pathxSND_clearbank(tPathBank* record);
extern "C" void pathxSND_clearentry(tPathPlayer* slot);

// Releases the music slot with the index: frees and clears every bank record it owns when it plays bank sounds,
// else destroys its stream, then takes it out of the slot table (unnamed). C: part of the sound server's C code.
extern "C" void pathxSND_close(int index)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (slot->IsBankPlayer) {
        int record = findMusicBank(index, -1);
        while (record >= 0) {
            tPathBank* bank = &gMusicBanks[record];
            if (gpSndFreeHook && bank->Memory) {
                gpSndFreeHook(bank->Memory);
            }
            pathxSND_clearbank(bank);
            record = findMusicBank(index, -1);
        }
    } else {
        SNDSTRM_destroy(slot->Handle);
    }
    pathxSND_clearentry(slot);
}
#endif
