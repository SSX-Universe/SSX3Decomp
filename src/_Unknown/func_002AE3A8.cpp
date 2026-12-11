#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AE3A8", pathxSND_freeoldestbank);
#ifdef SKIP_ASM
extern tPathBank gMusicBanks[];
int findMusicBank(int owner, int id);

// Removes the owner's bank with the smallest Unknown24 among ids 0-23 (unnamed). 0 when it has none. C: part of
// the sound server's C code.
extern "C" int pathxSND_freeoldestbank(int owner)
{
    int oldest = 0x7FFFFFF;
    int found = -1;
    for (int id = 0; id < 24; id++) {
        int index = findMusicBank(owner, id);
        if (index < 0) {
            break;
        }
        tPathBank* bank = &gMusicBanks[index];
        if (bank->LastPlayTime >= 0 && bank->LastPlayTime < oldest) {
            oldest = bank->LastPlayTime;
            found = id;
        }
    }
    if (found == -1) {
        return 0;
    }
    return pathxSND_unloadbank(owner, found);
}
#endif
