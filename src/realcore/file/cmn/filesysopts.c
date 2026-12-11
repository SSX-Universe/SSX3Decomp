#include "common.h"
#include "filesys.h"

/* The CD settings the options mirror (the real name isn't known). */
typedef struct tCDOptions { // descriptive name
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int nameLength; // the path length stored with each file table entry
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC;
} tCDOptions;

extern tCDOptions cdoptions;

void MEM_clear(void* dest, int count);
void MEM_copy(void* dest, const void* source, int count);

INCLUDE_ASM("realcore/file/cmn/filesysopts", FILESYS_getopts);
#ifdef SKIP_ASM
// Writes the settings back into a block that starts with its size.
int FILESYS_getopts(FILESYSOPTS* pfso)
{
    int size = pfso->size;
    if (size > 0x24) {
        MEM_clear(pfso, size);
    }
    gFileSysOpts.Unknown18 = cdoptions.Unknown0;
    gFileSysOpts.Unknown10 = cdoptions.nameLength;
    gFileSysOpts.Unknown14 = cdoptions.UnknownC != 0;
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
    cdoptions.Unknown0 = gFileSysOpts.Unknown18;
    cdoptions.nameLength = gFileSysOpts.Unknown10;
    cdoptions.Unknown8 = gFileSysOpts.Unknown0C;
    cdoptions.UnknownC = gFileSysOpts.Unknown14;
    hostdevice[0] = (const char*)gFileSysOpts.Unknown1C;
    return 1;
}
#endif
