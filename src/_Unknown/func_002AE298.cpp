#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE298", func_002AE298);
#ifdef SKIP_ASM
// One loaded music bank record (unnamed, see func_002AE328). Size 0x28.
struct tUnknownMusicBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    char Unknown0C[0x10];
    /* 0x1C */ int InUse;
    char Unknown20[0x8];
};
extern tUnknownMusicBank D_004D3EF8[];
extern "C" int func_002AE230(int owner, int id);

// Records a loaded music bank in the record for (owner, id), or in a free one (unnamed). Returns the handle, or
// -13 when no record is free.
extern "C" int func_002AE298(int owner, int unused, int id, int handle)
{
    int index = func_002AE230(owner, id);
    if (index >= 0 || (index = func_002AE230(-1, -1)) >= 0) {
        tUnknownMusicBank* bank = &D_004D3EF8[index];
        bank->InUse = 1;
        bank->Owner = owner;
        bank->Id = id;
        bank->Handle = handle;
        return handle;
    }
    return -13;
}
#endif
