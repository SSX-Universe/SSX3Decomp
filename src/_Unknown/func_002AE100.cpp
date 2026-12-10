#include "common.h"
#include "snd.h"
#include "synctask.h"

INCLUDE_ASM("_Unknown/func_002AE100", func_002AE100);
#ifdef SKIP_ASM
extern int gpSndUpdateHook;
extern SNDSERVERCLIENT gSndServerClient;

extern "C" void func_002AE020();

// Undoes func_002AE048: removes the 100 Hz sound-server client and the sync task, and clears both. C: part of
// the sound server's C code.
extern "C" void func_002AE100()
{
    if (gpSndUpdateHook) {
        SNDSYS_remove100hzclient(gSndServerClient);
        SYNCTASK_del((void*)func_002AE020);
        gpSndUpdateHook = 0;
        gSndServerClient = 0;
    }
}
#endif
