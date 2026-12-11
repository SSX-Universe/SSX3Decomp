#include "common.h"
#include "snd.h"
#include "synctask.h"

INCLUDE_ASM("_Unknown/func_002AE100", pathxSND_destroy);
#ifdef SKIP_ASM
extern int gpSndUpdateHook;
extern SNDSERVERCLIENT gSndServerClient;

extern "C" void SND_update();

// Undoes pathxSND_create: removes the 100 Hz sound-server client and the sync task, and clears both. C: part of
// the sound server's C code.
extern "C" void pathxSND_destroy()
{
    if (gpSndUpdateHook) {
        SNDSYS_remove100hzclient(gSndServerClient);
        SYNCTASK_del((void*)SND_update);
        gpSndUpdateHook = 0;
        gSndServerClient = 0;
    }
}
#endif
