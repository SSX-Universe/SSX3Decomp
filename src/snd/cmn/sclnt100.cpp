#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_add100hzclient);
#ifdef SKIP_ASM
// Adds a function the sound server calls 100 times a second.
void SNDSYS_add100hzclient(SNDSERVERCLIENT client)
{
    if (D_0050A8E8.installed) {
        D_0050A8E8.serverclient100hz[D_0050A8E8.numserverclients100hz] = client;
        D_0050A8E8.numserverclients100hz++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_remove100hzclient);
#ifdef SKIP_ASM
void SNDSYS_remove100hzclient(SNDSERVERCLIENT client)
{
    int i;
    if (D_0050A8E8.installed) {
        SNDSYS_entercritical();
        for (i = 0; i < D_0050A8E8.numserverclients100hz; i++) {
            if (D_0050A8E8.serverclient100hz[i] == client) {
                D_0050A8E8.numserverclients100hz--;
                for (; i < D_0050A8E8.numserverclients100hz; i++) {
                    D_0050A8E8.serverclient100hz[i] = D_0050A8E8.serverclient100hz[i + 1];
                }
                break;
            }
        }
        SNDSYS_leavecritical();
    }
}
#endif
