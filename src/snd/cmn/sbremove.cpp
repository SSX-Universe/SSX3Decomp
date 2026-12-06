#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbremove", SNDbankremove);
#ifdef SKIP_ASM
// A parsed patch (PSP: SNDIPATCHHEADER, 0xCC there; 0xD0 on the PS2 stack). Contents not needed here.
struct tUnknownPatchHeader {
    char Unknown[0xD0];
};

// Unloads a bank (or every bank, for -1): stops its sounds, tells the user-data clients about each of its timbres
// and frees its memory. Returns 0, or -8 for a bank that isn't loaded.
int SNDbankremove(int bank)
{
    BANKVER5* header;
    tUnknownPatchHeader patch;
    void* cursor;
    int i;
    int more;

    if (bank == -1) {
        for (i = 0; i < D_0050A8E8.sso.set.maxbanks; i++) {
            SNDbankremove(i);
        }
        return 0;
    }
    if (SNDBANKI_valid(bank) != 0) {
        return -8;
    }
    SNDSYS_entercritical();
    header = (BANKVER5*)D_0050A8E8.banklist[bank].phdr;
    for (i = 0; i < D_0050A8E8.Unknown17E; i++) {
        CHANPUB* chan = &D_0050A8E8.chan[i];
        if (chan->bhandle == bank) {
            SNDstop(chan->handle);
        }
    }
    for (i = 0; i < header->numpatches; i++) {
        cursor = SNDBANKI_getppatch(header, i);
        if (cursor != 0) {
            cursor = (char*)cursor + 4;
            do {
                more = SNDI_parsetimbre(&cursor, (SNDIPATCHHEADER*)&patch);
                SNDBANKI_userdatacallback((SNDIPATCHHEADER*)&patch, 2);
            } while (more);
        }
    }
    if (D_0050A8E8.banklist[bank].Unknown04 != 0) {
        func_003C4D78(0x100, D_0050A8E8.banklist[bank].Unknown04);
    }
    if (D_0050A8E8.banklist[bank].Unknown08 != 0) {
        func_003C4D78(0x8, D_0050A8E8.banklist[bank].Unknown08);
    }
    D_0050A8E8.banklist[bank].phdr = 0;
    D_0050A8E8.banklist[bank].locked = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif
