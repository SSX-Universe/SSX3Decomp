#include "common.h"
#include "snd.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AE328", pathxSND_unloadbank);
#ifdef SKIP_ASM
// One loaded music bank record (unnamed). Size 0x28.
struct tUnknownMusicBank {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Unknown08;
    char Unknown0C[0x8];
    /* 0x14 */ int Unknown14;
    char Unknown18[0x4];
    /* 0x1C */ int Unknown1C;
    char Unknown20[0x4];
    /* 0x24 */ int Unknown24;
};
extern tUnknownMusicBank gMusicBanks[];
int findMusicBank(int owner, int id);

// Removes the music bank for the id and clears its record (unnamed). -1 when there is none, else 0.
int pathxSND_unloadbank(int owner, int id)
{
    int none = -1;
    int index = findMusicBank(owner, id);
    if (index < 0) {
        return -1;
    }
    tUnknownMusicBank* bank = &gMusicBanks[index];
    if (bank->Handle >= 0) {
        SNDbankremove(-1);
        bank->Unknown14 = 0;
        bank->Handle = none;
        bank->Unknown08 = none;
        bank->Unknown00 = none;
        bank->Unknown1C = 0;
        bank->Unknown24 = none;
    }
    return 0;
}
#endif
