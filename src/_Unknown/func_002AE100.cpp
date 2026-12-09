#include "common.h"
#include "snd.h"
#include "synctask.h"

INCLUDE_ASM("_Unknown/func_002AE100", func_002AE100);
#ifdef SKIP_ASM
extern int D_004A3798;
extern SNDSERVERCLIENT D_004A379C;

extern "C" void func_002AE020();

// Undoes func_002AE048: removes the 100 Hz sound-server client and the sync task, and clears both. C: part of
// the sound server's C code.
extern "C" void func_002AE100()
{
    if (D_004A3798) {
        SNDSYS_remove100hzclient(D_004A379C);
        SYNCTASK_del((void*)func_002AE020);
        D_004A3798 = 0;
        D_004A379C = 0;
    }
}
#endif
