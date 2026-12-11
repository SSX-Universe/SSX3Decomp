#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8128", MIX_reset);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0xC];
    short Unknown00C;
    char Unknown00E[0x1D2];
    void (*Unknown1E0)();
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void MIXI_mixscaled();

void MIX_reset()
{
    sndmix.Unknown1E0 = MIXI_mixscaled;
    sndmix.Unknown00C = 0x400;
}
#endif
