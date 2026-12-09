#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DE9B8", func_003DE9B8);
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
extern int D_00450C50[];
extern tUnknown00450C58 D_00450C58;

// Sets the settings from a block that starts with its size.
int func_003DE9B8(const int* settings)
{
    if (*settings < 0x24) {
        MEM_clear(&gFileSysOpts, 0x24);
    }
    MEM_copy(&gFileSysOpts, settings, *settings);
    D_00450C58.Unknown0 = gFileSysOpts.Unknown18;
    D_00450C58.Unknown4 = gFileSysOpts.Unknown10;
    D_00450C58.Unknown8 = gFileSysOpts.Unknown0C;
    D_00450C58.UnknownC = gFileSysOpts.Unknown14;
    D_00450C50[0] = gFileSysOpts.Unknown1C;
    return 1;
}
#endif
