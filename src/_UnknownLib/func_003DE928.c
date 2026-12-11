#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DE928", FILESYS_getopts);
#ifdef SKIP_ASM
void MEM_clear(void* dest, int count);
void MEM_copy(void* dest, const void* source, int count);

typedef struct {
    int Unknown00; // the size
    char Unknown04[8];
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
    int Unknown1C;
    char Unknown20[4];
} tUnknown00450C10;

typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
    int UnknownC;
} tUnknown00450C58;

extern tUnknown00450C10 gFileSysOpts;
extern int hostdevice[];
extern tUnknown00450C58 cdoptions;

// Writes the settings back into a block that starts with its size.
int FILESYS_getopts(int* settings)
{
    int size = *settings;
    if (size > 0x24) {
        MEM_clear(settings, size);
    }
    gFileSysOpts.Unknown18 = cdoptions.Unknown0;
    gFileSysOpts.Unknown10 = cdoptions.Unknown4;
    gFileSysOpts.Unknown14 = cdoptions.UnknownC != 0;
    gFileSysOpts.Unknown1C = hostdevice[0];
    MEM_copy(settings, &gFileSysOpts, size);
    return 1;
}
#endif
