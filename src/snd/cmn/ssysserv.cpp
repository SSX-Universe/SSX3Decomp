#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserveraddclient__FPFv_v);
#ifdef SKIP_ASM
void iSNDserveraddclient(void (*client)())
{
    D_0050A8E8.serverclient[D_0050A8E8.numserverclients] = client;
    D_0050A8E8.numserverclients++;
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserverremoveclient__FPFv_v);
#ifdef SKIP_ASM
void iSNDserverremoveclient(void (*client)())
{
    for (int i = 0; i < D_0050A8E8.numserverclients; i++) {
        if (D_0050A8E8.serverclient[i] == client) {
            D_0050A8E8.numserverclients--;
            for (; i < D_0050A8E8.numserverclients; i++) {
                D_0050A8E8.serverclient[i] = D_0050A8E8.serverclient[i + 1];
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", SNDSYS_service);
#ifdef SKIP_ASM
void SNDSYS_service()
{
    if (D_0050A8E8.installed) {
        for (int i = 0; i < D_0050A8E8.numserverclients; i++) {
            D_0050A8E8.serverclient[i]();
        }
    }
}
#endif
