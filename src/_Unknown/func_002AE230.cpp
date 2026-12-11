#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE230", findMusicBank__Fii);
#ifdef SKIP_ASM
// One loaded music bank record (unnamed, see pathxSND_unloadbank). Size 0x28.
struct tUnknownMusicBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    char Unknown0C[0x1C];
};
extern tUnknownMusicBank gMusicBanks[24];

// Finds a music bank record (unnamed): with owner < 0 the first free one (owner < 0); otherwise the first owned
// by owner whose id matches, unless id < 0. Returns the record index, or -8 when there is none.
int findMusicBank(int owner, int id)
{
    tUnknownMusicBank* record = gMusicBanks;
    for (int i = 0; i < 24; i++, record++) {
        if (owner < 0) {
            if (record->Owner < 0) {
                do {
                    return i;
                } while (0);
            }
        } else if (record->Owner == owner) {
            if (id < 0 || record->Id == id) {
                return i;
            }
        }
    }
    return -8;
}
#endif
