#include "common.h"
#include "_Unknown/pathxsnd.h"

INCLUDE_ASM("_Unknown/func_002AE298", pathxSND_loadbank);
#ifdef SKIP_ASM
extern tPathBank gMusicBanks[];
int findMusicBank(int owner, int id);

// Records a loaded music bank in the record for (owner, id), or in a free one (unnamed). Returns the handle, or
// -13 when no record is free.
extern "C" int pathxSND_loadbank(int owner, int unused, int id, int handle)
{
    int index = findMusicBank(owner, id);
    if (index >= 0 || (index = findMusicBank(-1, -1)) >= 0) {
        tPathBank* bank = &gMusicBanks[index];
        bank->InUse = 1;
        bank->Owner = owner;
        bank->Id = id;
        bank->Handle = handle;
        return handle;
    }
    return -13;
}
#endif
