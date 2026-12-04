#include "common.h"
#include "realmem.h"
#include "synctask.h"

// The synchronous task table (0x100 bytes).
extern char D_0051ED98[];

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_init);
#ifdef SKIP_ASM
void SYNCTASK_init(void)
{
    MEM_fill(D_0051ED98, 0, 0x100);
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_add);

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_run);
