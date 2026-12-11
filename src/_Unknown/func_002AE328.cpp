#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AE328", pathxSND_unloadbank);
#ifdef SKIP_ASM
extern tPathBank gMusicBanks[];
int findMusicBank(int owner, int id);

// Removes the music bank for the id and clears its record (unnamed). -1 when there is none, else 0.
int pathxSND_unloadbank(int owner, int id)
{
    int none = -1;
    int index = findMusicBank(owner, id);
    if (index < 0) {
        return -1;
    }
    tPathBank* bank = &gMusicBanks[index];
    if (bank->Handle >= 0) {
        SNDbankremove(-1);
        bank->Memory = 0;
        bank->Handle = none;
        bank->Owner = none;
        bank->Id = none;
        bank->InUse = 0;
        bank->LastPlayTime = none;
    }
    return 0;
}
#endif
