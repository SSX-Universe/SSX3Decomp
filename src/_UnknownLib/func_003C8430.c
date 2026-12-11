#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8430", MIXI_stop);
#ifdef SKIP_ASM
void MIX_stop(int voice);
extern void (*D_00515B48[])(int voice);

void MIXI_stop(int voice)
{
    MIX_stop(voice);
    D_00515B48[0](voice);
}
#endif
