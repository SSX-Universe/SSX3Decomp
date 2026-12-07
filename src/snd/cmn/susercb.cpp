#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/susercb", SNDSYS_adduserdataclient);
#ifdef SKIP_ASM
// Adds a callback for user data chunks in streams. Unlike the PSP build, there's no check for a full table.
void SNDSYS_adduserdataclient(void (*callback)(struct SNDUSERDATACBINFO* info))
{
    if (D_0050A8E8.installed) {
        D_0050A8E8.userdataclient[D_0050A8E8.numuserdataclients] = callback;
        D_0050A8E8.numuserdataclients++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/susercb", SNDSYS_removeuserdataclient);
#ifdef SKIP_ASM
void SNDSYS_removeuserdataclient(void (*callback)(struct SNDUSERDATACBINFO* info))
{
    SNDSYS_entercritical();
    for (int i = 0; i < D_0050A8E8.numuserdataclients; i++) {
        if (D_0050A8E8.userdataclient[i] == callback) {
            D_0050A8E8.numuserdataclients--;
            for (; i < D_0050A8E8.numuserdataclients; i++) {
                D_0050A8E8.userdataclient[i] = D_0050A8E8.userdataclient[i + 1];
            }
            break;
        }
    }
    SNDSYS_leavecritical();
}
#endif
