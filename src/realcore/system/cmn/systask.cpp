#include "common.h"
#include "realmem.h"
#include "synctask.h"

// One synchronous task slot. Only the function is known (SYNCTASK_add stores it first; the PSP type of the
// function is SYNCTASKFUNC). No PSP struct for the slot; July 17 checked, no name.
struct tUnknownSyncTask {
    /* 0x0 */ void* func;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC;
};

// The synchronous task table, 16 slots (0x100 bytes).
extern tUnknownSyncTask D_0051ED98[];

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_init);
#ifdef SKIP_ASM
void SYNCTASK_init(void)
{
    MEM_fill(D_0051ED98, 0, 0x100);
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_add);

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);
#ifdef SKIP_ASM
void SYNCTASK_del(void* func)
{
    int i;

    for (i = 0; i < 16 && D_0051ED98[i].func != func; i++) {
    }
    if (i < 16 && D_0051ED98[i].func == func) {
        D_0051ED98[i].func = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_run);
