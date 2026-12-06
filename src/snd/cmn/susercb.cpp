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
