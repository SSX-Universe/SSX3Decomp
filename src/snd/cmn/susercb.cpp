#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/susercb", SNDSYS_adduserdataclient);
#ifdef SKIP_ASM
// Adds a callback for user data chunks in streams. Unlike the PSP build, there's no check for a full table.
void SNDSYS_adduserdataclient(void (*callback)(struct SNDUSERDATACBINFO* info))
{
    if (sndgs.installed) {
        sndgs.userdataclient[sndgs.numuserdataclients] = callback;
        sndgs.numuserdataclients++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/susercb", SNDSYS_removeuserdataclient);
#ifdef SKIP_ASM
void SNDSYS_removeuserdataclient(void (*callback)(struct SNDUSERDATACBINFO* info))
{
    SNDSYS_entercritical();
    for (int i = 0; i < sndgs.numuserdataclients; i++) {
        if (sndgs.userdataclient[i] == callback) {
            sndgs.numuserdataclients--;
            for (; i < sndgs.numuserdataclients; i++) {
                sndgs.userdataclient[i] = sndgs.userdataclient[i + 1];
            }
            break;
        }
    }
    SNDSYS_leavecritical();
}
#endif
