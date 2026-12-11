#include "common.h"
#include "filesys.h"

void MEM_clear(void* dest, int count);
void MEM_copy(void* dest, const void* source, int count);

INCLUDE_ASM("realcore/file/cmn/filesysopts", FILESYS_setmemcallbacks);
#ifdef SKIP_ASM
// Sets the file system's memory hooks.
void FILESYS_setmemcallbacks(char* (*malloc)(const char* name, int size, int memtype), int (*free)(void* address)) {
    gFileSysOpts.malloc = malloc;
    gFileSysOpts.free = free;
}
#endif

INCLUDE_ASM("realcore/file/cmn/filesysopts", FILESYS_getopts);
#ifdef SKIP_ASM
// Writes the settings back into a block that starts with its size.
int FILESYS_getopts(FILESYSOPTS* pfso)
{
    int size = pfso->size;
    if (size > 0x24) {
        MEM_clear(pfso, size);
    }
    gFileSysOpts.Unknown18 = (int)cdoptions.Root;
    gFileSysOpts.Unknown10 = cdoptions.NameLength;
    gFileSysOpts.Unknown14 = cdoptions.Unknown0C != 0;
    gFileSysOpts.Unknown1C = (int)hostdevice[0];
    MEM_copy(pfso, &gFileSysOpts, size);
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/cmn/filesysopts", FILESYS_setopts);
#ifdef SKIP_ASM
// Sets the settings from a block that starts with its size.
int FILESYS_setopts(const FILESYSOPTS* pfso)
{
    if (pfso->size < 0x24) {
        MEM_clear(&gFileSysOpts, 0x24);
    }
    MEM_copy(&gFileSysOpts, pfso, pfso->size);
    cdoptions.Root = (char*)gFileSysOpts.Unknown18;
    cdoptions.NameLength = gFileSysOpts.Unknown10;
    cdoptions.MediaMode = gFileSysOpts.Unknown0C;
    cdoptions.Unknown0C = gFileSysOpts.Unknown14;
    hostdevice[0] = (const char*)gFileSysOpts.Unknown1C;
    return 1;
}
#endif
