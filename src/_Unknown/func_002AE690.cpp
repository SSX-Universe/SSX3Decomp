#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AE690", func_002AE690);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    /* 0x00 */ int Handle; // the SNDSTRM stream
    char Unknown04[0x60];
    /* 0x64 */ char IsSound; // set when the slot plays a bank sound rather than a stream
};
extern tUnknownStreamSlot* D_004D3E98[];

// One loaded music bank record (unnamed, see func_002AE328). Size 0x28.
struct tUnknownMusicBank {
    char Unknown00[0x14];
    /* 0x14 */ void* Unknown14; // a block freed through gpSndFreeHook
    char Unknown18[0x10];
};
extern tUnknownMusicBank D_004D3EF8[];
extern void (*gpSndFreeHook)(void* block); // the music system's free hook (func_002AE000)

int func_002AE230(int owner, int id);
extern "C" void func_002AE1F0(tUnknownMusicBank* record);
extern "C" void func_002AE188(tUnknownStreamSlot* slot);

// Releases the music slot with the index: frees and clears every bank record it owns when it plays bank sounds,
// else destroys its stream, then takes it out of the slot table (unnamed). C: part of the sound server's C code.
extern "C" void func_002AE690(int index)
{
    tUnknownStreamSlot* slot = D_004D3E98[index];
    if (slot->IsSound) {
        int record = func_002AE230(index, -1);
        while (record >= 0) {
            tUnknownMusicBank* bank = &D_004D3EF8[record];
            if (gpSndFreeHook && bank->Unknown14) {
                gpSndFreeHook(bank->Unknown14);
            }
            func_002AE1F0(bank);
            record = func_002AE230(index, -1);
        }
    } else {
        SNDSTRM_destroy(slot->Handle);
    }
    func_002AE188(slot);
}
#endif
