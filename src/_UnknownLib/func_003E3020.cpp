#include "common.h"
#include "filesys.h"
#include "synctask.h"

INCLUDE_ASM("_UnknownLib/func_003E3020", FILEDEV_init__Fii);
#ifdef SKIP_ASM
// Starts the read task and picks the device: the host always, the disc too (and first) when names is nonzero.
// The PSP build also creates two mutexes, starts FILEDEV_yield and only uses the disc if UMDVD_init succeeds.
void FILEDEV_init(int handles, int names)
{
    availablefilesystems = 0;
    SYNCTASK_add((void*)FILEDEV_readexec, 0, 0);
    availablefilesystems |= 2;
    if (names != 0) {
        availablefilesystems |= 1;
        currentfilesystem = 1;
    } else {
        currentfilesystem = 2;
    }
}
#endif
