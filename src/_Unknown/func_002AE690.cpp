#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AE690", pathxSND_close);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see gMusicStreamSlots and pathxSND_stop).
struct tUnknownStreamSlot {
    /* 0x00 */ int Handle; // the SNDSTRM stream
    char Unknown04[0x60];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
};
extern tUnknownStreamSlot* gMusicStreamSlots[];

// One loaded music bank record (unnamed, see pathxSND_unloadbank). Size 0x28.
struct tUnknownMusicBank {
    char Unknown00[0x14];
    /* 0x14 */ void* Unknown14; // a block freed through gpSndFreeHook
    char Unknown18[0x10];
};
extern tUnknownMusicBank gMusicBanks[];
extern void (*gpSndFreeHook)(void* block); // the music system's free hook (SND_free)

int findMusicBank(int owner, int id);
extern "C" void pathxSND_clearbank(tUnknownMusicBank* record);
extern "C" void pathxSND_clearentry(tUnknownStreamSlot* slot);

// Releases the music slot with the index: frees and clears every bank record it owns when it plays bank sounds,
// else destroys its stream, then takes it out of the slot table (unnamed). C: part of the sound server's C code.
extern "C" void pathxSND_close(int index)
{
    tUnknownStreamSlot* slot = gMusicStreamSlots[index];
    if (slot->IsSound) {
        int record = findMusicBank(index, -1);
        while (record >= 0) {
            tUnknownMusicBank* bank = &gMusicBanks[record];
            if (gpSndFreeHook && bank->Unknown14) {
                gpSndFreeHook(bank->Unknown14);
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
