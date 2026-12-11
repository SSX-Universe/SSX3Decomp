#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE298", pathxSND_loadbank);
#ifdef SKIP_ASM
// One loaded music bank record (unnamed, see pathxSND_unloadbank). Size 0x28.
struct tUnknownMusicBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    char Unknown0C[0x10];
    /* 0x1C */ int InUse;
    char Unknown20[0x8];
};
extern tUnknownMusicBank gMusicBanks[];
int findMusicBank(int owner, int id);

// Records a loaded music bank in the record for (owner, id), or in a free one (unnamed). Returns the handle, or
// -13 when no record is free.
extern "C" int pathxSND_loadbank(int owner, int unused, int id, int handle)
{
    int index = findMusicBank(owner, id);
    if (index >= 0 || (index = findMusicBank(-1, -1)) >= 0) {
        tUnknownMusicBank* bank = &gMusicBanks[index];
        bank->InUse = 1;
        bank->Owner = owner;
        bank->Id = id;
        bank->Handle = handle;
        return handle;
    }
    return -13;
}
#endif
