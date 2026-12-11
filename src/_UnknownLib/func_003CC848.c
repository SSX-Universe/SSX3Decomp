#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC848", MIX_stopsoftwarefx);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xF];
    char Unknown0F;
    int Unknown10;
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void SNDMIXI_freefx();

void MIX_stopsoftwarefx()
{
    sndmix.Unknown10 = 0;
    SNDMIXI_freefx();
    sndmix.Unknown0F = 0;
}
#endif
